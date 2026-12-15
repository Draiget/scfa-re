// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/PlatformDefines.h"
#include <cstddef>
#include <cstdint>
#include <map>

#include <mutex>
#include "legacy/containers/String.h"
#include "moho/containers/TDatList.h"

namespace moho
{
  struct Host : TDatListItem<Host, void>
  {
    // +0x08
    fa::string mName;

    // +0x24
    // FA/Moho keep a back-link to a map node/iterator for O(1) erase from the tree.
    // In lifted C++ we keep this as an opaque slot for parity/documentation.
    void* mMapNodeBackLink{nullptr};

    /**
     * Initializes intrusive list lanes, copies host name, and clears map-node
     * back-link metadata.
     */
    explicit Host(const fa::string& name);

    Host() = default;

    /**
     * Clears hostname payload and unlinks this host entry from intrusive MRU
     * list lanes.
     */
    void ResetNameAndUnlink() noexcept;

    /**
     * Clears payload, unlinks list lanes, and deletes a heap-allocated host
     * node.
     */
    static void DestroyHeapNode(Host* host) noexcept;
  };

#if SCFA_PLATFORM_WINDOWS && SCFA_ARCH_X86
  SCFA_LAYOUT_ASSERT(sizeof(Host) == 0x28, "Host size must be 0x28");
#endif

  struct CHostManager
  {
    using HostMap = std::map<std::uint32_t, Host*>;

    std::mutex mLock;
    HostMap mHosts;
    TDatList<Host, void> mHostList;

    /**
     * Initializes host cache lock/map/list sentinel state.
     */
    CHostManager();

    /**
     * Clears host cache entries and resets intrusive list/map lanes on teardown.
     */
    ~CHostManager();

    /**
     * uint32_t Returns a cached hostname for `host` (host byte order) and updates MRU ordering. On cache miss, resolves
     * with getnameinfo and inserts into the MRU cache.
     */
    fa::string GetHostName(std::uint32_t host);

    /**
     * Compatibility overload that forwards to the value-returning variant.
     */
    fa::string& GetHostName(std::uint32_t host, fa::string& out);

  private:
    // FA binary: 0x4C entries, Moho binary: 0x0C entries.
    // FAF runtime follows FA behavior.
    static constexpr std::size_t kMaxEntriesFA = 0x4C;
    static constexpr std::size_t kMaxEntriesMoho = 0x0C;
    static constexpr std::size_t kMaxEntries = kMaxEntriesFA;

    /**
     * Move host to MRU front (no-op if already there).
     */
    void Touch(Host& h) noexcept;

    /**
     * Remove LRU entries until <= capacity.
     */
    void EvictIfNeeded() noexcept;

    /**
     * Linear search: map key for a given Host*. O(N), tolerable for N<=0x4C.
     */
    auto FindByValue(const Host* h) -> HostMap::iterator;

    /**
     * Reverse DNS via getnameinfo; falls back to dotted IPv4 on failure.
     */
    static fa::string ResolveHostName(std::uint32_t host);
  };
} // namespace moho
