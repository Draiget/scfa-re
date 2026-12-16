// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include <memory>
#include "Broadcaster.h"
#include "scfa/core/containers/FastVector.h"
#include "legacy/containers/Vector.h"
#include "lua/LuaObject.h"
#include "moho/ai/CAiTarget.h"
#include "moho/command/CmdDefs.h"
#include "moho/command/SSTICommandConstantData.h"
#include "moho/command/SSTICommandVariableData.h"
#include "moho/misc/WeakPtr.h"
#include "moho/script/CScriptObject.h"
#include "moho/entity/Entity.h"

namespace scfa
{
  class ReadArchive;
  class SerConstructResult;
  class RRef;
  class RType;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Entity;
  class Unit;
  class CCommandDB;
  class CAiFormationInstance;
  class Sim;
  struct SOCellPos;
  struct SSTICommandIssueData;
  struct SSyncData;

  class CUnitCommand : public CScriptObject, public Broadcaster<ECommandEvent>, public InstanceCounter<CUnitCommand>
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitCommand
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;
    static scfa::RType* sPointerType;
    [[nodiscard]] static scfa::RType* StaticGetClass();
    [[nodiscard]] static scfa::RType* GetPointerType();

    /**
     * Returns the cached reflection descriptor for `CUnitCommand`, resolved
     * via RTTI on first use.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Runs `DestroyInternal()` teardown; the compiler-generated scalar deleting
     * destructor conditionally frees storage afterward.
     */
    ~CUnitCommand() override;

    /**
     * Initializes one command from issue payload lanes, updates sim command
     * digest/counter state, and links coordinating-order relationships.
     */
    CUnitCommand(Sim* sim, const SSTICommandIssueData& issueData);

    /**
     * Initializes one command from issue payload lanes while forcing the
     * resolved command id used by digest/map insertion paths.
     */
    CUnitCommand(Sim* sim, const SSTICommandIssueData& issueData, CmdId resolvedCommandId);

    /**
     * Returns a by-value snapshot of this command's coordinating-order weak links.
     */
    [[nodiscard]] fa::vector<WeakPtr<CUnitCommand>> GetCoordinatingOrdersSnapshot() const;

    /**
     * Allocates one `CUnitCommand`, default-constructs it, and returns it as an
     * unowned construct result.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads the serialized command payload lanes into this command instance.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version);

    /**
     * Saves the serialized command payload lanes from this command instance.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version);

    /**
     * Adds `unit` into the command's unit-set and inserts this command weak-ref
     * into `queue` at `index` (negative index means append-relative insertion).
     */
    void AddUnit(Unit* unit, fa::vector<WeakPtr<CUnitCommand>>& queue, int index);

    /**
     * Adds one live unit into this command's unit-set and formation lanes
     * without touching external command-queue links.
     */
    void AddUnit(Unit* unit);

    /**
     * Removes `unit` from the command's unit-set and erases this command
     * from the provided command queue.
     */
    void RemoveUnit(Unit* unit, fa::vector<WeakPtr<CUnitCommand>>& queue);

    /**
     * Removes `unit` from the command's unit-set without touching queue links.
     */
    void RemoveUnit(Unit* unit);

    /**
     * Removes `unit` from the active formation lane and releases the formation
     * instance when that lane becomes empty.
     */
    static void FormRemoveUnit(Unit* unit, CUnitCommand* command);

    /**
     * Keeps formation membership in sync for multi-unit commands and creates a
     * new formation instance when the command first needs one.
     */
    static void Move(Unit* unit, CUnitCommand* command);

    /**
     * Returns the active formation instance when `unit` already belongs to the
     * command's formation lane.
     */
    [[nodiscard]] static CAiFormationInstance* InFormation(Unit* unit, CUnitCommand* command);

    /**
     * Resolves the cell position used by formation and non-formation move
     * dispatch paths.
     */
    [[nodiscard]] static SOCellPos* GetPosition(CUnitCommand* command, Unit* unit, SOCellPos* dest);

    /**
     * Returns the command target's focus entity when the weak target link is
     * valid.
     */
    [[nodiscard]] static Entity* GetFocus(CUnitCommand* command);

    /**
     * Returns the focused target unit when the command target resolves to a
     * live unit entity.
     */
    [[nodiscard]] static Unit* GetTarget(CUnitCommand* command);

    /**
     * Returns true when this command has at least one coordinating-order link.
     */
    [[nodiscard]] bool IsCoordinating() const;

    /**
     * Returns true when this command is done and all coordinating-order peers
     * that still resolve are done as well.
     */
    [[nodiscard]] bool IsDone() const;

    /**
     * @param amount
     */
    void IncreaseCount(int amount);

    /**
     * @param amount
     */
    void DecreaseCount(int amount);

    void SetTarget(const CAiTarget& target);

    /**
     * When both commands have the same type, appends a weak pointer to this command to `other`'s coordinating orders.
     */
    void CoordinateWith(CUnitCommand* other);

    /**
     * Spawns this command's ferry beacon: builds a complete, unlinked unit of `blueprint` at `(x, y, z)` with identity
     * orientation, stores it in the command's beacon weak lane, and returns it back out of that lane.
     */
    [[nodiscard]] static Unit* CreateFerryBeacon(
      const RUnitBlueprint* blueprint,
      CUnitCommand& command,
      CArmyImpl* army,
      float x,
      float y,
      float z
    );

    /**
     * Resolves the ferry beacon this command spawned, or null once the
     * beacon has gone away.
     */
    [[nodiscard]] Unit* GetFerryBeacon() const;

  private:
    /**
     * Default-initializes one command instance for serializer construction flow.
     */
    CUnitCommand();

    friend class CCommandDB;

    /**
     * Internal teardown, run from the real destructor.
     */
    void DestroyInternal();

    /**
     * Rebuilds cached unit/event payload state when pending updates exist.
     */
    void RefreshPublishedCommandEvent(bool forceRefresh, SSyncData* syncData);

  public:
    // +0x3C..+0x3F is the compiler's: `InstanceCounter<CUnitCommand>` sits at
    // +0x3D (RTTI), padded away from the `Broadcaster` ring that ends with an
    // empty `boost::noncopyable`, so the first member lands at +0x40.
    SCFA_PACKED_PLACE(SSTICommandVariableData mVarDat); // +0x80 (+0xEC is its tail padding)
    SCFA_PACKED_PLACE(CAiFormationInstance* mFormationInstance);
    SCFA_PACKED_PLACE(CmdId mInstanceSerial);
    SCFA_PACKED_PLACE(bool mHasPublishedCommandEvent);
    SCFA_PACKED_PLACE(bool mNeedsUpdate);
    SCFA_PACKED_PLACE(bool mUnknownFlag142);
    SCFA_PACKED_PLACE(bool mUnknownFlag143);
    Sim* mSim;
    SSTICommandConstantData mConstDat;
    SCFA_RETAIL_PLACE(SSTICommandVariableData mVarDat); // +0x80 (+0xEC is its tail padding)
    /// The units the command applies to: an `EntitySetTemplate<Unit>` (entries are each unit's
    /// `Entity`), kept in entity-id order by the set's `Add` / `Remove`.
    EntitySetTemplate<Unit> mUnitSet;
    SCFA_RETAIL_PLACE(CAiFormationInstance* mFormationInstance);
    CAiTarget mTarget;
    // Monotonic per-command serial assigned from Sim counter (not mConstDat.cmd).
    SCFA_RETAIL_PLACE(CmdId mInstanceSerial);
    SCFA_RETAIL_PLACE(bool mHasPublishedCommandEvent);
    SCFA_RETAIL_PLACE(bool mNeedsUpdate);
    SCFA_RETAIL_PLACE(bool mUnknownFlag142);
    SCFA_RETAIL_PLACE(bool mUnknownFlag143);
    fa::vector<WeakPtr<CUnitCommand>> mCoordinatingOrders;
    bool mUnknownFlag154;
    /**
     * The ferry beacon this command spawned, held by the engine's intrusive
     * weak pointer - not `boost::weak_ptr`. Two independent readings agree:
     * `CreateFerryBeaconUnit` calls `WeakPtr<Unit>::Set` on `this + 0x158` and
     * then decodes the object back out with the `-4` owner-slot adjustment, and
     * `MemberSerialize`/`MemberDeserialize` already reflect the field through
     * `WeakPtr<Unit>::sType`.
     */
    WeakPtr<Unit> mUnit;
    LuaPlus::LuaObject mArgs;
    int32_t mUnknownTailInt;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitCommand) == 0x178, "CUnitCommand size must be 0x178");
  // mUnit is the ferry-beacon weak lane read by Unit::GetTransportFerryBeacon (+0x158).
  SCFA_LAYOUT_ASSERT(offsetof(CUnitCommand, mUnit) == 0x158, "CUnitCommand::mUnit offset must be 0x158");
  // DestroyInternal releases [+0x118] and unlinks the weak node at [+0x120],
  // which is mTarget's targetEntity (CAiTarget +0x04).
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCommand, mFormationInstance) == 0x118,
    "CUnitCommand::mFormationInstance offset must be 0x118"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitCommand, mTarget) == 0x11C, "CUnitCommand::mTarget offset must be 0x11C");

  /**
   * Writes the command's queue fields into its own script object and appends
   * that object to the destination command-queue Lua array.
   */
  void SimGetCommandQueueInsert(LuaPlus::LuaObject& queueArray, CUnitCommand& command);
} // namespace moho
