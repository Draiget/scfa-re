// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "lua/LuaRuntimeTypes.h"

class TStringTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the TString runtime type descriptor and preregisters it with
   * reflection registry using `typeid(TString)`.
   */
  TStringTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(TStringTypeInfo) == sizeof(gpg::RType), "TStringTypeInfo size must match gpg::RType");

class TableTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the table runtime type descriptor and preregisters it with
   * reflection registry using `typeid(Table)`.
   */
  TableTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(TableTypeInfo) == sizeof(gpg::RType), "TableTypeInfo size must match gpg::RType");

class LClosureTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the closure runtime type descriptor and preregisters it with
   * reflection registry using `typeid(LClosure)`.
   */
  LClosureTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(LClosureTypeInfo) == sizeof(gpg::RType), "LClosureTypeInfo size must match gpg::RType");

class UpValTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the upvalue runtime type descriptor and preregisters it with
   * reflection registry using `typeid(UpVal)`.
   */
  UpValTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(UpValTypeInfo) == sizeof(gpg::RType), "UpValTypeInfo size must match gpg::RType");

class ProtoTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the proto runtime type descriptor and preregisters it with
   * reflection registry using `typeid(Proto)`.
   */
  ProtoTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(ProtoTypeInfo) == sizeof(gpg::RType), "ProtoTypeInfo size must match gpg::RType");

class lua_StateTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the C lua_State runtime type descriptor and preregisters it with
   * reflection registry using `typeid(lua_State)`.
   */
  lua_StateTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(lua_StateTypeInfo) == sizeof(gpg::RType), "lua_StateTypeInfo size must match gpg::RType");

class UdataTypeInfo : public gpg::RType
{
public:
  /**
   * Constructs the Udata runtime type descriptor and preregisters it with
   * reflection registry using `typeid(Udata)`.
   */
  UdataTypeInfo();

  [[nodiscard]] const char* GetName() const override;

  void Init() override;
};
static_assert(sizeof(UdataTypeInfo) == sizeof(gpg::RType), "UdataTypeInfo size must match gpg::RType");

/**
 * Constructs the process-lifetime `TStringTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_TStringTypeInfoStartup();

/**
 * Constructs the process-lifetime `TableTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_TableTypeInfoStartup();

/**
 * Constructs the process-lifetime `LClosureTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_LClosureTypeInfoStartup();

/**
 * Constructs the process-lifetime `UpValTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_UpValTypeInfoStartup();

/**
 * Constructs the process-lifetime `ProtoTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_ProtoTypeInfoStartup();

/**
 * Constructs the process-lifetime `lua_StateTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_lua_StateTypeInfoStartup();

/**
 * Constructs the process-lifetime `UdataTypeInfo` singleton so its
 * constructor can pre-register its typeid, then arms teardown.
 */
void register_UdataTypeInfoStartup();
