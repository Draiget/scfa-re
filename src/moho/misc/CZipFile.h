// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "legacy/containers/Layout.h"
#include <Windows.h>

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/String.h"
#include "scfa/core/streams/MemBufferStream.h"
#include "legacy/containers/AutoPtr.h"
#include "legacy/containers/Map.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"

namespace moho
{
  struct CZipFileEntry
  {
    std::uint16_t mGeneralPurposeFlags = 0; // +0x00
    std::uint16_t mCompressionMethod = 0;   // +0x02
    std::uint16_t mDosDate = 0;             // +0x04
    std::uint16_t mDosTime = 0;             // +0x06
    std::uint32_t mCompressedSize = 0;      // +0x08
    std::uint32_t mUncompressedSize = 0;    // +0x0C
    fa::string mName{};                     // +0x10
    std::uint32_t mLocalHeaderOffset = 0;   // +0x2C
    std::int32_t mCachedDataOffset = -1;    // +0x30
  };

  SCFA_LAYOUT_ASSERT(offsetof(CZipFileEntry, mName) == 0x10, "CZipFileEntry::mName offset must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(CZipFileEntry, mLocalHeaderOffset) == 0x2C,
    "CZipFileEntry::mLocalHeaderOffset offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CZipFileEntry, mCachedDataOffset) == 0x30,
    "CZipFileEntry::mCachedDataOffset offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CZipFileEntry) == 0x34, "CZipFileEntry size must be 0x34");

  struct SZipFileCachedEntry
  {
    std::shared_ptr<CZipFileEntry> mEntry{}; // +0x00
    std::shared_ptr<const char> mData{};     // +0x08
  };

  SCFA_LAYOUT_ASSERT(offsetof(SZipFileCachedEntry, mData) == 0x08, "SZipFileCachedEntry::mData offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(SZipFileCachedEntry) == 0x10, "SZipFileCachedEntry size must be 0x10");

  struct ZipEntryNameLess
  {
    [[nodiscard]] static bool operator()(
      const fa::string& lhs,
      const fa::string& rhs
    )
    {
      return scfa::STR_CompareNoCase(lhs.c_str(), rhs.c_str()) < 0;
    }
  };

  /**
   * Canonical entry name -> index into `CZipFile::mEntries`.
   *
   * The node is 0x30 (its allocator) with the key at `node+0x0C` -- `find`
   * reads `_Bx` at `node+0x10` and `_Myres` at `node+0x24`, the plain 0x1C
   * `fa::string` -- the index at `node+0x28`, and colour/nil at
   * `+0x2C`/`+0x2D`.
   */
  using SZipFileNameIndexMap = fa::map<fa::string, std::uint32_t, ZipEntryNameLess>;

  SCFA_LAYOUT_ASSERT(sizeof(SZipFileNameIndexMap) == 0x0C, "SZipFileNameIndexMap size must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    sizeof(SZipFileNameIndexMap::value_type) == 0x20,
    "SZipFileNameIndexMap::value_type size must be 0x20"
  );

#pragma pack(push, 1)
  struct SZipLocalFileHeader
  {
    std::uint32_t mSignature = 0;           // +0x00
    std::uint16_t mVersionNeeded = 0;       // +0x04
    std::uint16_t mGeneralPurposeFlags = 0; // +0x06
    std::uint16_t mCompressionMethod = 0;   // +0x08
    std::uint16_t mDosTime = 0;             // +0x0A
    std::uint16_t mDosDate = 0;             // +0x0C
    std::uint32_t mCrc32 = 0;               // +0x0E
    std::uint32_t mCompressedSize = 0;      // +0x12
    std::uint32_t mUncompressedSize = 0;    // +0x16
    std::uint16_t mFileNameLength = 0;      // +0x1A
    std::uint16_t mExtraFieldLength = 0;    // +0x1C
  };
#pragma pack(pop)

  SCFA_LAYOUT_ASSERT(
    offsetof(SZipLocalFileHeader, mFileNameLength) == 0x1A,
    "SZipLocalFileHeader::mFileNameLength offset must be 0x1A"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SZipLocalFileHeader, mExtraFieldLength) == 0x1C,
    "SZipLocalFileHeader::mExtraFieldLength offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SZipLocalFileHeader) == 0x1E, "SZipLocalFileHeader size must be 0x1E");

  /**
   * Added in our engine implementation (`res_ZipKeepOpen`): while one of these lives on a thread,
   * that thread's `CZipFile::ReadEntry` calls keep each archive open instead of opening it for
   * every file. All of them close when it ends, as an open archive can't be replaced. Reads return
   * the same bytes. `/nozipkeepopen` turns it off at startup.
   */
  class CZipFileReadScope
  {
  public:
    CZipFileReadScope();
    ~CZipFileReadScope();
    CZipFileReadScope(const CZipFileReadScope&) = delete;
    CZipFileReadScope& operator=(const CZipFileReadScope&) = delete;

  private:
    bool mOwnsArchives = false;
  };

  class CZipFile
  {
  public:
    /**
     * A program with no UI, whose loaded data lives elsewhere.
     */
    static void SetKeepEntryData(bool keep) noexcept;

    static constexpr std::uint32_t kInvalidEntryIndex = 0xFFFFFFFFu;

    /**
     * Opens one zip archive path, parses central-directory metadata, and builds
     * entry-index lookup state used by the runtime read APIs.
     */
    explicit CZipFile(scfa::StrArg sourcePath);

    /**
     * Releases map/vector-owned zip metadata and resets the owned path string.
     */
    ~CZipFile();

    /**
     * Resolves one canonical zip entry name to entry index, or returns `0xFFFFFFFF`.
     */
    [[nodiscard]] std::uint32_t FindFile(const fa::string& canonicalPath) const;

    /**
     * Opens one zip entry by canonical path as a memory-backed read stream.
     */
    [[nodiscard]] fa::auto_ptr<scfa::Stream> OpenFile(const fa::string& canonicalPath) const;

    /**
     * Reads one zip entry by canonical path into immutable shared-memory bytes.
     */
    [[nodiscard]] scfa::MemBuffer<const char> ReadFile(const fa::string& canonicalPath) const;

    /**
     * Reads one zip entry by canonical path and returns a mutable byte copy.
     */
    [[nodiscard]] scfa::MemBuffer<char> CopyFile(const fa::string& canonicalPath) const;

    /**
     * Returns the canonical zip-entry name for one validated entry index.
     */
    [[nodiscard]] const fa::string& GetEntryName(std::uint32_t entryIndex) const;

    /**
     * Returns uncompressed byte size for one validated zip entry.
     */
    [[nodiscard]] std::uint32_t GetEntrySize(std::uint32_t entryIndex) const;

    /**
     * Converts the entry DOS date/time pair into Win32 FILETIME.
     */
    [[nodiscard]] FILETIME GetEntryLastModTime(std::uint32_t entryIndex) const;

    /**
     * Opens one zip entry by index as a memory-backed read stream.
     */
    [[nodiscard]] fa::auto_ptr<scfa::Stream> OpenEntry(std::uint32_t entryIndex) const;

    /**
     * Reads one zip entry by index, inflating method-8 entries when needed, and
     * caches immutable bytes for later reads.
     */
    [[nodiscard]] scfa::MemBuffer<const char> ReadEntry(std::uint32_t entryIndex) const;

    /**
     * Reads one zip entry by index and returns a mutable byte copy.
     */
    [[nodiscard]] scfa::MemBuffer<char> CopyEntry(std::uint32_t entryIndex) const;

  private:
    [[nodiscard]] SZipFileCachedEntry& GetCachedEntryOrThrow(std::uint32_t entryIndex, const char* message) const;
    [[nodiscard]] const CZipFileEntry& GetEntryOrThrow(std::uint32_t entryIndex, const char* message) const;
#if !SCFA_RETAIL_LAYOUT
    void BuildEntryIndex(const char* archivePath);
#endif

  public:
    fa::string mPath{};                         // +0x00
    fa::vector<SZipFileCachedEntry> mEntries{}; // +0x1C
#if SCFA_RETAIL_LAYOUT
    SZipFileNameIndexMap mEntryByCanonicalPath{}; // +0x2C
#else
    // Changed in our engine implementation: entry indices sorted by name. The map keeps
    // a second copy of every name and a node per entry, for lookups only this file
    // makes.
    fa::vector<std::uint32_t> mEntryByCanonicalPath{};
#endif
  };

  SCFA_LAYOUT_ASSERT(offsetof(CZipFile, mEntries) == 0x1C, "CZipFile::mEntries offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CZipFile, mEntryByCanonicalPath) == 0x2C,
    "CZipFile::mEntryByCanonicalPath offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CZipFile) == 0x38, "CZipFile size must be 0x38");

} // namespace moho
