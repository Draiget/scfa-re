// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <atomic>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstddef>
#include <cstdint>
#include <iterator>

#include <memory>
#include "scfa/core/containers/BitArray2D.h"
#include "scfa/core/containers/Rect2.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace scfa::HaStar
{
  /**
   * Added in our engine implementation (`sim_ParallelPath`): bumped by every `ClusterMap::DirtyRect`, so a path
   * search done ahead on a sim worker can tell that a cluster it read as clean may have changed since.
   */
  extern std::atomic<std::uint32_t> gClusterDirtyVersion;

  /**
   * Added in our engine implementation (`sim_ParallelPath`): called on the sim thread before a cluster map is written
   * (a dirty rect, a cluster rebuilt), so path searches running ahead on sim workers finish before the write.
   */
  extern void (*gClusterWriteHook)();

  /**
   * Added in our engine implementation (`sim_ParallelPath`): true on a thread whose path search runs ahead of its
   * turn. Such a search never writes a cluster map: a dirty cluster stops it (`tClusterAheadStopped`) where the
   * search on its turn would rebuild it.
   */
  extern thread_local bool tClusterAhead;
  extern thread_local bool tClusterAheadStopped;

  class ICache
  {
  public:
    /**
     * Initializes one `ICache` interface object by binding its vtable.
     */
    ICache();

    /** Drops the cache entry that owns `key` once its last `Cluster` handle released. */
    virtual void Evict(const void* key) = 0;
  };

  /**
   * The 9x9 passability window one level-1 cluster is built from: nine 16-bit
   * row masks (bit x set = cell passable), 0x12 bytes. The writer
   * (`OccupySourceBinding::GetOccupyData`) stores exactly nine words, the
   * contact extractor reads them as 16-bit rows, and the cluster cache keys on
   * the whole struct: its comparator and hash cover 0x12 bytes, and
   * `ClusterInternalCache<OccupationData>::Fetch` copies the key as four dwords
   * plus the word at +0x10.
   */
  struct OccupationData
  {
    std::uint16_t mRows[9];
  };
  SCFA_LAYOUT_ASSERT(sizeof(OccupationData) == 0x12, "OccupationData size must be 0x12");

  class Cluster
  {
  public:
    /**
     * Cluster node coordinate: one `(x, z)` cell pair packed into two
     * bytes. Trailing storage in `Data` is laid out as
     * `Node[nodeCount]` followed by `Edge[nodeCount*(nodeCount-1)/2]`.
     */
    struct Node
    {
      std::uint8_t x;
      std::uint8_t z;

      /**
       * Quantises the searched `cost` between `from` and `to` into the edge bucket byte, relative to their octile
       * distance (`max + 0.41421354f * min` of the axis deltas).
       */
      [[nodiscard]] static std::int8_t CostTo(const Node& from, const Node& to, float cost);
    };
    SCFA_LAYOUT_ASSERT(sizeof(Node) == 0x02, "Cluster::Node size must be 0x02");

    /**
     * Cluster edge bucket: one quantized `QuantizeEdgeCost` bucket value
     * packed into a single byte. A cluster of `n` nodes stores
     * `TriangularSize(n)` of them, the edge between nodes `a` and `b` at
     * `EdgeIndex(a, b)`.
     */
    struct Edge
    {
      std::int8_t cost;
    };
    SCFA_LAYOUT_ASSERT(sizeof(Edge) == 0x01, "Cluster::Edge size must be 0x01");

    /**
     * Number of edges between `n` nodes, `n(n-1)/2`. The name is the source's: `EraseUnconnectedNodes` asserts
     * `ioEdges.size() == TriangularSize(nnodes_used)` (Cluster.cpp:169).
     */
    [[nodiscard]] static constexpr std::uint32_t TriangularSize(
      const std::uint32_t n
    ) noexcept
    {
      return n * (n - 1u) / 2u;
    }

    /**
     * Position of the edge between nodes `a` and `b` in the triangular
     * table: row `max(a, b)`, column `min(a, b)`.
     */
    [[nodiscard]] static constexpr std::uint32_t EdgeIndex(
      const std::uint32_t a,
      const std::uint32_t b
    ) noexcept
    {
      return a < b ? a + TriangularSize(b) : b + TriangularSize(a);
    }

    /**
     * Refcounted cluster payload. Header layout:
     *   +0x00 mRefs          intrusive refcount
     *   +0x04 mReleaseObject  dispose-callback object (nullable)
     *   +0x08 mReleaseArg    dispose-callback argument
     *   +0x0C mNodeCount     trailing-array element count
     *   +0x0D mNodes[]       followed by edges (allocated inline)
     *
     * `mReleaseObject`/`mReleaseArg` are only ever populated by
     * `ClusterInternalCache<T>::Fetch` (a cache that hands out this handle arms
     * its own eviction callback here) and only ever read by
     * `ReleaseClusterData`'s refcount-zero path
     * (`scfa/core/algorithms/Cluster.cpp`), which dispatches through
     * `ICache::Evict`.
     */
    struct Data
    {
      std::int32_t mRefs;      // +0x00
      ICache* mReleaseObject;  // +0x04
      const void* mReleaseArg; // +0x08
      std::uint8_t mNodeCount; // +0x0C
      Node mNodes[1];          // +0x0D flexible tail

      /** The triangular edge table that follows `Node[mNodeCount]` in the same block. */
      [[nodiscard]] Edge* Edges() noexcept
      {
        return reinterpret_cast<Edge*>(mNodes + mNodeCount);
      }
      [[nodiscard]] const Edge* Edges() const noexcept
      {
        return reinterpret_cast<const Edge*>(mNodes + mNodeCount);
      }
    };
    SCFA_LAYOUT_ASSERT(offsetof(Data, mNodeCount) == 0x0C, "Cluster::Data::mNodeCount offset must be 0x0C");
    SCFA_LAYOUT_ASSERT(offsetof(Data, mNodes) == 0x0D, "Cluster::Data::mNodes offset must be 0x0D");

    /**
     * Shared zero-node sentinel payload (`mRefs=1`, no dispose callback,
     * `mNodeCount=0`). `ClusterBuild` seeds a fresh handle with this
     * sentinel and bumps its refcount before `SetData` allocates the real
     * payload; kept writable because the refcount is mutated at runtime.
     */
    static Data sDefaultConstructData;

    Data* mData{};

    Cluster() = default;

    /**
     * Copy-constructs a cluster handle and retains its shared data.
     */
    Cluster(const Cluster& other);

    /**
     * Assigns cluster shared-data with intrusive refcount ownership updates.
     */
    Cluster& operator=(const Cluster& other);

    /**
     * Releases a cluster shared-data reference and destroys it when refcount hits zero.
     */
    ~Cluster();

    /**
     * Quantizes one edge-cost ratio into a 0..31 bucket using
     * `ceil(ln(a / b) * 6)`.
     */
    [[nodiscard]] static float QuantizeEdgeCost(float a, float b);

    /**
     * Inverts `QuantizeEdgeCost`: scales `distance` by `exp(bucket / 6)`, read from a 32-entry table rather than
     * recomputed. The table lives and was verified entry-by-entry against `exp(q / 6)`.
     */
    [[nodiscard]] static float DequantizeEdgeCost(int bucket, float distance);

    /**
     * Octile distance between two of a cluster's boundary nodes: `max + min * (sqrt(2) - 1)`. Pairs with the stored
     * edge bucket, which only records how much worse the real path is than this straight-line lower bound.
     */
    [[nodiscard]] static float NodeOctileDistance(const Data& data, std::uint32_t lhs, std::uint32_t rhs);

    /** Replaces the cluster's shared payload. When the current payload has a different node count or is aliased. */
    void SetData(const Node* nodes, const Edge* edges, unsigned int nodeCount);

    /** Total-orders two cluster handles for the subcluster cache. Handles sharing the same payload compare equal. */
    [[nodiscard]] int cmp(const Cluster& other) const;
  };

  struct SubclusterData
  {
    Cluster mClusters[16];
    std::int32_t mLevel;
  };

  /**
   * Hashes one cluster handle's inline payload blob (the same span `Cluster::cmp` compares byte-for-byte) through
   * `scfa::HashBytes`. Used as the per-cluster mixing step of `SubclusterData`'s combined hash.
   */
  [[nodiscard]] unsigned int hash_value(const Cluster& cluster);

  struct Subcluster
  {
    Cluster* mArray;
    std::int32_t mWidth;
    std::int32_t mHeight;

    /**
     * Initializes an empty subcluster grid.
     */
    Subcluster();

    /**
     * Allocates and default-initializes a width x height cluster grid.
     */
    Subcluster(int width, int height);

    /**
     * Destroys all cluster elements and releases the backing array.
     */
    ~Subcluster();
  };

  class IOccupationSource
  {
  public:
    virtual void GetOccupationData(int worldX, int worldY, OccupationData& outData) = 0;
  };

  /**
   * The real backing object referenced by `ClusterCache`'s shared handle.
   * `scfa::HaStar::ClusterCache::ClusterCache()` constructs it directly in place - two
   * vtable writes at `this+0x00`/`this+0x2C`, no allocation of its own - so it is
   * `ClusterCache`'s target, not `ClusterCache` itself:
   * `boost::shared_ptr<ClusterCacheImpl>`'s own constructor
   * (`boost::shared_ptr_HaStar_ClusterCache_Impl::shared_ptr_HaStar_ClusterCache_Impl`)
   * is what allocates the `operator new(0x58)` block this type is built into, matching
   * `sizeof(ClusterCacheImpl) == 0x58` exactly. This is the `ClusterCache::Impl`
   * `BoostWrappers.h`'s `sp_counted_impl_p` comments already name as the managed type
   * of that shared_ptr.
   *
   * Full definition lives in `Cluster.cpp` (it embeds `ClusterInternalCache<T>`,
   * whose own storage is a TU-local `fa::hash_map` instantiation) -
   * only a pointer to it escapes this header.
   */
  class ClusterCacheImpl;

  struct ClusterCache
  {
    std::shared_ptr<ClusterCacheImpl> mImpl;

    /**
     * Releases the shared cache reference (`mImpl`'s own destructor).
     */
    ~ClusterCache();

    /**
     * Returns or builds a cluster from raw occupation data.
     */
    [[nodiscard]] Cluster FetchCluster(const OccupationData& occupationData);

    /**
     * Returns or builds a cluster from 4x4 child clusters at the lower level.
     */
    [[nodiscard]] Cluster FetchCluster(const SubclusterData& subclusterData);
  };

  /**
   * Points `outCache.mImpl` at the fresh `ClusterCacheImpl`, releasing any cache it held. Reached from
   * `PathTables::Impl::Impl()` (`moho/path/PathTables.cpp`).
   */
  void InitializeClusterCache(ClusterCache& outCache);

  /**
   * Builds a cluster payload from occupancy cell data: extracts boundary nodes, computes the pairwise octile-search
   * edge-cost matrix, drops unconnected nodes, and commits the surviving nodes/edges via `SetData`.
   */
  [[nodiscard]] Cluster ClusterBuild(const OccupationData& occupationData);

  /**
   * Builds a cluster payload from 4x4 lower-level child clusters.
   */
  [[nodiscard]] Cluster ClusterBuild(const SubclusterData& subclusterData);

  /**
   * Computes one cluster-aligned world rectangle for `(x,z)` and clamps it
   * against per-axis cluster bounds.
   */
  /**
   * Cell extent of one cluster at each hierarchy level.
   */
  inline constexpr std::uint8_t sClusterSize[4] = {1u, 8u, 32u, 128u};

  /**
   * `log2(sClusterSize[level])`, used to turn a cluster index into the world
   * coordinate of the cluster's origin with a shift.
   */
  inline constexpr std::uint8_t sClusterSizeLog2[4] = {0u, 3u, 5u, 7u};

  [[nodiscard]] inline scfa::Rect2i
  ClusterRect(int worldX, int worldZ, std::uint8_t level, int maxClusterX, int maxClusterZ);

  /**
   * Computes one clamped cluster-index rectangle from world-space `(x,z)`
   * coordinates, level shift, and per-axis cluster limits.
   */
  [[nodiscard]] inline scfa::Rect2i
  ClusterIndexRect(int worldX, int worldZ, std::uint8_t level, int maxClusterX, int maxClusterZ);

  class ClusterMap
  {
  public:
    /**
     * Initializes hierarchy levels/check-bit arrays for path-cluster background rebuilds.
     */
    ClusterMap(
      IOccupationSource* source,
      unsigned int widthM,
      unsigned int heightM,
      const ClusterCache& cache,
      unsigned int numLevels,
      const scfa::Rect2i& area
    );

    /**
     * Releases hierarchy/check-bit resources and cache weak/shared reference state.
     */
    ~ClusterMap();

    /**
     * Converts one world-space cell `(x,z)` into the corresponding
     * clamped cluster-index rectangle for the requested level.
     */
    [[nodiscard]] scfa::Rect2i ClusterIndexRect(int worldX, int worldZ, std::uint8_t level) const;

    /**
     * Expands one world-space rectangle to cluster-aligned world bounds for
     * the requested level and clamps to map dimensions.
     */
    [[nodiscard]] scfa::Rect2i ClusterRect(const scfa::Rect2i& worldRect, std::uint8_t level) const;

    /**
     * Cluster-aligned world rectangle containing the single cell `(x, z)` at `level`, clamped to this map's extent. A
     * thin forward to the free `scfa::HaStar::ClusterRect` supplying `mWidth` / `mHeight`.
     */
    [[nodiscard]] scfa::Rect2i ClusterRect(int worldX, int worldZ, std::uint8_t level) const;

    /**
     * Converts a world-space rectangle into clamped cluster-index bounds
     * for the requested path level.
     */
    [[nodiscard]] scfa::Rect2i ClusterIndexRect(const scfa::Rect2i& worldRect, std::uint8_t level) const;

    /**
     * Marks clustered occupancy caches dirty for the supplied world rect.
     */
    void DirtyRect(const scfa::Rect2i& worldRect);

    /**
     * Advances background cluster rebuild work using the caller-provided budget.
     */
    void BackgroundWork(int& budget);

    /**
     * Rebuilds one cluster node and updates check/progress bits.
     */
    [[nodiscard]] bool WorkOnCluster(int width, int height, int level, int& budget);

    /**
     * Added in our engine implementation (replay keyframes): the rebuild state and every cluster's data. A saved game
     * keeps none of it and rebuilds the map from the start of the load, which changes when path results arrive.
     */
    void SaveExact(scfa::WriteArchive* archive) const;
    void LoadExact(scfa::ReadArchive* archive, std::unordered_map<std::string, Cluster>& shared);

  public:
    std::uint32_t mNumLevels;
    std::int32_t mWidth;
    std::int32_t mHeight;
    IOccupationSource* mSrc;
    ClusterCache mCache;
    Subcluster mLevels[4];
    scfa::BitArray2D mCheckLevels[4];
    std::uint8_t mIsDone;
    std::uint8_t pad_89[3];
    std::uint32_t mProgress;
    scfa::Rect2i mArea;
  };

  /**
   * Added in our engine implementation (`sim_PathReplay`, moho/path/PathTables.cpp): for every cluster of every
   * level of one map, the value of `gClusterDirtySerial` when a `DirtyRect` last covered it (0: not since the
   * stamps were made). Only the maps a recorded path search read have stamps (`ClusterDirtyStampsFor` makes them).
   * A cluster whose stamp is not newer than the start of a search that read it, and whose check bit is clear, still
   * holds the data that search read: its data is only ever replaced by a rebuild, and only a dirty rect (or a load)
   * makes it need one.
   */
  struct ClusterDirtyStamps
  {
    std::vector<std::uint32_t> mLevels[4]; // [level][x + z * width], as `Subcluster::mArray`
  };

  /// Added in our engine implementation (`sim_PathReplay`): counts the
  /// `ClusterMap::DirtyRect` calls.
  extern std::uint32_t gClusterDirtySerial;

  /// Added in our engine implementation (`sim_PathReplay`): changes whenever a cluster map is
  /// made, freed or loaded.
  extern std::uint32_t gClusterMapEpoch;

  /// Added in our engine implementation (`sim_PathReplay`): called as a cluster map goes, before its clusters are
  /// released (null: none).
  extern void (*gClusterMapGoneHook)();

  /// Added in our engine implementation (`sim_PathReplay`): `map`'s stamps, made
  /// (all 0) on first use.
  [[nodiscard]] const ClusterDirtyStamps& ClusterDirtyStampsFor(const ClusterMap& map);

  /// Added in our engine implementation (`sim_PathReplay`): whether cluster `(x, z)` of `level` needs no rebuild
  /// (`WorkOnCluster`'s test).
  [[nodiscard]] bool ClusterIsClean(const ClusterMap& map, int level, int x, int z) noexcept;

  SCFA_LAYOUT_ASSERT(sizeof(ICache) == 0x04, "ICache size must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(Cluster) == 0x04, "Cluster size must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(SubclusterData) == 0x44, "SubclusterData size must be 0x44");
  SCFA_LAYOUT_ASSERT(sizeof(Subcluster) == 0x0C, "Subcluster size must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(IOccupationSource) == 0x04, "IOccupationSource size must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(ClusterCache) == 0x08, "ClusterCache size must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(ClusterMap) == 0xA0, "ClusterMap size must be 0xA0");

  SCFA_LAYOUT_ASSERT(offsetof(ClusterMap, mCache) == 0x10, "ClusterMap::mCache offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(ClusterMap, mLevels) == 0x18, "ClusterMap::mLevels offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(ClusterMap, mCheckLevels) == 0x48, "ClusterMap::mCheckLevels offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(ClusterMap, mIsDone) == 0x88, "ClusterMap::mIsDone offset must be 0x88");
  SCFA_LAYOUT_ASSERT(offsetof(ClusterMap, mProgress) == 0x8C, "ClusterMap::mProgress offset must be 0x8C");
  SCFA_LAYOUT_ASSERT(offsetof(ClusterMap, mArea) == 0x90, "ClusterMap::mArea offset must be 0x90");
  // Added in our engine implementation: the helpers the path search calls on every edge are defined here,
  // inline, so the path queue's search loop doesn't pay a call into this file for each one (same code as
  // before).

  inline scfa::Rect2i ClusterRect(
    const int worldX,
    const int worldZ,
    const std::uint8_t level,
    const int maxClusterX,
    const int maxClusterZ
  )
  {
    const std::uint8_t clusterSize =
      (level < std::size(sClusterSize)) ? sClusterSize[level] : sClusterSize[std::size(sClusterSize) - 1];
    const int alignMask = -static_cast<int>(clusterSize);
    const int clusterSizeSigned = static_cast<int>(clusterSize);

    scfa::Rect2i out{};
    out.z1 = (alignMask & (clusterSizeSigned + worldZ)) + 1;
    if (out.z1 >= maxClusterZ) {
      out.z1 = maxClusterZ;
    }

    out.x1 = (alignMask & (clusterSizeSigned + worldX)) + 1;
    if (out.x1 >= maxClusterX) {
      out.x1 = maxClusterX;
    }

    out.z0 = alignMask & (worldZ - 1);
    if (out.z0 < 0) {
      out.z0 = 0;
    }

    out.x0 = alignMask & (worldX - 1);
    if (out.x0 < 0) {
      out.x0 = 0;
    }

    return out;
  }

  inline scfa::Rect2i ClusterIndexRect(
    const int worldX,
    const int worldZ,
    const std::uint8_t level,
    const int maxClusterX,
    const int maxClusterZ
  )
  {
    const std::uint8_t shift = (level < std::size(sClusterSizeLog2))
      ? sClusterSizeLog2[level]
      : sClusterSizeLog2[std::size(sClusterSizeLog2) - 1];

    scfa::Rect2i out{};
    out.z1 = (worldZ >> shift) + 1;
    if (out.z1 >= maxClusterZ) {
      out.z1 = maxClusterZ;
    }

    out.x1 = (worldX >> shift) + 1;
    if (out.x1 >= maxClusterX) {
      out.x1 = maxClusterX;
    }

    out.z0 = (worldZ - 1) >> shift;
    if (out.z0 < 0) {
      out.z0 = 0;
    }

    out.x0 = (worldX - 1) >> shift;
    if (out.x0 < 0) {
      out.x0 = 0;
    }

    return out;
  }

  inline scfa::Rect2i ClusterMap::ClusterIndexRect(
    const int worldX,
    const int worldZ,
    const std::uint8_t level
  ) const
  {
    const std::uint8_t shift = (level < std::size(sClusterSizeLog2))
      ? sClusterSizeLog2[level]
      : sClusterSizeLog2[std::size(sClusterSizeLog2) - 1];

    return scfa::HaStar::ClusterIndexRect(worldX, worldZ, level, (mWidth >> shift), (mHeight >> shift));
  }

  /**
   * Cluster-aligned world rectangle containing the single cell `(x, z)`.
   */
  inline scfa::Rect2i ClusterMap::ClusterRect(
    const int worldX,
    const int worldZ,
    const std::uint8_t level
  ) const
  {
    return scfa::HaStar::ClusterRect(worldX, worldZ, level, mWidth, mHeight);
  }

  /** Inverts `QuantizeEdgeCost`. The 32 entries are `exp(q / 6)` for q in 0..31, copied bit for bit from the table. */
  inline float Cluster::DequantizeEdgeCost(
    const int bucket,
    const float distance
  )
  {
    static constexpr float kBucketScale[32] = {
      0x1p+0f,        0x1.2e6d9cp+0f, 0x1.6546d4p+0f, 0x1.a61294p+0f, 0x1.f29eb2p+0f, 0x1.268662p+1f, 0x1.5bf0aap+1f,
      0x1.9b0aeep+1f, 0x1.e596eap+1f, 0x1.1ed3fep+2f, 0x1.52d8ecp+2f, 0x1.904d06p+2f, 0x1.d8e64cp+2f, 0x1.17551ap+3f,
      0x1.49fe06p+3f, 0x1.85d6fep+3f, 0x1.cc8a94p+3f, 0x1.10085cp+4f, 0x1.415e5cp+4f, 0x1.7ba6f2p+4f, 0x1.c0818ap+4f,
      0x1.08ec72p+5f, 0x1.38f864p+5f, 0x1.71bb0ep+5f, 0x1.b4c902p+5f, 0x1.020018p+6f, 0x1.30ca9cp+6f, 0x1.68118ap+6f,
      0x1.a95ee6p+6f, 0x1.f6842p+6f,  0x1.28d38ap+7f, 0x1.5ea8acp+7f,
    };

    return kBucketScale[bucket] * distance;
  }

  /**
   * Octile distance between two of a cluster's boundary nodes.
   */
  inline float Cluster::NodeOctileDistance(
    const Data& data,
    const std::uint32_t lhs,
    const std::uint32_t rhs
  )
  {
    const float deltaX = std::fabs(static_cast<float>(data.mNodes[rhs].x) - static_cast<float>(data.mNodes[lhs].x));
    const float deltaZ = std::fabs(static_cast<float>(data.mNodes[rhs].z) - static_cast<float>(data.mNodes[lhs].z));

    return (deltaZ <= deltaX) ? (deltaZ * 0.41421354f) + deltaX : (deltaX * 0.41421354f) + deltaZ;
  }

} // namespace scfa::HaStar
