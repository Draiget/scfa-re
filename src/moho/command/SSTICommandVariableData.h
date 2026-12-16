// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/command/SSTITarget.h"
#include "moho/sim/SOCellPos.h"

#ifndef SCFA_ENFORCE_STRICT_LAYOUT_ASSERTS
#define SCFA_ENFORCE_STRICT_LAYOUT_ASSERTS 0
#endif

#ifndef SCFA_RUNTIME_LAYOUT_ASSERT
#if SCFA_ENFORCE_STRICT_LAYOUT_ASSERTS
#define SCFA_RUNTIME_LAYOUT_ASSERT(...) static_assert(__VA_ARGS__)
#else
#define SCFA_RUNTIME_LAYOUT_ASSERT(...)
#endif
#endif
namespace moho
{
  enum class EUnitCommandType : std::int32_t;
  struct SSTICommandIssueData;
  using EntId = std::int32_t;

  /**
   * Both element lists are `scfa::fastvector_n`, not `fa::vector`. The
   * constructor binds four pointer lanes per list to an inline window that sits
   * inside the payload:
   *
   *   lea ecx,[eax+10h]  mov [eax],ecx  mov [eax+4],ecx  mov [eax+0Ch],ecx
   *   lea edx,[ecx+8]    mov [eax+8],edx
   *
   * i.e. `start_ +0x00`, `end_ +0x04`, `capacity_ +0x08`, `originalVec_ +0x0C`
   * and two inline elements at +0x10, with the same shape repeated at +0x48 for
   * the cell list (inline window at +0x58). `MemberDeserialize` confirms the
   * element type from the other side: it looks up
   * `scfa::fastvector<moho::EntId>` and `scfa::fastvector<moho::SOCellPos>`.
   *
   * Modelling these as `fa::vector` kept the struct the right SIZE while
   * shifting every lane one word: the debug-proxy word landed on `start_` --
   * e.g. `func_GetEntitiesUnderCursor`, which iterates
   * `[helper+0x40, helper+0x44)` -- read a null begin against a live end and
   * walked from address zero.
   */
  struct SSTICommandVariableData
  {
    static scfa::RType* sType;

    SCFA_PACKED_PLACE(EUnitCommandType mCmdType); // +0x18
    SCFA_PACKED_PLACE(SSTITarget mTarget1);       // +0x1C
    scfa::fastvector_n<EntId, 2> mEntIds;         // +0x00
    SCFA_RETAIL_PLACE(EUnitCommandType mCmdType); // +0x18
    SCFA_RETAIL_PLACE(SSTITarget mTarget1);       // +0x1C
    SSTITarget mTarget2;                    // +0x30
    std::int32_t v14;                       // +0x44 (ctor leaves this lane unwritten)
    scfa::fastvector_n<SOCellPos, 2> mCells; // +0x48
    std::int32_t mMaxCount;                 // +0x60
    std::int32_t mCount;                    // +0x64
    std::uint32_t v23;                      // +0x68

    /**
     * Initializes command-variable payload lanes to default/empty command state
     * (`None` targets, empty vectors, and unset count limits).
     */
    SSTICommandVariableData();

    /**
     * Copy-constructs the full command-variable payload including target lanes
     * and variable cell vector storage.
     */
    SSTICommandVariableData(const SSTICommandVariableData& other);

    /**
     * Initializes variable-payload lanes from one command-issue payload
     * (`mCmdType`, both targets, cell list, and count limits).
     */
    explicit SSTICommandVariableData(const SSTICommandIssueData& issueData);

    /**
     * Releases command payload vectors (`mCells`, `mEntIds`) and restores their
     * inline-storage lanes.
     */
    ~SSTICommandVariableData();

    /**
     * Loads one command-variable payload lane from archive storage.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Stores one command-variable payload lane to archive storage.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  /**
   * True for the movement/engagement command families -- `Move`, `Attack`, `Patrol`, their `Form*` variants and `Guard`
   * -- the commands that keep a unit's navigation busy.
   */
  [[nodiscard]] bool IsSpeedThroughBusyCommandType(EUnitCommandType commandType) noexcept;

  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mEntIds) == 0x00,
    "SSTICommandVariableData::mEntIds offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(scfa::fastvector_n<EntId, 2>) == 0x18,
    "SSTICommandVariableData::mEntIds size must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mCmdType) == 0x18,
    "SSTICommandVariableData::mCmdType offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mTarget1) == 0x1C,
    "SSTICommandVariableData::mTarget1 offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mTarget2) == 0x30,
    "SSTICommandVariableData::mTarget2 offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, v14) == 0x44,
    "SSTICommandVariableData::v14 offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mCells) == 0x48,
    "SSTICommandVariableData::mCells offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(scfa::fastvector_n<SOCellPos, 2>) == 0x18,
    "SSTICommandVariableData::mCells size must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mMaxCount) == 0x60,
    "SSTICommandVariableData::mMaxCount offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, mCount) == 0x64,
    "SSTICommandVariableData::mCount offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableData, v23) == 0x68,
    "SSTICommandVariableData::v23 offset must be 0x68"
  );
  // 8-aligned through its two `fastvector_n`s.
  SCFA_LAYOUT_ASSERT(sizeof(SSTICommandVariableData) == 0x70, "SSTICommandVariableData size must be 0x70");
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableDataSerializer, mSerLoadFunc) == 0x0C,
    "SSTICommandVariableDataSerializer::mSerLoadFunc offset must be 0x0C"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    offsetof(SSTICommandVariableDataSerializer, mSerSaveFunc) == 0x10,
    "SSTICommandVariableDataSerializer::mSerSaveFunc offset must be 0x10"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(
    sizeof(SSTICommandVariableDataSerializer) == 0x14,
    "SSTICommandVariableDataSerializer size must be 0x14"
  );
  SCFA_RUNTIME_LAYOUT_ASSERT(sizeof(SSTICommandVariableData) == 0x70, "SSTICommandVariableData size must be 0x70");

  /**
   * Constructs/preregisters RTTI metadata for `SSTICommandVariableData`.
   */
  [[nodiscard]] scfa::RType* preregister_SSTICommandVariableDataTypeInfo();
} // namespace moho
