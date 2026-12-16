// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
} // namespace scfa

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
  /**
   * Resolvable sound variable descriptor.
   *
   * - +0x00: resolved runtime variable id (0xFFFF = unresolved/invalid)
   * - +0x02: resolve-attempt flag (set by DoResolve)
   * - +0x04: variable name (MSVC8 string)
   */
  class CSndVar
  {
  public:
    /**
     * Reads the variable name and hands back the shared variable of that name, owned
     * by the sound system. Inlined into `SerConstructHelper<CSndVar>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the variable's name. Inlined into
     * `SerSaveConstructHelper<CSndVar>::SaveConstructArgs`.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    inline static scfa::RType* sType = nullptr;

    /**
     * Initializes variable id/flags and stores the variable name token.
     */
    explicit CSndVar(const char* name);

    /**
     * Releases name storage and resets the instance to unresolved state.
     */
    ~CSndVar();

    /**
     * Lazily resolves the named global sound variable id and caches the result.
     */
    bool DoResolve() const;

  public:
    mutable std::uint16_t mState;   // +0x00
    mutable std::uint8_t mResolved; // +0x02
    std::uint8_t mReserved03;       // +0x03
    fa::string mName;               // +0x04
  };

  /**
   * Returns one interned `CSndVar` for the supplied variable name, creating a
   * new descriptor on first use.
   */
  CSndVar* SND_FindOrCreateVariable(const fa::string& variableName);

  SCFA_LAYOUT_ASSERT(offsetof(CSndVar, mState) == 0x00, "CSndVar::mState offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CSndVar, mResolved) == 0x02, "CSndVar::mResolved offset must be 0x02");
  SCFA_LAYOUT_ASSERT(offsetof(CSndVar, mName) == 0x04, "CSndVar::mName offset must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(CSndVar) == 0x20, "CSndVar size must be 0x20");

} // namespace moho
