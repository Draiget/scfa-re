// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>

#include "platform/FieldOrder.h"
#include "scfa/core/utils/SharedPtrUtils.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/entity/Entity.h"
#include "moho/unit/core/Unit.h"
#include "moho/misc/Stats.h"
#include "moho/misc/StatItem.h"
#include "moho/misc/WeakPtr.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class WriteArchive;
  class RType;
} // namespace scfa

namespace moho
{
  struct SSyncWalkResult;
  class CAniPose;
  class CArmyImpl;
  class SimArmy;
  struct RMeshBlueprint;
  class RScmResource;
  class Sim;
  class Unit;
  enum EReconFlags : std::int32_t;

  /**
   * Per-army recon state block owned by `ReconBlip::mReconDat`.
   */
  struct SPerArmyReconInfo
  {
    std::uint8_t mNeedsFlush; // +0x00
    // Changed in our engine implementation (64-bit): what every refresh reads and writes, first
    // (platform/FieldOrder.h).
    SCFA_PACKED_PLACE(std::uint8_t mMaybeDead);
    SCFA_PACKED_PLACE(std::uint8_t pad_01_03[0x02]);
    SCFA_RETAIL_PLACE(std::uint8_t pad_01_03[0x03]); // +0x01
    std::uint32_t mReconFlags;                      // +0x04
    union
    {
      const RMeshBlueprint* mMeshTypeClassId; // +0x08
      RMeshBlueprint* mStiMesh;               // +0x08
    };
    SCFA_PACKED_PLACE(float mHealth);
    SCFA_PACKED_PLACE(float mMaxHealth);
    SCFA_PACKED_PLACE(float mFractionComplete);
    std::shared_ptr<RScmResource> mMesh;            // +0x0C
    std::shared_ptr<CAniPose> mPriorPose;           // +0x14
    std::shared_ptr<CAniPose> mPose;                // +0x1C
    SCFA_RETAIL_PLACE(float mHealth);               // +0x24
    SCFA_RETAIL_PLACE(float mMaxHealth);            // +0x28
    SCFA_RETAIL_PLACE(float mFractionComplete);     // +0x2C
    SCFA_RETAIL_PLACE(std::uint8_t mMaybeDead);     // +0x30
    SCFA_RETAIL_PLACE(std::uint8_t pad_31_33[0x03]); // +0x31

    /**
     * The implicit destructor: `mPose`, `mPriorPose`, then `mMesh` released.
     */
    ~SPerArmyReconInfo() = default;

    SPerArmyReconInfo() = default;

    /**
     * The implicit memberwise copy.
     */
    SPerArmyReconInfo(const SPerArmyReconInfo& other) = default;

    /**
     * The implicit memberwise assignment.
     */
    SPerArmyReconInfo& operator=(const SPerArmyReconInfo& other) = default;

    /**
     * Deserializes one per-army recon snapshot lane.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version);

    /**
     * Serializes one per-army recon snapshot lane.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version);

    static scfa::RType* sType;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SPerArmyReconInfo) == 0x34, "SPerArmyReconInfo size must be 0x34");

#if SCFA_ARCH_64BIT
  /**
   * Added in our engine implementation (64-bit): a blip's per-army records, held inside the blip for up to `kInline`
   * armies (more go to the heap), so a refresh reaches them without loading a vector's pointer and a block
   * elsewhere. The interface is the part of `fa::vector` the blip uses. Elements are built and destroyed in index
   * order, as the vector does, so the handles they hold are released in the same order. Saves still read and write a
   * `fa::vector`.
   */
  class CReconRecords
  {
  public:
    static constexpr std::size_t kInline = 16u;

    CReconRecords() noexcept = default;
    CReconRecords(const CReconRecords&) = delete;
    CReconRecords& operator=(const CReconRecords&) = delete;
    ~CReconRecords()
    {
      clear();
    }

    [[nodiscard]] SPerArmyReconInfo* begin() noexcept
    {
      return mFirst;
    }
    [[nodiscard]] const SPerArmyReconInfo* begin() const noexcept
    {
      return mFirst;
    }
    [[nodiscard]] SPerArmyReconInfo* end() noexcept
    {
      return mLast;
    }
    [[nodiscard]] const SPerArmyReconInfo* end() const noexcept
    {
      return mLast;
    }
    [[nodiscard]] std::size_t size() const noexcept
    {
      return static_cast<std::size_t>(mLast - mFirst);
    }
    [[nodiscard]] SPerArmyReconInfo& operator[](
      const std::size_t index
    ) noexcept
    {
      return mFirst[index];
    }
    [[nodiscard]] const SPerArmyReconInfo& operator[](
      const std::size_t index
    ) const noexcept
    {
      return mFirst[index];
    }

    /// `count` copies of `value`; the blip calls it once, while empty.
    void resize(
      const std::size_t count,
      const SPerArmyReconInfo& value
    )
    {
      clear();
      if (count > kInline) {
        mHeap.resize(count, value);
        mFirst = mHeap.begin();
        mLast = mHeap.end();
        return;
      }
      SPerArmyReconInfo* const slots = Slots();
      for (std::size_t i = 0u; i < count; ++i) {
        ::new (static_cast<void*>(slots + i)) SPerArmyReconInfo(value);
      }
      mFirst = slots;
      mLast = slots + count;
    }

    /// The records of a loaded save.
    void AssignFrom(
      const fa::vector<SPerArmyReconInfo>& records
    )
    {
      clear();
      const std::size_t count = static_cast<std::size_t>(records.end() - records.begin());
      if (count > kInline) {
        mHeap = records;
        mFirst = mHeap.begin();
        mLast = mHeap.end();
        return;
      }
      SPerArmyReconInfo* const slots = Slots();
      for (std::size_t i = 0u; i < count; ++i) {
        ::new (static_cast<void*>(slots + i)) SPerArmyReconInfo(records.begin()[i]);
      }
      mFirst = slots;
      mLast = slots + count;
    }

    /// The records as a vector, for saving.
    [[nodiscard]] fa::vector<SPerArmyReconInfo> ToVector() const
    {
      fa::vector<SPerArmyReconInfo> records;
      records.reserve(size());
      for (const SPerArmyReconInfo& record : *this) {
        records.push_back(record);
      }
      return records;
    }

    void clear() noexcept
    {
      if (mFirst != nullptr && mFirst == Slots()) {
        for (SPerArmyReconInfo* record = mFirst; record != mLast; ++record) {
          record->~SPerArmyReconInfo();
        }
      } else {
        mHeap.clear();
      }
      mFirst = nullptr;
      mLast = nullptr;
    }

  private:
    [[nodiscard]] SPerArmyReconInfo* Slots() noexcept
    {
      return reinterpret_cast<SPerArmyReconInfo*>(mSlots);
    }

    SPerArmyReconInfo* mFirst = nullptr;
    SPerArmyReconInfo* mLast = nullptr;
    alignas(SPerArmyReconInfo) unsigned char mSlots[kInline * sizeof(SPerArmyReconInfo)];
    fa::vector<SPerArmyReconInfo> mHeap;
  };
#endif
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mNeedsFlush) == 0x00,
    "SPerArmyReconInfo::mNeedsFlush offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mReconFlags) == 0x04,
    "SPerArmyReconInfo::mReconFlags offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mMeshTypeClassId) == 0x08,
    "SPerArmyReconInfo::mMeshTypeClassId offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SPerArmyReconInfo, mStiMesh) == 0x08, "SPerArmyReconInfo::mStiMesh offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SPerArmyReconInfo, mMesh) == 0x0C, "SPerArmyReconInfo::mMesh offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mPriorPose) == 0x14,
    "SPerArmyReconInfo::mPriorPose offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SPerArmyReconInfo, mPose) == 0x1C, "SPerArmyReconInfo::mPose offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SPerArmyReconInfo, mHealth) == 0x24, "SPerArmyReconInfo::mHealth offset must be 0x24");
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mMaxHealth) == 0x28,
    "SPerArmyReconInfo::mMaxHealth offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mFractionComplete) == 0x2C,
    "SPerArmyReconInfo::mFractionComplete offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SPerArmyReconInfo, mMaybeDead) == 0x30,
    "SPerArmyReconInfo::mMaybeDead offset must be 0x30"
  );

  /**
   * Constant unit data slice stored on a `ReconBlip` for `CreateInterface` dispatch.
   *
   * Binary layout is identical to `SSTIUnitConstantData` and `SCreateUnitConstantData`;
   * named separately here to tie the ownership to the recon blip copy path.
   */
  struct SReconBlipUnitConstData
  {
    std::uint8_t mBuildStateTag = 0; // +0x00
    SCFA_PACKED_PLACE(std::uint8_t mFake = 0);
    SCFA_RETAIL_PLACE(std::uint8_t mPad01[3] = {}); // +0x01
    std::shared_ptr<Stats<StatItem>> mStatsRoot{}; // +0x04
    SCFA_RETAIL_PLACE(std::uint8_t mFake = 0);     // +0x0C
    SCFA_RETAIL_PLACE(std::uint8_t mPad0D[3] = {}); // +0x0D
  };

  SCFA_LAYOUT_ASSERT(sizeof(SReconBlipUnitConstData) == 0x10, "SReconBlipUnitConstData size must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(SReconBlipUnitConstData, mStatsRoot) == 0x04,
    "SReconBlipUnitConstData::mStatsRoot offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SReconBlipUnitConstData, mFake) == 0x0C,
    "SReconBlipUnitConstData::mFake offset must be 0x0C"
  );

#if SCFA_ARCH_64BIT
  /// Added in our engine implementation (ReconBlip.cpp): Refresh rewrites the unit-data flag copies
  /// only when one changed.
  extern bool sim_BlipRefreshShadow;
  extern bool sim_BlipHotFlags;
  /// Added in our engine implementation (64-bit): the blip refresh reads its unit's attachment only when the
  /// unit's hint says it may be attached (ReconBlip::Refresh).
  extern bool sim_BlipBusyHint;
#endif
  /// Added in our engine implementation (ReconBlip.cpp): the refresh walk asks for the next
  /// blips' lines ahead.
  extern bool sim_BlipRefreshPrefetch;

  class ReconBlip final : public Entity, public InstanceCounter<ReconBlip>
  {
  public:
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    [[nodiscard]] static scfa::RType* StaticGetClass();

    static scfa::RType* sType;
    static scfa::RType* sPointerType;

    /**
     * Lazily resolves and caches the reflection descriptor for `ReconBlip*`.
     */
    [[nodiscard]] static scfa::RType* GetPointerType();

    /**
     * Constructs serializer-load baseline state for `ReconBlip`.
     */
    explicit ReconBlip(Sim* sim);

    /**
     * Constructs a recon blip from `unit`, allocates a 0x3xx-family entity id,
     * initializes per-army recon state storage, and performs an initial refresh.
     */
    ReconBlip(Unit* sourceUnit, Sim* sim, bool fake);

    /**
     * Destroys per-army recon lanes, releases unit-const/variable payload ownership and unlinks creator weak-link
     * storage before base teardown (`InstanceCounter<ReconBlip>`'s -1 among it).
     */
    ~ReconBlip() override;

    /**
     * Reads serializer construct args (`Sim*`), allocates one `ReconBlip`, and
     * returns it as an unowned construct result.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Copies constant-data from this blip (mUnitConstDat) into a `SCreateUnitParams` packet and appends it to
     * `syncData->mNewUnits`, then marks `mInterfaceCreated = 1`.
     */
    void CreateInterface(SSyncData* syncData) override;

    /** Copies the creator unit's Vision range into this blip's intel attributes (when the creator is alive). */
    void SyncInterface(SSyncData* syncData) override;
    /// `SyncInterface`'s whole unit record, and everything after the unit record.
    void QueueBlipWholeUnitRecord(
      SSyncData* syncData,
      SSTIUnitVariableData& varData,
      SPerArmyReconInfo& reconInfo,
      bool creatorAlive,
      std::int32_t creatorStunTicks
    );
    void SyncInterfaceTail(SSyncData* syncData, Unit* creator, SPerArmyReconInfo& reconInfo);
    /// `Refresh`'s writes of the source's busy flag and attribute flags into mUnitVarDat.
    void RefreshUnitDataCopies(bool sourceBusy, bool sourceReclaimable, bool sourceCapturable);

    /// Added in our engine implementation (`sim_ParallelSyncWalk`, on a sim worker): `Sync` for a blip the focus
    /// army doesn't see and has no interface for; any other is left to the sim thread.
    void PrepareSyncWalk(SSyncWalkResult& result);

    /**
     * Recomputes base entity visibility lanes, then applies focused-army recon
     * flush gating to the blip visibility state.
     */
    void UpdateVisibility() override;

    /**
     * Returns one typed reflection reference for this recon blip instance.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Runtime identity virtual for entity recon blips.
     */
    ReconBlip* IsReconBlip() override;

    /**
     * Returns the source unit blueprint pointer stored on this blip.
     */
    [[nodiscard]] const RUnitBlueprint* GetBlueprint() const;

    /**
     * Returns the linked source-unit pointer from `mCreator` or null when this
     * blip is detached.
     */
    [[nodiscard]] Unit* GetCreator() const noexcept;

    /**
     * Returns one army-local recon bitmask by direct army-index lane lookup.
     */
    [[nodiscard]] EReconFlags GetFlags(std::int32_t armyIndex) const;

    /**
     * Returns one army-local recon bitmask by owning army object.
     */
    [[nodiscard]] EReconFlags GetFlags(CArmyImpl* army) const;

    /**
     * Resolves one blip target point: source-unit target point plus jam offset when linked, otherwise root-bone
     * position with blueprint collision-y offset lift.
     */
    [[nodiscard]] moho::math::Vector3f GetTargetPoint(std::int32_t targetPoint);

    /**
     * Selects one above-water target-point lane by delegating to source unit
     * when linked, otherwise by comparing blip elevation against water level.
     */
    bool PickTargetPointAboveWater(std::int32_t& outTargetPoint) const;

    /**
     * Selects one below-water target-point lane by delegating to source unit
     * when linked, otherwise by comparing blip elevation against water level.
     */
    bool PickTargetPointBelowWater(std::int32_t& outTargetPoint) const;

    /**
     * Refreshes cached transform/visual words from the linked source unit.
     */
    void Refresh();

    /**
     * Destroys this blip once no army still tracks it and source retention rules
     * are no longer satisfied.
     */
    void DestroyIfUnused();

    [[nodiscard]] Unit* GetSourceUnit() const noexcept;

    /// Added in our engine implementation (`sim_ParallelBlipRefresh`): what `Refresh`
    /// would touch. Only reads.
    enum class ERefreshReach : std::uint8_t
    {
      Nothing, // no living source
      Own,     // this blip only
      Shared,  // also the sim's dirty list or the underlay paths
      Script,  // also calls OnLayerChange
    };
    [[nodiscard]] ERefreshReach RefreshReach() const;
    [[nodiscard]] bool IsFake() const noexcept;
    /// Added in our engine implementation (sim_BlipRefreshPrefetch): asks for the lines Refresh reads
    /// first in this blip.
    void PrefetchRefresh() const noexcept;
    /// Added in our engine implementation (sim_BlipRefreshPrefetch): asks for the source unit's lines Refresh reads.
    void PrefetchRefreshSource() const noexcept;
    /**
     * The army's recon block, const when the blip is: one body for both (added in our
     * engine implementation).
     */
    template <class Self>
    [[nodiscard]] auto GetPerArmyReconInfo(
      this Self& self,
      const std::int32_t armyIndex
    ) noexcept -> decltype(self.mReconDat.begin())
    {
      if (armyIndex < 0 || self.mReconDat.begin() == nullptr || self.mReconDat.end() == nullptr) {
        return nullptr;
      }
      const std::ptrdiff_t count = self.mReconDat.end() - self.mReconDat.begin();
      return armyIndex < count ? self.mReconDat.begin() + armyIndex : nullptr;
    }

  public:
    /// Added in our engine implementation: stores an army's recon flags and keeps the mask of armies that know
    /// something of the blip.
    void SetReconFlags(std::int32_t armyIndex, std::uint32_t flags) noexcept;

    /// Added in our engine implementation: one bit for each army below 32 whose recon flags are set; all ones where
    /// the blip has no mask.
    [[nodiscard]] std::uint32_t KnownByArmies() noexcept
    {
#if SCFA_ARCH_64BIT
      return std::atomic_ref(mKnownByArmies).load(std::memory_order_relaxed);
#else
      return 0xFFFFFFFFu;
#endif
    }

    /// Added in our engine implementation: the mask from the records, after a
    /// load.
    void RebuildKnownByArmies() noexcept;

    /// Added in our engine implementation (sim_BlipPoseHint): army `armyIndex`'s record may now
    /// hold a pose handle.
    void NotePoseMay(
      const std::int32_t armyIndex
    ) noexcept
    {
#if SCFA_ARCH_64BIT
      if (armyIndex >= 0 && armyIndex < 32) {
        std::atomic_ref(mPoseMay).fetch_or(1u << armyIndex, std::memory_order_relaxed);
      }
#else
      (void)armyIndex;
#endif
    }

    /// Added in our engine implementation (sim_BlipPoseHint): false only when army `armyIndex`'s record
    /// holds no pose handle.
    [[nodiscard]] bool PoseMay(
      const std::int32_t armyIndex
    ) noexcept
    {
#if SCFA_ARCH_64BIT
      return armyIndex < 0 || armyIndex >= 32 ||
        (std::atomic_ref(mPoseMay).load(std::memory_order_relaxed) >> armyIndex & 1u) != 0u;
#else
      (void)armyIndex;
      return true;
#endif
    }

    /// Added in our engine implementation (sim_BlipPoseHint): the by-blip refresh read both of the record's
    /// pose handles empty.
    void ClearPoseMay(
      const std::int32_t armyIndex
    ) noexcept
    {
#if SCFA_ARCH_64BIT
      if (armyIndex >= 0 && armyIndex < 32) {
        std::atomic_ref(mPoseMay).fetch_and(~(1u << armyIndex), std::memory_order_relaxed);
      }
#else
      (void)armyIndex;
#endif
    }

    /// Added in our engine implementation (sim_ReconRefreshSkip): army `armyIndex`'s record was written outside
    /// the by-blip refresh.
    void ClearReconSynced(
      const std::int32_t armyIndex
    ) noexcept
    {
#if SCFA_ARCH_64BIT
      if (armyIndex >= 0 && armyIndex < 32) {
        std::atomic_ref(mReconSynced).fetch_and(~(1u << armyIndex), std::memory_order_relaxed);
      }
#else
      (void)armyIndex;
#endif
    }

    WeakPtr<Unit> mCreator; // +0x270
#if SCFA_ARCH_64BIT
    // One army's bit changes on the sim thread while workers refresh the records of the others.
    std::uint32_t mKnownByArmies = 0u;
    // Added in our engine implementation (sim_ReconRefreshSkip): bit a = army a's record already holds what a
    // by-blip refresh would write for a source unit equal to the summary below, and holds no poses. Any other
    // writer of the record (flags, the per-army refresh) clears the bit; workers and the sim thread change it,
    // so it is atomic.
    std::uint32_t mReconSynced = 0u;
    // The source unit's values the synced records hold (bit for bit), written only by the by-blip refresh.
    float mSumHealth = 0.0f;
    float mSumMaxHealth = 0.0f;
    float mSumFraction = 0.0f;
    const RMeshBlueprint* mSumMesh = nullptr;
    std::uint8_t mSumDead = 0u;
    std::uint32_t mSumValid = 0u; // the gReconSkipGeneration it was made in; 0: none
    /// Added in our engine implementation (sim_SyncUnitDelta): 1 once a whole unit record of this blip went out and
    /// its custom name and attribute flags have not changed since.
    std::uint8_t mSyncColdSent = 0u;
    /// Added in our engine implementation (sim_BlipRefreshShadow): bit 0 set: bits 1-3 hold the busy, reclaimable
    /// and capturable values Refresh last wrote into mUnitVarDat (nothing else writes them).
    std::uint8_t mRefreshShadow = 0u;
    /// Added in our engine implementation (sim_BlipHotFlags): a copy of mUnitConstDat.mFake beside the source
    /// link, which every reader of the flag has just read (written where the flag is: the constructor and a load).
    std::uint8_t mFakeHot = 0u;
    /// Added in our engine implementation (sim_BlipHotFlags): 1 while mUnitVarDat.mCustomName is known to be empty
    /// (UpdateBlip wrote it so; nothing else writes it but a load, which clears this).
    std::uint8_t mNameKnownEmpty = 0u;
#endif
    // Changed in our engine implementation (64-bit): the jam offset and the stale flag next to the source, as
    // every step's Refresh reads the offset (platform/FieldOrder.h).
    SCFA_PACKED_PLACE(moho::math::Vector3f mJamOffset);
    SCFA_PACKED_PLACE(std::uint8_t mDeleteWhenStale);
    SCFA_PACKED_PLACE(std::uint8_t mPad279[0x03]);
#if SCFA_ARCH_64BIT
    // Added in our engine implementation (sim_BlipPoseHint), in what was padding before the records: bit a = army a's
    // record may hold a pose handle. Every write of a record's pose handles sets its bit (the per-army refresh and
    // both handle exchanges; a new blip and a load start with all bits set); only the by-blip refresh clears a bit,
    // after reading both handles of that record empty. Workers of different armies set bits at once, so it is changed
    // atomically.
    std::uint32_t mPoseMay = ~0u;
#endif
    // Changed in our engine implementation (64-bit): the per-army records' vector and the fake flag next to the
    // source, as every army's refresh reads the three (platform/FieldOrder.h). The destructor empties the
    // members in between itself.
    SCFA_PACKED_PLACE(CReconRecords mReconDat);
    SCFA_RETAIL_PLACE(std::uint8_t mDeleteWhenStale); // +0x278
    SCFA_RETAIL_PLACE(std::uint8_t mPad279[0x03]);    // +0x279
    SCFA_RETAIL_PLACE(moho::math::Vector3f mJamOffset); // +0x27C
    SReconBlipUnitConstData mUnitConstDat;           // +0x288
    SSTIUnitVariableData mUnitVarDat;                          // +0x298
    SCFA_RETAIL_PLACE(fa::vector<SPerArmyReconInfo> mReconDat); // +0x4C0
  };

  SCFA_LAYOUT_ASSERT(offsetof(ReconBlip, mCreator) == 0x270, "ReconBlip::mCreator offset must be 0x270");
  SCFA_LAYOUT_ASSERT(
    offsetof(ReconBlip, mDeleteWhenStale) == 0x278,
    "ReconBlip::mDeleteWhenStale offset must be 0x278"
  );
  SCFA_LAYOUT_ASSERT(offsetof(ReconBlip, mJamOffset) == 0x27C, "ReconBlip::mJamOffset offset must be 0x27C");
  SCFA_LAYOUT_ASSERT(offsetof(ReconBlip, mUnitConstDat) == 0x288, "ReconBlip::mUnitConstDat offset must be 0x288");
  SCFA_LAYOUT_ASSERT(offsetof(ReconBlip, mUnitVarDat) == 0x298, "ReconBlip::mUnitVarDat offset must be 0x298");
  SCFA_LAYOUT_ASSERT(offsetof(ReconBlip, mReconDat) == 0x4C0, "ReconBlip::mReconDat offset must be 0x4C0");
  SCFA_LAYOUT_ASSERT(sizeof(ReconBlip) == 0x4D0, "ReconBlip size must be 0x4D0");
} // namespace moho
