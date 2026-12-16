// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

#include "moho/math/Quaternion.h"
#include "moho/math/Vector3.h"

#include "moho/misc/CountedObject.h"
#include "moho/unit/Broadcaster.h"

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  enum class EUnitCommandType : std::int32_t;
  struct SCoordsVec2;
  struct SOCellPos;
  struct SOffsetInfo;
  class IUnit;
  class Unit;

  /**
   * The interface every formation object is reached through.
   *
   * base: moho::CountedObject                                   mdisp=0 base: moho::Broadcaster<EFormationdStatus>
   * mdisp=8
   *
   * The constructor is the whole proof in six instructions:
   *
   * lea ecx, [eax + 8]          ; &(the broadcaster base) mov dword [eax + 4], 0      ; CountedObject::mRefCount mov
   * dword [ecx + 4], ecx    ; the node self-links -- TDatListItem() mov dword [ecx], ecx mov dword [eax], 0xE18D74 ,
   * published last
   *
   * The destructor runs the same layout backwards: vptr, the node's unlink at +0x08, which is `~CountedObject` inlined.
   * `~CFormationInstance` ends with that identical eight-instruction tail, which is what pins the unlink to this class
   * rather than to its owner.
   *
   * Both of those lanes used to be reached through a two-field a deleted overlay laid over the object with a stand-in
   * vtable word, because this class was modelled as a bare 4-byte vtable carrier that declared the reference count as
   * its own `mSharedCount` member and left the broadcaster on `CFormationInstance` as `mStatusListeners`.
   */
  class IFormationInstance : public CountedObject, public Broadcaster<EFormationdStatus>
  {
  public:
    inline static scfa::RType* sType = nullptr;
    inline static scfa::RType* sPointerType = nullptr;

    /**
     * Nothing of its own -- the cleared reference count and the self-linked
     * listener ring are the two base constructors.
     */
    IFormationInstance();

    /**
     * Unlinks the broadcaster base from whatever listener ring it is in.
     */
    ~IFormationInstance() override;

    /**
     * Lazily resolves and caches the reflection descriptor for
     * `IFormationInstance*`.
     */
    [[nodiscard]] static scfa::RType* GetPointerType();

    /**
     * Loads reflected formation-status broadcaster payload for this instance.
     */
    static void MemberDeserialize(IFormationInstance* object, scfa::ReadArchive* archive);

    /**
     * Saves reflected formation-status broadcaster payload for this instance.
     */
    static void MemberSerialize(const IFormationInstance* object, scfa::WriteArchive* archive);

    /**
     * `CFormationInstance` fills every one of them and adds slot 25 (`FindSlotFor`); `CAiFormationInstance` overrides
     * six and adds slot 26 (`PosIsFree`).
     */
    virtual SCoordsVec2* GetCoords(SCoordsVec2* outCoords) const = 0;                                    // slot 1
    virtual void SetCoords(const SCoordsVec2& coords) = 0;                                               // slot 2
    virtual int UnitCount() const = 0;                                                                   // slot 3
    virtual std::int32_t GetLayer(IUnit* unit) const = 0;                                                // slot 4
    virtual SOffsetInfo* GetOffsetInfo(IUnit* unit) = 0;                                                 // slot 5
    virtual SCoordsVec2* GetFormationPosition(SCoordsVec2* dest, IUnit* unit, SOffsetInfo* info) = 0;    // slot 6
    virtual SOCellPos* GetAdjustedFormationPosition(SOCellPos* dest, IUnit* unit, SOffsetInfo* info) = 0; // slot 7
    virtual SCoordsVec2* GetOffsetPosition(SCoordsVec2* dest, IUnit* unit, SOffsetInfo* info) = 0;        // slot 8
    virtual moho::math::Vector3f*
    GetTargetPosition(moho::math::Vector3f* out, IUnit* unit, SOffsetInfo* info) = 0;                     // slot 9
    virtual float GetDistFromLeader(IUnit* unit, SOffsetInfo* info) = 0;                                  // slot 10
    virtual std::int32_t GetPriority(IUnit* unit, SOffsetInfo* info) = 0;                                 // slot 11
    virtual float CalcFormationSpeed(IUnit* unit, float* speedScaleOut, SOffsetInfo* info) = 0;           // slot 12
    virtual Unit* GetLeader(IUnit* unit, SOffsetInfo* info) = 0;                                          // slot 13
    virtual void AddUnit(IUnit* unit) = 0;                                                                // slot 14
    virtual void RemoveUnit(IUnit* unit) = 0;                                                             // slot 15
    virtual bool Contains(IUnit* unit, bool checkAll) const = 0;                                          // slot 16
    virtual void Update() = 0;                                                                           // slot 17
    virtual moho::math::Vector3f* GetForwardVector(moho::math::Vector3f* out, IUnit* unit) const = 0;    // slot 18
    virtual bool CommandIsForm() const = 0;                                                              // slot 19
    virtual bool IsInFormation(IUnit* unit) const = 0;                                                   // slot 20
    virtual void SetScale(float scale) = 0;                                                              // slot 21
    virtual void SetOrientation(const moho::math::Quaternionf& orientation) = 0;                         // slot 22
    virtual moho::math::Quaternionf* GetOrientation(moho::math::Quaternionf* outOrientation) const = 0;  // slot 23
    virtual EUnitCommandType GetCommandType() const = 0;                                                 // slot 24
  };

  /**
   * `CountedObject` (0x08, its own size assert) then the broadcaster node
   * (0x08, likewise) -- which is the mdisp 0 / mdisp 8 pair the RTTI names,
   * and also what `CAiFormationInstance`'s `offsetof(.., mState) == 0x10`
   * pins from the far side. `offsetof` cannot name either base subobject, so
   * the three size asserts together are the layout guard.
   */
  SCFA_LAYOUT_ASSERT(sizeof(IFormationInstance) == 0x10, "IFormationInstance size must be 0x10");
} // namespace moho
