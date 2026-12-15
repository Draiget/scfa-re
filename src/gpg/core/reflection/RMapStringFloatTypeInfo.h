// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Map.h"

namespace gpg
{
  /**
   * Reflection descriptor for `std::map<std::string,float>`.
   *
   * `objectPtr` in `SerLoad`/`SerSave`/`GetLexical` below is reinterpreted as
   * `fa::map<fa::string, float>*` -- the project's MSVC8-ABI-exact
   * `std::map` reimplementation, not the modern toolchain's real `std::map`
   * (whose layout differs under iterator-debug-enabled Debug builds and
   * would misinterpret this field's actual 12-byte `{proxy,_Myhead,
   * _Mysize}` bytes). Every field this descriptor is reached for (currently
   * only `Unit::ArmorMultipliers`, `moho/unit/core/Unit.h`) is declared as
   * `fa::map<fa::string, float>` for exactly this reason. The
   * `typeid(std::map<std::string, float>)` used for RTTI
   * registration/lookup (`register_MapStringFloat_Type_00` below) is a
   * separate, purely compile-time type tag -- it is never used to interpret
   * `objectPtr`'s bytes, so it does not need to (and does not) match the
   * real storage type.
   */
  class RMapStringFloatTypeInfo final : public gpg::RType
  {
  public:
    ~RMapStringFloatTypeInfo() override = default;

    /**
     * Builds/caches the lexical map type label from runtime key/value RTTI
     * names and returns `"map<key,value>"`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Formats inherited lexical text and appends current map element count.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    /**
     * Clears destination map storage, then reads `count` key/value pairs and
     * inserts them into `std::map<std::string,float>`.
     */
    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Writes map size and serializes each key/value pair in map-order.
     */
    static void SerSave(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Initializes reflected size/version metadata and binds map serializer
     * callbacks.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RMapStringFloatTypeInfo) == 0x64, "RMapStringFloatTypeInfo size must be 0x64");

  /**
   * Constructs/preregisters RTTI for `std::map<std::string,float>`.
   */
  [[nodiscard]] gpg::RType* register_MapStringFloat_Type_00();

  /**
   * Registers `std::map<std::string,float>` RTTI.
   */
  void register_MapStringFloat_Type();
} // namespace gpg
