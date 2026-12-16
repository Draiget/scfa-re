// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/String.h"
#include "scfa/core/utils/Sync.h"
#include "legacy/containers/Map.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/misc/Listener.h"
#include "moho/unit/Broadcaster.h"

namespace moho
{
  class CDiskWatch;

  struct SDiskWatchEvent
  {
    fa::string mPath;             // +0x00
    std::int32_t mActionCode;     // +0x1C
    std::uint32_t mTimestampLow;  // +0x20
    std::uint32_t mTimestampHigh; // +0x24
  };

  struct SDiskWatchOverlapped
  {
    std::uintptr_t mInternal;     // +0x00
    std::uintptr_t mInternalHigh; // +0x04
    std::uint32_t mOffset;        // +0x08
    std::uint32_t mOffsetHigh;    // +0x0C
    void* mEventHandle;           // +0x10
  };

  class CDiskDirWatch
  {
  public:
    /**
     * Binds one watch source to a lower-cased/chopped directory path and opens
     * the Win32 directory handle used by disk watch polling.
     */
    CDiskDirWatch(CDiskWatch* owner, scfa::StrArg directoryPath);

    /**
     * Closes the directory watch handle and releases watch-owned runtime
     * buffers.
     */
    ~CDiskDirWatch();

    /**
     * Polls one directory watch source and dispatches any resulting disk events.
     */
    void Update();

    [[nodiscard]]
    bool HasValidHandle() const;

  private:
    /**
     * Queues one asynchronous `ReadDirectoryChangesW` read for this directory.
     */
    void DoRead();

  public:
    CDiskWatch* mOwner;                         // +0x00
    fa::vector<SDiskWatchEvent> mPendingEvents; // +0x04
    fa::string mDirectoryPath;                  // +0x14
    void* mDirectoryHandle;                     // +0x30
    fa::vector<std::uint8_t> mReadBuffer;       // +0x34
    SDiskWatchOverlapped mReadOverlapped;       // +0x44
  };

  bool FILE_Wild(scfa::StrArg path, scfa::StrArg pattern, bool caseSensitive = false, char pathSeparator = '\\');

  /**
   * which is also why `OnEvent` below mangles as private (`EAE`). Its
   * `DListItem` node at +0x04 is what `CDiskWatch::mListeners` rings; its own
   * vtable (one pure slot) is what `~CDiskWatchListener` restores before
   * unlinking.
   */
  class CDiskWatchListener : private Listener<const SDiskWatchEvent&>
  {
    friend class CDiskWatch;

  public:
    /**
     * Initializes listener storage and optionally auto-registers it using a wildcard pattern.
     */
    explicit CDiskWatchListener(scfa::StrArg patterns);

    /** Unregisters from the active watch, then clears pattern/event vectors. */
    ~CDiskWatchListener();

  private:
    /**
     * `Listener` slot 0: filters one broadcast event and queues or handles it.
     */
    void OnEvent(const SDiskWatchEvent& event) override;

  public:
    virtual bool FilterEvent(const SDiskWatchEvent& event);

    virtual void OnDiskWatchEvent(const SDiskWatchEvent& event);

    [[nodiscard]]
    bool AnyChangesPending();

    void CopyAndClearPendingChanges(fa::vector<SDiskWatchEvent>& outEvents);

  public:
    CDiskWatch* mWatch;                  // +0x0C
    fa::vector<SDiskWatchEvent> mEvents; // +0x10
    fa::vector<fa::string> mPatterns;    // +0x20
  };

  class CDiskWatch
  {
  public:
    /**
     * Lower-cased directory path -> the watcher reading that directory.
     *
     * The node is 0x30 with the key at `node+0x0C` -- `_Lbound` hands
     * `node+0x0C` to the comparison as `this` -- the watcher pointer at
     * `node+0x28` and colour/nil at `+0x2C`/`+0x2D`. `_Insert`'s length guard
     * compares against `0x7FFFFFE` = `0xFFFFFFFF / 0x20 - 1`, so the pair is
     * 0x20 and nothing here is padded.
     */
    using DiskWatchMap = fa::map<fa::string, CDiskDirWatch*>;

    /**
     * Initializes watch-list sentinel links and synchronization state.
     */
    CDiskWatch();

    /**
     * Unlinks listeners, releases all watched directories, and tears down the
     * lock/sentinel state.
     */
    ~CDiskWatch();

    void AddListener(CDiskWatchListener* listener);

    void RemoveListener(CDiskWatchListener* listener);

    /**
     * Adds one lower-cased directory watch source to the watch map when not
     * already present.
     */
    bool AddDirectory(scfa::StrArg directoryPath);

    /**
     * Removes one lower-cased watch directory from the watch map and destroys
     * its owned `CDiskDirWatch` instance.
     */
    bool RemoveDirectoryW(scfa::StrArg directoryPath);

    [[nodiscard]]
    bool EnablePrivileges() const;

  private:
    /**
     * Opens the current process token and enables/disables one named privilege.
     */
    [[nodiscard]]
    bool EnablePrivilege(const fa::string& privilegeName, bool enable = true) const;

  public:
    /**
     * Locks the watch map and runs `CDiskDirWatch::Update()` for each registered
     * directory watcher entry.
     */
    void WatchQuery();

  public:
    Broadcaster<const SDiskWatchEvent&> mListeners; // +0x00
    void* mUnknown08;                               // +0x08
    scfa::core::SharedLock mLock;                   // +0x0C
    std::uint8_t mOpaque10[0x08];                   // +0x10
    DiskWatchMap mDirWatchMap;                      // +0x18
  };

  bool DISK_AddWatchDirectory(scfa::StrArg directoryPath);

  bool DISK_RemoveWatchDirectory(scfa::StrArg directoryPath);

  void DISK_AddWatchListener(CDiskWatchListener* listener);

  void DISK_RemoveWatchListener(CDiskWatchListener* listener);

  void DISK_ResetWatch();

  /**
   * Ensures the global disk-watch singleton exists, then pumps one watch-query
   * update pass.
   */
  void DISK_UpdateWatcher();

  /**
   * Added in our engine implementation: tells every disk-watch listener that these disk paths changed (a "modified"
   * event each, as the directory watch reports one), and drops their cached file info.
   */
  void DISK_NotifyChanged(const fa::vector<fa::string>& paths);

  SCFA_LAYOUT_ASSERT(sizeof(SDiskWatchEvent) == 0x28, "SDiskWatchEvent size must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(SDiskWatchEvent, mActionCode) == 0x1C,
    "SDiskWatchEvent::mActionCode offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SDiskWatchOverlapped) == 0x14, "SDiskWatchOverlapped size must be 0x14");
  SCFA_LAYOUT_ASSERT(sizeof(CDiskDirWatch) == 0x58, "CDiskDirWatch size must be 0x58");
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiskDirWatch, mPendingEvents) == 0x04,
    "CDiskDirWatch::mPendingEvents offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiskDirWatch, mDirectoryPath) == 0x14,
    "CDiskDirWatch::mDirectoryPath offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiskDirWatch, mDirectoryHandle) == 0x30,
    "CDiskDirWatch::mDirectoryHandle offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CDiskDirWatch, mReadBuffer) == 0x34, "CDiskDirWatch::mReadBuffer offset must be 0x34");
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiskDirWatch, mReadOverlapped) == 0x44,
    "CDiskDirWatch::mReadOverlapped offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CDiskWatchListener) == 0x30, "CDiskWatchListener size must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(CDiskWatchListener, mWatch) == 0x0C, "CDiskWatchListener::mWatch offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CDiskWatchListener, mEvents) == 0x10, "CDiskWatchListener::mEvents offset must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiskWatchListener, mPatterns) == 0x20,
    "CDiskWatchListener::mPatterns offset must be 0x20"
  );

  SCFA_LAYOUT_ASSERT(sizeof(CDiskWatch::DiskWatchMap) == 0x0C, "CDiskWatch::DiskWatchMap size must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    sizeof(CDiskWatch::DiskWatchMap::value_type) == 0x20,
    "CDiskWatch::DiskWatchMap::value_type size must be 0x20"
  );

  SCFA_LAYOUT_ASSERT(sizeof(CDiskWatch) == 0x24, "CDiskWatch size must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(CDiskWatch, mLock) == 0x0C, "CDiskWatch::mLock offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CDiskWatch, mDirWatchMap) == 0x18, "CDiskWatch::mDirWatchMap offset must be 0x18");
} // namespace moho
