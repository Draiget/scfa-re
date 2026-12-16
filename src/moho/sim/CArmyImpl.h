// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "../../scfa/core/containers/FastVector.h"
#include "../containers/BVIntSet.h"
#include "../../legacy/containers/String.h"
#include "../../legacy/containers/Vector.h"
#include "../entity/EntityCategoryReflection.h"
#include "ESquadClass.h"
#include "SimArmy.h"
#include "STIMap.h"
#include "moho/math/Vector2.h"

namespace LuaPlus
{
  class LuaObject;
}

namespace moho
{
  class Entity;
  class Sim;
  class CInfluenceMap;
  class CAiBrain;
  class CAiReconDBImpl;
  class CArmyStats;
  class CPlatoon;
  class CEconomy;
  class CIntelGrid;
  class UserArmy;
  class Unit;
  struct ArmyLaunchInfo;

  struct ArmyPool
  {
    // +0x00..+0x2F: fastvector_n header + inline platoon pointer storage
    // (start_, end_, capacity_, originalVec_, inlineVec_[8]). This is the
    // whole struct -- what was previously modeled as a trailing `unknown30`
    // scalar at ArmyPool+0x30 is not part of ArmyPool at all: it is the
    // `myProxy_` (debug-iterator) lane of the adjacent, separate
    // `CArmyImpl::UnitCategorySets` real `fa::vector<EntitySetTemplate<Unit>>`
    // member that starts immediately after this struct (CArmyImpl+0x258).
    scfa::fastvector_n<CPlatoon*, 8> platoons;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(scfa::fastvector_n<CPlatoon*, 8>) == 0x30,
    "scfa::fastvector_n<CPlatoon*,8> size must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(sizeof(ArmyPool) == 0x30, "ArmyPool size must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(ArmyPool, platoons) == 0x00, "ArmyPool::platoons offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(ArmyPool, platoons.start_) == 0x00, "ArmyPool::platoons.start_ offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(ArmyPool, platoons.end_) == 0x04, "ArmyPool::platoons.end_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(ArmyPool, platoons.capacity_) == 0x08,
    "ArmyPool::platoons.capacity_ offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ArmyPool, platoons.originalVec_) == 0x0C,
    "ArmyPool::platoons.originalVec_ offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ArmyPool, platoons.inlineVec_) == 0x10,
    "ArmyPool::platoons.inlineVec_ offset must be 0x10"
  );

  class CArmyImpl : public SimArmy
  {
  public:
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Initializes CArmyImpl-owned runtime pointer lanes and inline platoon
     * pool header storage.
     */
    CArmyImpl();

    /**
     * Builds one scenario-launched army from Lua setup data, command-source launch state, and scenario options, then
     * creates the per-army runtime economy, brain, recon, influence-map, platoon-pool, and path queue lanes.
     */
    CArmyImpl(
      Sim* sim,
      std::int32_t armyIndex,
      const ArmyLaunchInfo& launchInfo,
      const LuaPlus::LuaObject& armySetup,
      const LuaPlus::LuaObject& scenarioInfoOptions,
      bool isFocusArmy
    );

    /**
     * Destroys CArmyImpl runtime state and releases owned per-army systems.
     */
    ~CArmyImpl() override;

    Sim* GetSim() override;
    bool IsHuman() override;
    const char* GetArmyType() override;
    void SetArmyPlans(const fa::string& armyPlans) override;
    const char* GetArmyPlans() override;
    CInfluenceMap* GetIGrid() override;
    CAiBrain* GetArmyBrain() override;
    CAiReconDBImpl* GetReconDB() override;
    CEconomy* GetEconomy() override;
    void GenerateArmyStart() override;
    void SetArmyStart(const moho::math::Vector2f& startPosition) override;
    void GetArmyStartPos(moho::math::Vector2f& outStartPosition) override;
    void SetAlliance(std::uint32_t armyId, int relationIndex) override;

    /**
     * Updates ally-visibility flag from current focused-army sync filter.
     */
    void SetCanSee(std::int32_t focusArmyIndex);

    /**
     * Emits playable-rect debug contour lines when debug convar is enabled.
     */
    void RenderDebugPlayableRect();

    /**
     * Removes idle/empty platoons and dispatches platoon destroy script hooks.
     */
    void CleanUpPlatoons();

    void OnCommandSourceTerminated(std::uint32_t sourceId) override;

    /**
     * Executes this army's per-tick update path (visibility, AI tasks, and
     * debug/stat refresh lanes).
     */
    void OnTick() override;
    SSTIArmyConstantData* CopyArmyConstantData(SSTIArmyConstantData* outBuffer) override;
    SSTIArmyVariableData* CopyArmyVariableData(SSTIArmyVariableData* outBuffer) override;
    CArmyStats* GetArmyStats() override;
    float GetArmyUnitCostTotal() override;
    void* GetPathFinder() override;
    std::shared_ptr<void>* SetUnknownSharedRef(std::shared_ptr<void>* value) override;
    std::shared_ptr<void>* GetUnknownSharedRef(std::shared_ptr<void>* outValue) override;
    void SetPathPreview(const SArmyPathPreview& preview) override;
    void GetPlatoonsList(ArmyPool& outPool) override;
    CPlatoon* MakePlatoon(const char* platoonName, const char* aiPlan) override;
    CPlatoon* GetPlatoonByName(const char* platoonName) override;
    CPlatoon* GetPlatoonFor(Unit* unit, ESquadClass* outSquadClass) override;
    /**
     * Removes one uniquely-named platoon from this army and destroys it.
     */
    void DisbandPlatoonUniquelyNamed(const char* platoonName) override;

    /**
     * Removes one platoon pointer from this army and destroys it.
     */
    void DisbandPlatoon(CPlatoon* platoon) override;
    /**
     * Removes all provided units from their current platoons, then appends
     * that unit set into the unassigned squad of the named platoon.
     */
    void AssignUnitsToPlatoon(const EntitySetTemplate<Unit>* units, const char* platoonName) override;
    void RemoveFromPlatoon(Unit* unit) override;
    void RemoveUnitsFromPlatoons(const EntitySetTemplate<Unit>* units) override;
    int GetNumPlatoonsTemplateNamed(const char* templateName) override;
    int GetNumPlatoonWithPlan(const char* planName) override;
    int CountUnitsInBoundsXZ(
      const moho::math::Vector3f& minBounds,
      const moho::math::Vector3f& maxBounds,
      const EntitySetTemplate<Unit>& unitSet
    ) override;
    void UpdateAIDebugPlatoonStats(Unit* unit) override;
    void AddUnitToCategorySet(Unit* unit) override;
    bool ConsumeUnitFromCategorySet(Unit* unit) override;
    void* GetUnits(void* outUnits, void* filterBuckets) override;
    fa::vector<CArmyImpl*>* GetAlliedArmies(fa::vector<CArmyImpl*>* outArmyList) override;
    float GetUnitCap() override;
    void SetUnitCap(float unitCap) override;
    bool IgnoreUnitCap() override;
    void SetUseUnitCap(bool useUnitCap) override;
    void SetIgnorePlayableRect(bool ignorePlayableRect) override;
    bool UseWholeMap() override;
    void AddBuildRestriction(void* restriction) override;
    void RemoveBuildRestriction(void* restriction) override;
    void SetNoRushTimer(float seconds) override;
    void SetNoRushRadius(float radius) override;
    void SetNoRushOffset(float offsetX, float offsetY) override;
    std::int32_t GetPathcapLand() override;
    std::int32_t GetPathcapSea() override;
    std::int32_t GetPathcapBoth() override;

    /**
     * Deserializes CArmyImpl-owned runtime fields and dependent owned pointers.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes CArmyImpl-owned runtime fields and dependent owned pointers.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Reads owned platoon pointers until null terminator and appends them into
     * the platoon pool.
     */
    void DeserializePlatoons(scfa::ReadArchive* archive);

    /**
     * Writes owned platoon pointers from the platoon pool and emits a null
     * pointer terminator.
     */
    void SerializePlatoons(scfa::WriteArchive* archive) const;

  public:
    // +0x00 vfptr (SimArmy), +0x04 alignment padding, +0x08..+0x1E8 the
    // replicated IArmy payload (mConstDat / mVarDat, see IArmy.h). This class's
    // own state starts here.
    SCFA_PACKED_PLACE(Sim* Simulation);                                      // 0x01E8
    SCFA_PACKED_PLACE(CAiBrain* AiBrain);                                    // 0x01EC
    SCFA_PACKED_PLACE(CAiReconDBImpl* AiReconDb);                            // 0x01F0
    SCFA_PACKED_PLACE(CEconomy* EconomyInfo);                                // 0x01F4
    SCFA_PACKED_PLACE(CArmyStats* Stats);                                    // 0x0214
    SCFA_PACKED_PLACE(CInfluenceMap* InfluenceMap);                          // 0x0218
    SCFA_PACKED_PLACE(PathQueue* PathFinder);                                // 0x021C
    SCFA_PACKED_PLACE(ArmyPool PlatoonPool);                                 // 0x0228
    SCFA_PACKED_PLACE(fa::vector<EntitySetTemplate<Unit>> UnitCategorySets); // 0x0258
    SCFA_PACKED_PLACE(std::uint32_t UnitCategoryBaseIndex);                  // 0x0268
    SCFA_PACKED_PLACE(std::uint32_t UnitCategoryMaxIndex);                   // 0x026C
    SCFA_PACKED_PLACE(float UnitCapacity);                                   // 0x0270
    SCFA_PACKED_PLACE(std::uint8_t IgnoreUnitCapFlag);                       // 0x0274
    SCFA_PACKED_PLACE(std::int32_t PathCapacityLand);                        // 0x0278
    SCFA_PACKED_PLACE(std::int32_t PathCapacitySea);                         // 0x027C
    SCFA_PACKED_PLACE(std::int32_t PathCapacityBoth);                        // 0x0280
    SCFA_RETAIL_PLACE(Sim* Simulation);                                      // 0x01E8
    SCFA_RETAIL_PLACE(CAiBrain* AiBrain);                                    // 0x01EC
    SCFA_RETAIL_PLACE(CAiReconDBImpl* AiReconDb);                            // 0x01F0
    SCFA_RETAIL_PLACE(CEconomy* EconomyInfo);                                // 0x01F4
    fa::string ArmyPlans;                       // 0x01F8
    SCFA_RETAIL_PLACE(CArmyStats* Stats);       // 0x0214
    SCFA_RETAIL_PLACE(CInfluenceMap* InfluenceMap); // 0x0218
    SCFA_RETAIL_PLACE(PathQueue* PathFinder);       // 0x021C
    std::shared_ptr<void> UnknownShared220;     // 0x0220
    SCFA_RETAIL_PLACE(ArmyPool PlatoonPool);    // 0x0228
    /**
     * Real `fa::vector<EntitySetTemplate<Unit>>` (0x258: myProxy_, 0x25C:
     * first_/begin, 0x260: last_/end, 0x264: end_/capacityEnd), one
     * per-category-bit-index cached unit set.
     */
    SCFA_RETAIL_PLACE(fa::vector<EntitySetTemplate<Unit>> UnitCategorySets); // 0x0258
    SCFA_RETAIL_PLACE(std::uint32_t UnitCategoryBaseIndex);                  // 0x0268
    SCFA_RETAIL_PLACE(std::uint32_t UnitCategoryMaxIndex);                   // 0x026C
    SCFA_RETAIL_PLACE(float UnitCapacity);                                   // 0x0270
    SCFA_RETAIL_PLACE(std::uint8_t IgnoreUnitCapFlag);                       // 0x0274
    char pad_0275[3];                                     // 0x0275
    SCFA_RETAIL_PLACE(std::int32_t PathCapacityLand);     // 0x0278
    SCFA_RETAIL_PLACE(std::int32_t PathCapacitySea);      // 0x027C
    SCFA_RETAIL_PLACE(std::int32_t PathCapacityBoth);     // 0x0280
    char pad_0284[4];                                     // 0x0284
  };

  // The IArmy payload ends at +0x1E8 (vfptr + padding + 0x1E0); this pins the
  // base at +0x08 from the derived side.
  SCFA_LAYOUT_ASSERT(offsetof(CArmyImpl, Simulation) == 0x1E8, "CArmyImpl::Simulation offset must be 0x1E8");
  SCFA_LAYOUT_ASSERT(offsetof(CArmyImpl, ArmyPlans) == 0x1F8, "CArmyImpl::ArmyPlans offset must be 0x1F8");
  SCFA_LAYOUT_ASSERT(offsetof(CArmyImpl, InfluenceMap) == 0x218, "CArmyImpl::InfluenceMap offset must be 0x218");
  SCFA_LAYOUT_ASSERT(offsetof(CArmyImpl, PathFinder) == 0x21C, "CArmyImpl::PathFinder offset must be 0x21C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CArmyImpl, UnknownShared220) == 0x220,
    "CArmyImpl::UnknownShared220 offset must be 0x220"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CArmyImpl, PlatoonPool) == 0x228, "CArmyImpl::PlatoonPool offset must be 0x228");
  SCFA_LAYOUT_ASSERT(
    offsetof(CArmyImpl, UnitCategorySets) == 0x258,
    "CArmyImpl::UnitCategorySets offset must be 0x258"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CArmyImpl, UnitCategoryBaseIndex) == 0x268,
    "CArmyImpl::UnitCategoryBaseIndex offset must be 0x268"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CArmyImpl, UnitCategoryMaxIndex) == 0x26C,
    "CArmyImpl::UnitCategoryMaxIndex offset must be 0x26C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CArmyImpl, IgnoreUnitCapFlag) == 0x274,
    "CArmyImpl::IgnoreUnitCapFlag offset must be 0x274"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CArmyImpl) == 0x288, "CArmyImpl size must be 0x288");

  /**
   * Allocates one scenario army object and forwards the typed launch, Lua army
   * setup, and scenario option payloads into the full CArmyImpl constructor.
   */
  [[nodiscard]] CArmyImpl* AllocateScenarioArmy(
    Sim* sim,
    std::int32_t armyIndex,
    const ArmyLaunchInfo& launchInfo,
    const LuaPlus::LuaObject& armySetup,
    const LuaPlus::LuaObject& scenarioInfoOptions,
    bool isFocusArmy
  );

} // namespace moho
