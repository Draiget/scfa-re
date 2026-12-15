// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "lua/LuaRuntimeTypeInfo.h"

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "legacy/containers/String.h"
#include "lua/LuaObject.h"

/**
 * Constructs the table runtime type descriptor and preregisters it with
 * reflection registry using `typeid(Table)`.
 */
TableTypeInfo::TableTypeInfo()
{
  gpg::PreRegisterRType(typeid(Table), this);
}

/**
 * Constructs the TString runtime type descriptor and preregisters it with
 * reflection registry using `typeid(TString)`.
 */
TStringTypeInfo::TStringTypeInfo()
{
  gpg::PreRegisterRType(typeid(TString), this);
}

const char* TStringTypeInfo::GetName() const
{
  return "TString";
}

/**
 * Sets reflected runtime size for `TString`, initializes base RType state,
 * and finalizes field/base descriptors.
 */
void TStringTypeInfo::Init()
{
  // The registered size is the string header -- the character payload `str`
  // begins at +0x14 (see LuaRuntimeTypes.h), not at sizeof(TString).
  SCFA_LAYOUT_ASSERT(offsetof(TString, str) == 0x14, "TString header is 0x14 bytes on x86");
  size_ = offsetof(TString, str);
  gpg::RType::Init();
  Finish();
}

const char* TableTypeInfo::GetName() const
{
  return "Table";
}

/**
 * Sets reflected runtime size for `Table`, initializes base RType state,
 * and finalizes field/base descriptors.
 */
void TableTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(Table) == 0x24, "Table is 0x24 bytes on x86");
  size_ = sizeof(Table);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the closure runtime type descriptor and preregisters it with
 * reflection registry using `typeid(LClosure)`.
 */
LClosureTypeInfo::LClosureTypeInfo()
{
  gpg::PreRegisterRType(typeid(LClosure), this);
}

const char* LClosureTypeInfo::GetName() const
{
  return "LClosure";
}

/**
 * Sets reflected runtime size for `LClosure`, initializes base RType state,
 * and finalizes field/base descriptors.
 */
void LClosureTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(LClosure) == 0x20, "LClosure is 0x20 bytes on x86");
  size_ = sizeof(LClosure);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the upvalue runtime type descriptor and preregisters it with
 * reflection registry using `typeid(UpVal)`.
 */
UpValTypeInfo::UpValTypeInfo()
{
  gpg::PreRegisterRType(typeid(UpVal), this);
}

const char* UpValTypeInfo::GetName() const
{
  return "UpVal";
}

/**
 * Sets reflected runtime size for `UpVal`, initializes base RType state,
 * and finalizes field/base descriptors.
 */
void UpValTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(UpVal) == 0x14, "UpVal is 0x14 bytes on x86");
  size_ = sizeof(UpVal);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the proto runtime type descriptor and preregisters it with
 * reflection registry using `typeid(Proto)`.
 */
ProtoTypeInfo::ProtoTypeInfo()
{
  gpg::PreRegisterRType(typeid(Proto), this);
}

const char* ProtoTypeInfo::GetName() const
{
  return "Proto";
}

/**
 * Sets reflected runtime size for `Proto`, initializes base RType state,
 * and finalizes field/base descriptors.
 */
void ProtoTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(Proto) == 0x70, "Proto is 0x70 bytes on x86");
  size_ = sizeof(Proto);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the C lua_State runtime type descriptor and preregisters it with
 * reflection registry using `typeid(lua_State)`.
 */
lua_StateTypeInfo::lua_StateTypeInfo()
{
  gpg::PreRegisterRType(typeid(lua_State), this);
}

const char* lua_StateTypeInfo::GetName() const
{
  return "lua_State";
}

/**
 * Sets reflected runtime size for C `lua_State`, initializes base RType
 * state, and finalizes field/base descriptors.
 */
void lua_StateTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(lua_State) == 0x48, "lua_State is 0x48 bytes on x86");
  size_ = sizeof(lua_State);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the Udata runtime type descriptor and preregisters it with
 * reflection registry using `typeid(Udata)`.
 */
UdataTypeInfo::UdataTypeInfo()
{
  gpg::PreRegisterRType(typeid(Udata), this);
}

const char* UdataTypeInfo::GetName() const
{
  return "Udata";
}

/**
 * Sets reflected runtime size for `Udata`, initializes base RType state,
 * and finalizes field/base descriptors.
 */
void UdataTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(Udata) == 0x10, "Udata is 0x10 bytes on x86");
  size_ = sizeof(Udata);
  gpg::RType::Init();
  Finish();
}

// ---------------------------------------------------------------------------
// Startup registration
//
// Each descriptor registers its typeid from its constructor, so the descriptor
// only enters the reflection map if something constructs it.

namespace
{
  struct LuaTypeInfoBootstrap
  {
    LuaTypeInfoBootstrap()
    {
      register_TStringTypeInfoStartup();
      register_TableTypeInfoStartup();
      register_LClosureTypeInfoStartup();
      register_UpValTypeInfoStartup();
      register_ProtoTypeInfoStartup();
      register_lua_StateTypeInfoStartup();
      register_UdataTypeInfoStartup();
    }
  };

  LuaTypeInfoBootstrap gLuaRuntimeTypeInfoBootstrap;
} // namespace

void register_TStringTypeInfoStartup()
{
  static TStringTypeInfo sInstance;
}

void register_TableTypeInfoStartup()
{
  static TableTypeInfo sInstance;
}

void register_LClosureTypeInfoStartup()
{
  static LClosureTypeInfo sInstance;
}

void register_UpValTypeInfoStartup()
{
  static UpValTypeInfo sInstance;
}

void register_ProtoTypeInfoStartup()
{
  static ProtoTypeInfo sInstance;
}

void register_lua_StateTypeInfoStartup()
{
  static lua_StateTypeInfo sInstance;
}

void register_UdataTypeInfoStartup()
{
  static UdataTypeInfo sInstance;
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_TStringTypeInfoStartup_8f60e9,
  register_TStringTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_TableTypeInfoStartup_8f60e9,
  register_TableTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_LClosureTypeInfoStartup_8f60e9,
  register_LClosureTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_UpValTypeInfoStartup_8f60e9,
  register_UpValTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_ProtoTypeInfoStartup_8f60e9,
  register_ProtoTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_lua_StateTypeInfoStartup_8f60e9,
  register_lua_StateTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_UdataTypeInfoStartup_8f60e9,
  register_UdataTypeInfoStartup
)

extern "C" {
TString* luaS_newlstr(lua_State* L, const char* str, std::size_t len);
Udata* luaS_newudata(lua_State* L, gpg::RType* type);
Table* luaH_new(lua_State* L, int narray, int lnhash);
const LuaPlus::TObject* luaH_getstr(Table* t, TString* key);
Closure* luaF_newLclosure(lua_State* L, int nelems, const LuaPlus::TObject* environment);
UpVal* luaF_newupval(lua_State* L);
Proto* luaF_newproto(lua_State* L);
lua_State* luaE_newthread(lua_State* L);
extern const LuaPlus::TObject luaO_nilobject;
}

TString* ResolveSerializedNameForLuaObject(lua_State* const state, LuaPlus::Value value);

void TString::MemberConstruct(
  gpg::ReadArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();
  fa::string characters;
  archive.ReadString(&characters);
  result.SetOwned(gpg::MakeRRef(luaS_newlstr(state, characters.c_str(), characters.size())), 0u);
}

void TString::MemberSaveConstructArgs(
  gpg::WriteArchive& archive,
  const int,
  const gpg::RRef&,
  gpg::SerSaveConstructArgsResult& result
)
{
  fa::string characters(str, len);
  archive.WriteString(&characters);
  result.SetOwned(0u);
}

void Table::MemberConstruct(
  gpg::ReadArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();

  bool savedByName = false;
  archive.ReadBool(&savedByName);
  if (savedByName) {
    TString* name = nullptr;
    archive.ReadPointer(&name, &ownerRef);

    const LuaPlus::TObject* const objectsByName =
      luaH_getstr(static_cast<Table*>(state->_gt.value.p), luaS_newlstr(state, "__serialize_object_for_name", 0x1Bu));
    const LuaPlus::TObject* const named = (objectsByName->tt == LUA_TTABLE)
      ? luaH_getstr(static_cast<Table*>(objectsByName->value.p), name)
      : &luaO_nilobject;
    if (named->tt == LUA_TNIL) {
      throw gpg::SerializationError("Named script object not found");
    }
    if (named->tt != LUA_TTABLE) {
      throw gpg::SerializationError("Named script object was a table on save but isn't on load.");
    }

    result.SetOwned(gpg::MakeRRef(static_cast<Table*>(named->value.p)), 1u);
    return;
  }

  int arraySize = 0;
  archive.ReadInt(&arraySize);
  lu_byte hashSizeLog2 = 0u;
  archive.ReadUByte(&hashSizeLog2);
  result.SetOwned(gpg::MakeRRef(luaH_new(state, arraySize, hashSizeLog2)), 0u);
}

void Table::MemberSaveConstructArgs(
  gpg::WriteArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerSaveConstructArgsResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();

  LuaPlus::Value self{};
  self.p = this;
  if (TString* const name = ResolveSerializedNameForLuaObject(state, self)) {
    archive.WriteBool(true);
    archive.WritePointer(name, gpg::TrackedPointerState::Unowned, ownerRef);
    result.SetOwned(1u);
    return;
  }

  archive.WriteBool(false);
  archive.WriteInt(sizearray);
  archive.WriteUByte(lsizenode);
  result.SetOwned(0u);
}

void LClosure::MemberConstruct(
  gpg::ReadArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();
  lu_byte upvalueCount = 0u;
  archive.ReadUByte(&upvalueCount);
  Closure* const closure = luaF_newLclosure(state, upvalueCount, &state->_gt);
  result.SetOwned(gpg::MakeRRef(&closure->l), 0u);
}

void LClosure::MemberSaveConstructArgs(
  gpg::WriteArchive& archive,
  const int,
  const gpg::RRef&,
  gpg::SerSaveConstructArgsResult& result
)
{
  archive.WriteUByte(nupvalues);
  result.SetOwned(0u);
}

void UpVal::MemberConstruct(
  gpg::ReadArchive&,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  result.SetOwned(gpg::MakeRRef(luaF_newupval(ownerRef.TryUpcastLuaThreadState())), 0u);
}

void UpVal::MemberSaveConstructArgs(
  gpg::WriteArchive&,
  const int,
  const gpg::RRef&,
  gpg::SerSaveConstructArgsResult& result
)
{
  result.SetOwned(0u);
}

void UpVal::MemberDeserialize(
  gpg::ReadArchive* const archive,
  const int,
  const gpg::RRef& ownerRef
)
{
  archive->Read(gpg::RTypeOf<LuaPlus::TObject>(), v, ownerRef);
}

void UpVal::MemberSerialize(
  gpg::WriteArchive* const archive,
  const int,
  const gpg::RRef& ownerRef
) const
{
  archive->Write(gpg::RTypeOf<LuaPlus::TObject>(), v, ownerRef);
}

void Proto::MemberConstruct(
  gpg::ReadArchive&,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  result.SetOwned(gpg::MakeRRef(luaF_newproto(ownerRef.TryUpcastLuaThreadState())), 0u);
}

void Proto::MemberSaveConstructArgs(
  gpg::WriteArchive&,
  const int,
  const gpg::RRef&,
  gpg::SerSaveConstructArgsResult& result
)
{
  result.SetOwned(0u);
}

void lua_State::MemberConstruct(
  gpg::ReadArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();
  bool isMainThread = false;
  archive.ReadBool(&isMainThread);
  if (isMainThread) {
    result.SetUnowned(gpg::MakeRRef(state), 1u);
    return;
  }
  result.SetOwned(gpg::MakeRRef(luaE_newthread(state)), 0u);
}

void lua_State::MemberSaveConstructArgs(
  gpg::WriteArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerSaveConstructArgsResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();
  if (l_G->mainthread != state) {
    throw gpg::SerializationError("Consistency check failed: value.l_G->mainthread == &state");
  }

  const bool isMainThread = (this == state);
  archive.WriteBool(isMainThread);
  if (isMainThread) {
    result.SetUnowned(1u);
    return;
  }

  if (nCcalls != 0u) {
    throw gpg::SerializationError("cannot save a Lua thread with active C calls");
  }
  result.SetOwned(0u);
}

void Udata::MemberConstruct(
  gpg::ReadArchive& archive,
  const int,
  const gpg::RRef& ownerRef,
  gpg::SerConstructResult& result
)
{
  lua_State* const state = ownerRef.TryUpcastLuaThreadState();
  const gpg::TypeHandle payloadType = archive.ReadTypeHandle();
  result.SetOwned(gpg::MakeRRef(luaS_newudata(state, payloadType.type)), 0u);
}

void Udata::MemberSaveConstructArgs(
  gpg::WriteArchive& archive,
  const int,
  const gpg::RRef&,
  gpg::SerSaveConstructArgsResult& result
)
{
  archive.WriteRefCounts(type);
  result.SetOwned(0u);
}

struct TStringSaveConstruct : gpg::SerSaveConstructHelper<TString>
{};

struct TStringConstruct : gpg::SerConstructHelper<TString>
{};

struct TStringSerializer : gpg::SerSaveLoadHelper<TString>
{};

struct TableSaveConstruct : gpg::SerSaveConstructHelper<Table>
{};

struct TableConstruct : gpg::SerConstructHelper<Table>
{};

struct LClosureSaveConstruct : gpg::SerSaveConstructHelper<LClosure>
{};

struct LClosureConstruct : gpg::SerConstructHelper<LClosure>
{};

struct UpValSaveConstruct : gpg::SerSaveConstructHelper<UpVal>
{};

struct UpValConstruct : gpg::SerConstructHelper<UpVal>
{};

struct UpValSerializer : gpg::SerSaveLoadHelper<UpVal>
{};

struct ProtoSaveConstruct : gpg::SerSaveConstructHelper<Proto>
{};

struct ProtoConstruct : gpg::SerConstructHelper<Proto>
{};

/**
 * `gpg::SerSaveConstructHelper<lua_State>`.
 */
struct lua_StateSaveConstruct : gpg::SerSaveConstructHelper<lua_State>
{};

/**
 * `gpg::SerConstructHelper<lua_State>`.
 */
struct lua_StateConstruct : gpg::SerConstructHelper<lua_State>
{};

struct UdataSaveConstruct : gpg::SerSaveConstructHelper<Udata>
{};

struct UdataConstruct : gpg::SerConstructHelper<Udata>
{};

namespace
{
  TStringSaveConstruct gTStringSaveConstruct;

  TStringConstruct gTStringConstruct;

  TStringSerializer gTStringSerializer;

  TableSaveConstruct gTableSaveConstruct;

  TableConstruct gTableConstruct;

  LClosureSaveConstruct gLClosureSaveConstruct;

  LClosureConstruct gLClosureConstruct;

  UpValSaveConstruct gUpValSaveConstruct;

  UpValConstruct gUpValConstruct;

  UpValSerializer gUpValSerializer;

  ProtoSaveConstruct gProtoSaveConstruct;

  ProtoConstruct gProtoConstruct;

  lua_StateSaveConstruct glua_StateSaveConstruct;

  lua_StateConstruct glua_StateConstruct;

  UdataSaveConstruct gUdataSaveConstruct;

  UdataConstruct gUdataConstruct;
} // namespace
