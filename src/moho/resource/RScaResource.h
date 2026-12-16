// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/math/Vector3.h"
#include "moho/math/Quaternion.h"
#include <cstddef>
#include <cstdint>

#include <memory>
#include <memory>
#include "scfa/core/reflection/Reflection.h"
#include "scfa/core/streams/MemBufferStream.h"
#include "legacy/containers/String.h"
#include "moho/resource/ResourceFactory.h"

namespace scfa
{
  class RType;
}

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  // ============================================================================
  // SCA file format header
  // ============================================================================
  // Binary evidence from LoadScaFile: +0x00: magic              (uint32_t) +0x04:
  // version            (uint32_t, checked < 5 for rotation fixup) +0x08: boneCount
  // (uint32_t) +0x10: keysPerBone        (uint32_t) +0x1C: animDataOffset
  // (uint32_t, byte offset from header start to anim data)

  struct SScaHeader
  {
    std::uint32_t magic;          // +0x00
    std::uint32_t version;        // +0x04
    std::uint32_t boneCount;      // +0x08
    std::uint32_t field_0C;       // +0x0C
    std::uint32_t keysPerBone;    // +0x10
    std::uint32_t field_14;       // +0x14
    std::uint32_t field_18;       // +0x18
    std::uint32_t animDataOffset; // +0x1C
  };

  SCFA_LAYOUT_ASSERT(offsetof(SScaHeader, version) == 0x04);
  SCFA_LAYOUT_ASSERT(offsetof(SScaHeader, boneCount) == 0x08);
  SCFA_LAYOUT_ASSERT(offsetof(SScaHeader, keysPerBone) == 0x10);
  SCFA_LAYOUT_ASSERT(offsetof(SScaHeader, animDataOffset) == 0x1C);
  SCFA_LAYOUT_ASSERT(sizeof(SScaHeader) == 0x20);

  // ============================================================================
  // SCA animation key record (28 bytes per key)
  // ============================================================================
  // Each key stores position (3 floats) + rotation quaternion (4 floats).
  // In version < 5, the quaternion layout needs a rotation fixup:
  // (The fixup swaps the first component into position.)

  struct SScaAnimKey
  {
    moho::math::Vector3f position;    // +0x00
    moho::math::Quaternionf rotation; // +0x0C (w, x, y, z)
  };

  SCFA_LAYOUT_ASSERT(sizeof(SScaAnimKey) == 0x1C);

  // ============================================================================
  // SCA animation data section header
  // ============================================================================
  // Sits at the animDataOffset from the file start. Has a header with
  // at least 7 floats before the per-bone key data begins.

  struct SScaAnimDataHeader
  {
    float field_00[3]; // +0x00
    float rotation[4]; // +0x0C: quaternion subject to same fixup as keys
  };

  SCFA_LAYOUT_ASSERT(sizeof(SScaAnimDataHeader) == 0x1C);

  // ============================================================================
  // RScaResource
  // ============================================================================

  /**
   * Holds one loaded SCA (SupCom Animation) file in memory.
   *
   * Binary evidence from LoadScaFile:
   * - mFilename at +0x00 (fa::string)
   * - mMem at +0x1C (MemBuffer<char>)
   *   - mStart at +0x2C (char*, raw pointer into loaded data)
   *   - mEnd at +0x30 (char*, pointer to animation data section)
   */
  class RScaResource
  {
  public:
    /**
     * Reads the animation path and hands back the shared resource for it (`GetScaResource`). Inlined into
     * `SerConstructHelper<RScaResource>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the resource's file name as a mounted path.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    static scfa::RType* sType;

    /**
     * Reads an SCA animation file from disk via DISK_ReadFile, copies the buffer into the resource, and applies a
     * quaternion rotation fixup for files with version < 5.
     */
    bool LoadScaFile(const char* filename);

    /**
     * Default-constructs an empty resource (empty SSO filename, null mem buffer, null start/end pointers). Matches the
     * inline default-init sequence emitted (`moho::CScaResourceFactory::Load`).
     */
    RScaResource() noexcept = default;

    /**
     * Releases the held `MemBuffer<char>` shared-count control lane at +0x20 and tears down the embedded
     * `fa::string mFilename` (freeing the heap buffer when the string is not in SSO mode and zeroing the SSO marker).
     */
    ~RScaResource() noexcept = default;

  public:
    fa::string mFilename{};      // +0x00
    scfa::MemBuffer<char> mMem{}; // +0x1C
    char* mStart = nullptr;      // +0x2C
    char* mEnd = nullptr;        // +0x30
  };

  SCFA_LAYOUT_ASSERT(offsetof(RScaResource, mFilename) == 0x00);
  SCFA_LAYOUT_ASSERT(offsetof(RScaResource, mMem) == 0x1C);
  SCFA_LAYOUT_ASSERT(offsetof(RScaResource, mStart) == 0x2C);
  SCFA_LAYOUT_ASSERT(offsetof(RScaResource, mEnd) == 0x30);
  SCFA_LAYOUT_ASSERT(sizeof(RScaResource) == 0x34);

  /**
   * Resource-factory singleton that materializes one `RScaResource` per SCA path.
   * Pattern mirrors `CScmResourceFactory`.
   */
  class CScaResourceFactory final : public ResourceFactory<RScaResource>
  {
  public:
    CScaResourceFactory() = default;

    /**
     * Default-constructs an `RScaResource`, parses the SCA file via
     * `LoadScaFile`, and returns nothing on failure.
     */
    std::shared_ptr<RScaResource> LoadImpl(scfa::StrArg path) override;
  };

  /**
   * Returns the animation at `path` through the resource manager, as an
   * owning handle (empty when it cannot be loaded).
   */
  [[nodiscard]] std::shared_ptr<RScaResource> GetScaResource(scfa::StrArg path);

  /**
   * Resolves `RScaResource`'s reflected type and registers it as the `"anims"` prefetch kind, the sibling of the
   * `"models"`, `"d3d_textures"` and `"batch_textures"` registrations.
   */
  void register_RScaResourceAnimPrefetchType();
} // namespace moho
