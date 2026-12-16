// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/utils/SharedPtrUtils.h"
#include "../../legacy/containers/String.h"
#include "../../legacy/containers/Vector.h"
#include "ESquadClass.h"
#include "SSTIArmyConstantData.h"
#include "SSTIArmyVariableData.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class RType;
}

namespace moho
{
  class Sim;
  class CInfluenceMap;
  class CAiBrain;
  class CAiReconDBImpl;
  class CEconomy;
  class CArmyStats;
  class CPlatoon;
  class CArmyImpl;
  class UserArmy;
  class Unit;
  enum EAlliance : std::int32_t;
  struct ArmyPool;

  /**
   * The army's replicated state: one `SSTIArmyConstantData` and one
   * `SSTIArmyVariableData`, and nothing else.
   *
   * This class is NOT polymorphic. Three independent pieces of binary evidence
   * say so, and the tree had it wrong until 2026-09-17:
   *
   * - Its typeinfo size is 0x1E0, which is exactly 0x80 + 0x160 -- there is
   *   no room for a vfptr.
   * - Every accessor reads its payload at `this + 0`.
   * - `CArmyImpl`'s RTTI base-class array places it at mdisp=8.
   *
   * `SimArmy` introduces the vtable. Because `SEconTotals` holds two u64
   * storage lanes this class is 8-byte aligned, so MSVC puts the base after
   * `SimArmy`'s vfptr and four bytes of padding -- at +0x08, matching the BCA.
   *
   * Declaring the army interface's pure virtuals here instead made this class
   * polymorphic, put it at +0x00, and moved every accessor's `this` eight bytes
   * short of the payload. `IsEnemy` then read the tail of `mAllies`, returned
   * false for every real enemy, and `FindBestEnemy` discarded every target --
   * no unit ever auto-acquired, explicit attack orders were dropped on arrival,
   * and structures were never targeted.
   */
  class IArmy
  {
  public:
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Constructs the two replicated payload members in declaration order:
     * `SSTIArmyConstantData` then `SSTIArmyVariableData`.
     */
    IArmy();

    /**
     * Destroys `mVarDat` then `mConstDat`. Non-virtual: reached only through
     * `SimArmy`'s destructor.
     */
    ~IArmy();

    /**
     * Deserializes the fixed `SSTIArmyConstantData` (+0x00) and
     * `SSTIArmyVariableData` (+0x80) lanes of the IArmy payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes the fixed `SSTIArmyConstantData` (+0x00) and
     * `SSTIArmyVariableData` (+0x80) lanes of the IArmy payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Resolves alliance relation against `other` using the neutral/ally/enemy
     * relation bitsets, defaulting to neutral.
     */
    [[nodiscard]] EAlliance GetAllianceWith(const IArmy* other) const;

    /**
     * Returns whether `armyIndex` is present in the enemy relation bitset.
     */
    [[nodiscard]] bool IsEnemy(std::uint32_t armyIndex) const;

    /**
     * Returns the constant-data civilian flag.
     */
    [[nodiscard]] bool IsCivilian() const;

  public:
    SSTIArmyConstantData mConstDat; // +0x000
    SSTIArmyVariableData mVarDat;   // +0x080
  };

  SCFA_LAYOUT_ASSERT(offsetof(IArmy, mConstDat) == 0x000, "IArmy::mConstDat offset must be 0x000");
  SCFA_LAYOUT_ASSERT(offsetof(IArmy, mVarDat) == 0x080, "IArmy::mVarDat offset must be 0x080");
  SCFA_LAYOUT_ASSERT(sizeof(IArmy) == 0x1E0, "IArmy size must be 0x1E0");
  static_assert(alignof(IArmy) == 8, "IArmy must be 8-byte aligned so SimArmy places it at +0x08");

} // namespace moho
