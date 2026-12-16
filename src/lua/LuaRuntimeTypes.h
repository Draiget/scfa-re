// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "lua/LuaPrimitives.h"

using lu_byte = unsigned __int8;
using ls_nstr = int;
using lu_mem = size_t;
using lu_hash = unsigned int;
using ls_hash = int;
using Instruction = unsigned int;
using type_ptrdiff_t = __int64;
using CFunction = int(__cdecl*)(lua_State* L);
using Hook = void(__cdecl*)(lua_State* L, lua_Debug* ar);
using ReallocFunction =
  void*(__cdecl*)(void* ptr, int oldsize, int size, void* data, const char* allocName, unsigned int flags);
using FreeFunction = void(__cdecl*)(void* ptr, int oldsize, void* data);

struct type_lua_longjmp;

struct GCheader
{
  GCObject* next; // Intrusive GC list link.
  lu_byte tt;     // Type tag.
  lu_byte marked; // GC mark/color flags.
};

struct TString
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  lu_byte commonHeaderPad[2]; // CommonHeader tail padding in this fork.

  /**
   * Reserved-word index, one-based, or 0 for an ordinary string.
   *
   * A SINGLE BYTE, and it must stay one. Widening this field to an int32 reads
   * that garbage: it made ordinary identifiers come back with a non-zero
   * `reserved`, so the lexer returned `reserved + FIRST_RESERVED-1` instead of
   * TK_NAME and every `local <name>` after one could fail.
   */
  lu_byte reserved;
  lu_byte reservedPad[3];

  lu_hash hash; // Cached hash for string table lookup.
  size_t len;   // String length in bytes.
  char str[1];  // Flexible array tail.

  /**
   * Reads the characters and interns them in the owning thread's state, handed
   * back owned. Inlined into `SerConstructHelper<TString>::Construct`.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Saves the characters, owned.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  /**
   * Nothing: the construct hook built the string from its characters.
   * `SerSaveLoadHelper<TString>::Deserialize` is a bare `ret`.
   */
  void MemberDeserialize(
    scfa::ReadArchive*
  )
  {}

  /**
   * Nothing: the characters went out with the construct arguments.
   * `SerSaveLoadHelper<TString>::Serialize` is a bare `ret`.
   */
  void MemberSerialize(
    scfa::WriteArchive*
  ) const
  {}
};
// `newlstr` allocates `len + 0x15`: a 20-byte header plus the NUL terminator.

struct Node
{
#if INTPTR_MAX == INT32_MAX
  LuaPlus::TObject i_key; // Hash key.
  LuaPlus::TObject i_val; // Hash value.
  Node* next;             // Collision chain link.

  [[nodiscard]] Node* Next() const noexcept
  {
    return next;
  }
  void SetNext(
    Node* const node
  ) noexcept
  {
    next = node;
  }

  [[nodiscard]] int KeyTag() const noexcept
  {
    return i_key.tt;
  }
  [[nodiscard]] bool KeyIs(
    const int tag
  ) const noexcept
  {
    return i_key.tt == tag;
  }
  void SetKeyTag(
    const int tag
  ) noexcept
  {
    i_key.tt = tag;
  }
  [[nodiscard]] const LuaPlus::Value& KeyValue() const noexcept
  {
    return i_key.value;
  }
  [[nodiscard]] LuaPlus::TObject Key() const noexcept
  {
    return i_key;
  }
  void SetKey(
    const LuaPlus::TObject& key
  ) noexcept
  {
    i_key = key;
  }
#else
  // Changed in our engine implementation on x64: the key's type tag and the chain link share one word,
  // as a key's type needs 4 bits and the link is a distance within the table's node array (at most 2^24
  // nodes, setnodevector), so a node takes 16 bytes rather than 20. Lookups return the address of
  // `i_val`, so the value stays a whole TObject. nblocks still counts the x86 20 (LuaMemAccounting.h).
  LuaPlus::TObject i_val;      // Hash value.
  LuaPlus::Value keyValue;     // Hash key's value.
  std::uint32_t keyTagAndLink; // Low 4 bits: key type, kDeadKeyTag for LUA_TNONE. The rest: signed distance, 0: the end
                               // of the chain.

  static constexpr std::uint32_t kKeyTagMask = 0xFu;
  static constexpr std::uint32_t kDeadKeyTag = 0xFu;
  static constexpr int kLinkShift = 4;

  [[nodiscard]] Node* Next() const noexcept
  {
    const std::int32_t distance = static_cast<std::int32_t>(keyTagAndLink) >> kLinkShift;
    return distance != 0 ? const_cast<Node*>(this) + distance : nullptr;
  }
  void SetNext(
    const Node* const node
  ) noexcept
  {
    const std::int32_t distance = node != nullptr ? static_cast<std::int32_t>(node - this) : 0;
    keyTagAndLink = (keyTagAndLink & kKeyTagMask) | (static_cast<std::uint32_t>(distance) << kLinkShift);
  }

  [[nodiscard]] int KeyTag() const noexcept
  {
    const std::uint32_t tag = keyTagAndLink & kKeyTagMask;
    return tag == kDeadKeyTag ? LUA_TNONE : static_cast<int>(tag);
  }
  /// `tag` is a live type, never LUA_TNONE.
  [[nodiscard]] bool KeyIs(
    const int tag
  ) const noexcept
  {
    return (keyTagAndLink & kKeyTagMask) == static_cast<std::uint32_t>(tag);
  }
  void SetKeyTag(
    const int tag
  ) noexcept
  {
    keyTagAndLink = (keyTagAndLink & ~kKeyTagMask) | (static_cast<std::uint32_t>(tag) & kKeyTagMask);
  }
  [[nodiscard]] const LuaPlus::Value& KeyValue() const noexcept
  {
    return keyValue;
  }
  [[nodiscard]] LuaPlus::TObject Key() const noexcept
  {
    LuaPlus::TObject key;
    key.tt = KeyTag();
    key.value = keyValue;
    return key;
  }
  void SetKey(
    const LuaPlus::TObject& key
  ) noexcept
  {
    SetKeyTag(key.tt);
    keyValue = key.value;
  }
#endif
};


struct Table
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  // Added in our engine implementation (lua_GcCleanLists, LuaGcCleanLists.inl): `gcFlags` says
  // whether the table was written since its last traversal, and `gcListLow`/`gcListHigh` where
  // that traversal's child list is.
  lu_byte gcFlags;
  lu_byte gcListLow;
  int8_t flags;      // Cached "missing TM" bitset.
  lu_byte lsizenode; // log2(node array size).
  std::uint16_t gcListHigh;
  LuaPlus::ObjectPointer<Table> metatable;
  LuaPlus::ObjectPointer<LuaPlus::TObject> array; // Dense integer-key part.
  LuaPlus::ObjectPointer<Node> node;              // Hash node array.
  LuaPlus::ObjectPointer<Node> firstfree;         // First free hash node.
  LuaPlus::ObjectPointer<GCObject> gclist;        // GC gray list link.
  int sizearray;                                  // Dense array slot count.

  /**
   * Serializes one table metatable pointer lane, dense array payload lanes,
   * and non-empty hash key/value lanes using the archive owner context.
   */
  void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Deserializes one Lua table metatable pointer lane, dense array payload
   * lanes, and hashed key/value lanes under owner GC traversal lock.
   */
  void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Reads whether the table was saved by name. A named table is looked up in the loading state's
   * `__serialize_object_for_name` and handed back as it is.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Saves the table's name when the owning state's `__serialize_name_for_object` has one for it, otherwise its array
   * and hash sizes.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  static scfa::RType* sType;
};

/**
 * Added in our engine implementation (lua_GcCleanLists): every store into a table's array or hash slots, and every
 * change of its metatable.
 */
extern "C" void LuaTableFirstWrite(Table* table) noexcept;

inline void LuaTableWritten(
  Table* const table
) noexcept
{
  if ((table->gcFlags & 1u) == 0u) { // the first store since a collection traversed it
    LuaTableFirstWrite(table);
  }
}

/// luaH_new: a new table is written and has no list (LuaGcSideMarks.inl).
inline void LuaTableInitGcList(
  Table* const table
) noexcept
{
  table->gcFlags = 1u;
  table->gcListLow = 0xFFu;
  table->gcListHigh = 0xFFFFu;
}

struct Udata
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  Table* metatable;
  /// The payload's reflected type. Stock Lua keeps a byte count here; this fork
  /// keeps the type - see LuaObject::GetUserData, which reads it from +0x0C and
  /// takes the payload from +0x10.
  scfa::RType* type;

  /** The payload object, which directly follows this header. */
  [[nodiscard]] void* Payload() noexcept
  {
    return this + 1;
  }

  /**
   * Serializes userdata metatable pointer lane and typed payload bytes using
   * one owning Lua thread reference as archive owner context.
   */
  void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Deserializes userdata metatable pointer lane and payload bytes under one
   * owning Lua thread traversal lock context.
   */
  void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Reads the payload type and builds a default-constructed userdata of it in the owning thread's state
   * (`luaS_newudata`), owned. Inlined into `SerConstructHelper<Udata>::Construct`.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Saves the payload type, owned. Inlined into
   * `SerSaveConstructHelper<Udata>::SaveConstructArgs`.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  static scfa::RType* sType;
};

struct CClosure
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  int8_t reservedHeader[2];
  lu_byte nupvalues;
  lu_byte isC;
  GCObject* gclist;
  CFunction f;
  lu_byte reservedTail[36]; // Build-specific expansion before upvalue tail.
  LuaPlus::TObject upvalue_m1[1];
  LuaPlus::TObject upvalue[1];
};

/**
 * Added in our engine implementation (multiplayer saves on the server, issue #577): a C closure a save writes as
 * another value instead of by name.
 */
inline bool (*gLuaSaveCClosureAs)(const CClosure* closure, LuaPlus::TObject& out) = nullptr;

struct LocVar
{
  TString* varname;
  int startpc;
  int endpc;
};

// Proto's `int64_t reserved8` forces a natural 8-byte alignment, so any
// `align(4)` here would be silently ignored (C4359). Don't add an alignment
// specifier.
struct Proto
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  LuaPlus::TObject* k; // Constant table.
  Instruction* code;   // Bytecode stream.
  Proto** p;           // Nested function prototypes.
  int* lineinfo;       // PC -> source line map.
  LocVar* locvars;     // Local debug names/ranges.
  TString** upvalues;  // Upvalue names.
  TString* source;     // Defining chunk name.
  int sizeupvalues;
  int sizek;
  int sizecode;
  int sizelineinfo;
  int sizep;
  int sizelocvars;
  int lineDefined;
  GCObject* gclist;
  lu_byte nups;
  lu_byte numparams;
  lu_byte is_vararg;
  lu_byte maxstacksize;
  int32_t reserved0;
  int32_t reserved1;
  int32_t reserved2;
  int32_t reserved3;
  int32_t reserved4;
  int32_t reserved5;
  int32_t reserved6;
  int32_t reserved7;
  int64_t reserved8;

  /**
   * Serializes proto scalar metadata, constants/code/nested-proto lanes, and
   * debug name/source pointer lanes under the owning thread archive context.
   */
  void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Deserializes proto scalar metadata, constants/code/nested-proto lanes,
   * and debug name/source pointer lanes, then validates bytecode consistency.
   */
  void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Builds an empty prototype in the owning thread's state, owned. Inlined into
   * `SerConstructHelper<Proto>::Construct`.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Saves nothing; the prototype is owned. Inlined into
   * `SerSaveConstructHelper<Proto>::SaveConstructArgs`.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  static scfa::RType* sType;
};

// `traverseproto` marks the whole object: mov eax,[esi+20h]                 source
// cmp [esi+28h], eax / mov ecx,[esi+8]  / [ecx+eax*8]   sizek / k, 8-byte TObject cmp
// [esi+24h], eax / mov ecx,[esi+1Ch]/ [ecx+eax*4]   sizeupvalues / upvalues cmp
// [esi+34h], edi / mov edx,[esi+10h]/ [edx+edi*4]   sizep / p cmp [esi+38h], ecx
// sizelocvars
//
// `singlevaraux` resolves a local through the same object: mov ecx,[ebx]  / mov
// edi,[ecx+18h]   fs->f, then f->locvars lea ecx,[ecx+ecx*2] / [edi+ecx*4]    12-byte
// LocVar stride

// The chunk writer pins the rest of the object, and it is the only place that
// reads every remaining field in one pass. `DumpFunction` walks them in
// declaration order:
//
//     mov eax,[ebx+3Ch]                 lineDefined
//     movzx edx,byte ptr [ebx+44h]      nups
//     mov cl,byte ptr [ebx+45h]         numparams
//     mov al,byte ptr [ebx+46h]         is_vararg
//     movzx edx,byte ptr [ebx+47h]      maxstacksize
//     mov ecx,[ebx+30h] / mov edx,[ebx+14h] / add ecx,ecx twice
//                                       sizelineinfo / lineinfo, 4-byte stride
//     mov edx,[ebx+2Ch] / mov eax,[ebx+0Ch] / add edx,edx twice
//                                       sizecode / code, 4-byte Instruction
//
// The two vector lanes are what tell `DumpLines` and `DumpCode` apart, so the
// +0x30/+0x14 and +0x2C/+0x0C pairs have to stay exactly as they are; the
// out-of-line `DumpLines` reads the same +0x30/+0x14 pair.

struct UpVal
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  LuaPlus::TObject* v;    // Points to stack slot when open.
  LuaPlus::TObject value; // Closed value storage.

  /**
   * Builds a closed upvalue in the owning thread's state, owned. Inlined into
   * `SerConstructHelper<UpVal>::Construct`.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Saves nothing; the upvalue is owned. Inlined into
   * `SerSaveConstructHelper<UpVal>::SaveConstructArgs`.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  /**
   * Loads the value `v` points at. Inlined into
   * `SerSaveLoadHelper<UpVal>::Deserialize`.
   */
  void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Saves the value `v` points at. Inlined into
   * `SerSaveLoadHelper<UpVal>::Serialize`.
   */
  void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef) const;
};

// luaF_newupval allocates "push 14h" and stores "lea eax,[esi+0Ch]" into
// [esi+8]: v at +0x08 points at value at +0x0C.

// Shares its header with CClosure: tt/marked are single bytes like every other
// collectable, and nupvalues/isC sit at +0x08/+0x09. The previous model made
// tt and marked int32, which pushed p to +0x20 and the upvalue array to +0x24 -
// every `cl.l.p` read was landing on the wrong field.
struct LClosure
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  lu_byte reservedAfterHeader[2]; // CommonHeader tail padding.
  lu_byte nupvalues;
  lu_byte isC;
  lu_byte reservedAfterCounts[2];
  GCObject* gclist;
  LuaPlus::TObject g; // Closure environment/global table.
  Proto* p;
  UpVal* upvals[1]; // Flexible tail, one pointer each.

  /**
   * Serializes one closure's proto pointer, global-object lane, and upvalue
   * pointer array lanes under the owning thread archive context.
   */
  void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Deserializes prototype/global-object/upvalue pointer lanes for one
   * Lua closure object.
   */
  void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Reads the upvalue count and builds a closure with that many slots over the owning thread's globals, owned. Inlined
   * into `SerConstructHelper<LClosure>::Construct`.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Saves the upvalue count, owned. Inlined into
   * `SerSaveConstructHelper<LClosure>::SaveConstructArgs`.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  static scfa::RType* sType;
};

union Closure
{
  CClosure c;
  LClosure l;
};

struct CallInfo
{
  LuaPlus::StkId base; // Base stack slot for this frame.
  LuaPlus::StkId top;  // Stack limit for this frame.
  int state;           // CI_* state flags.
  const Instruction* savedpc;
  const Instruction** pc; // Live interpreter PC pointer.
  int32_t reserved0;
  int32_t reserved1;
  int32_t reserved2;
  int tailcalls; // Number of collapsed tail calls.
  int32_t reserved3;
};

struct Mbuffer
{
  char* buffer;
  size_t buffsize;
};

struct stringtable
{
  GCObject** hash;
  ls_nstr nuse;
  int size;
};

struct GCState
{
  GCObject* tmark;
  GCObject* wk;
  GCObject* wv;
  GCObject* wkv;
  global_State* g;
  lua_State* L;
};

// Every offset below is pinned by a concrete instruction in the shipped
// binary; see the static_assert block after lua_State for the citations. The
// struct previously modelled the head region four bytes short (no `tmudata`
// lane), which pushed `buff` through `_defaultmetatypes` onto the wrong slots
// and made `_registry`/`_defaultmeta` alias each other's halves.
struct global_State
{
  stringtable strt;                        // Interned string table.
  GCObject* rootgc;                        // Main GC root list.
  GCObject* rootgc1;                       // Secondary GC root list lane (debug traversal).
  GCObject* rootudata;                     // Userdata root list.
  GCObject* tmudata;                       // Userdata queued for finalization.
  Mbuffer buff;                            // Scratch concat buffer.
  lu_mem GCthreshold;                      // Next GC trigger threshold.
  int32_t gcTraversalLockDepth;            // GC traversal lock counter used by debug helpers.
  lu_mem nblocks;                          // Bytes currently allocated.
  LuaPlus::TObject _registry;              // Registry table.
  LuaPlus::TObject _defaultmeta;           // Default table/userdata metatable.
  lua_State* mainthread;                   // Main thread.
  lua_State* lstate;                       // Currently active thread.
  Node dummynode[1];                       // Shared empty-table node.
  TString* tmname[18];                     // Interned tag-method names.
  TString* typenames[12];                  // Interned type-name strings, indexed by tag.
  LuaPlus::TObject _defaultmetatypes[12];  // Default metatable per type tag.
  void (*fatalErrorFunc)(void);            // Fatal VM error sink.
  void* memData;                           // Allocator user context.
  ReallocFunction reallocFunc;             // Custom realloc callback.
  FreeFunction freeFunc;                   // Custom free callback.
  int minimumstrings;                      // String table floor.
  moho::Sim* globalUserData;               // Engine-owned Lua global userdata.
  void(__cdecl* userGCFunction)(GCState*); // Engine GC callback hook.
  lu_byte allocationTrackingEnabled;       // Debug allocation-tracking gate.
  lu_byte hookmask;                        // Hook event mask (CALL/RET/LINE/COUNT).
  lu_byte allowhook;                       // Hook enable gate.
  lu_byte reservedAfterAllowHook;          // Padding to the hook-count block.
  int32_t basehookcount;                   // Hook countdown reset value.
  int32_t hookcount;                       // Current hook countdown.
  Hook hook;                               // Active debug hook callback.
};

struct alignas(
  8
) lua_State
{
  GCObject* next;
  lu_byte tt;
  lu_byte marked;
  LuaPlus::TObject* top;            // First free stack slot.
  LuaPlus::StkId base;              // Base of current function frame.
  global_State* l_G;                // Shared global VM state.
  CallInfo* ci;                     // Current call frame.
  LuaPlus::StkId stack_last;        // Last valid stack slot.
  LuaPlus::StkId stack;             // Stack base.
  int stacksize;                    // Allocated stack slots.
  CallInfo* end_ci;                 // End of callinfo array.
  CallInfo* base_ci;                // Callinfo array start.
  unsigned __int16 size_ci;         // Number of CallInfo entries.
  unsigned __int16 nCcalls;         // Nested C-call depth.
  LuaPlus::TObject _gt;             // Thread global table reference.
  GCObject* openupval;              // Open upvalue list head.
  GCObject* gclist;                 // Thread GC list link.
  unsigned int allocFlags;          // Allocator behavior flags.
  LuaPlus::LuaState* stateUserData; // C++ LuaState wrapper back-pointer.

  /**
   * Serializes raw VM stack/callframe/global/upvalue lanes for one
   * `lua_State` runtime object.
   */
  void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Restores one Lua thread stack/callframe/global/upvalue lane set from a
   * serialized archive payload.
   */
  void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

  /**
   * Reads whether the saved thread was the main one: that is the loading state itself, handed back unowned; any other
   * becomes a new thread of it, owned. Inlined into `SerConstructHelper<lua_State>::Construct`.
   */
  static void MemberConstruct(
    scfa::ReadArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerConstructResult& result
  );

  /**
   * Checks the thread belongs to the owning state and saves whether it is
   * the main one; refuses a thread inside a C call.
   */
  void MemberSaveConstructArgs(
    scfa::WriteArchive& archive,
    int version,
    const scfa::RRef& ownerRef,
    scfa::SerSaveConstructArgsResult& result
  );

  // The object ends at +0x48: lua_open allocates it with "push 48h" ->
  // luaM_realloc, and f_luaopen stores sizeof(lua_State) + sizeof(global_State)
  // into nblocks as 0x1A8, which leaves exactly 0x1A8 - 0x160 = 0x48 for this
  // struct. It used to carry 0x20 bytes of unproven trailing slots
  // (errorJmp/errfunc/allocName and filler), so any write through them landed
  // past the real allocation.

  static scfa::RType* sType;
};

union GCObject
{
  GCheader gch;
  TString ts;
  Udata u;
  Closure cl;
  Table h;
  Proto p;
  UpVal uv;
  lua_State th;
};

/**
 * Lua 5.0's `valtogco` (lstate.h): every collectable object is a member of the
 * `GCObject` union (a closure through `Closure`), and a union is
 * pointer-interconvertible with its members, so one of them is the union. The
 * way back is the member: `&o->ts`, `&o->h`, `&o->cl.l`.
 */
template <class T>
  requires(
    std::is_same_v<std::remove_const_t<T>, GCheader> || std::is_same_v<std::remove_const_t<T>, TString> ||
    std::is_same_v<std::remove_const_t<T>, Udata> || std::is_same_v<std::remove_const_t<T>, Closure> ||
    std::is_same_v<std::remove_const_t<T>, CClosure> || std::is_same_v<std::remove_const_t<T>, LClosure> ||
    std::is_same_v<std::remove_const_t<T>, Table> || std::is_same_v<std::remove_const_t<T>, Proto> ||
    std::is_same_v<std::remove_const_t<T>, UpVal> || std::is_same_v<std::remove_const_t<T>, lua_State>
  )
[[nodiscard]] inline auto* valtogco(
  T* const object
) noexcept
{
  if constexpr (std::is_const_v<T>) {
    return reinterpret_cast<const GCObject*>(object);
  } else {
    return reinterpret_cast<GCObject*>(object);
  }
}

#if INTPTR_MAX == INT32_MAX

// LClosure. luaF_newLclosure allocates "lea eax, ds:1Ch[ebx*4]"
// - 0x1C plus four bytes per upvalue - so the upvalue array starts at 0x1C. It
// then writes nupvalues with "mov [esi+8], bl" and the environment TObject with
// "mov [esi+10h], ecx" / "mov [esi+14h], edx". p at 0x18 is confirmed twice
// over: luaD_precall reads "mov edx,[ebp+4]" / "mov edi,[edx+18h]", and
// luaF_getlocalname reads "mov ebx,[ecx+18h]".

// global_State head region. Each offset below is taken from a single named instruction rather
// than inferred from neighbouring fields. strt.nuse/.size   checkSizes "mov eax,[ecx+8]" / "cmp
// [ecx+4],eax" rootgc/rootgc1/rootudata/tmudata f_luaopen zeroes +0x0C/+0x10/+0x14/+0x18 buff
// checkSizes  "mov edx,[eax+1Ch]" (buffer) / "cmp [ecx+20h],40h" (buffsize) GCthreshold
// lua_getgcthreshold "mov eax,[ecx+24h]; shr eax,0Ah" _registry         negindex
// LUA_REGISTRYINDEX returns "mov eax,[eax+10h]; add eax,30h", and the registry-by-integer lane
// reads the table out of "mov eax,[edx+34h]" - so tt is 0x30, value 0x34 _defaultmeta
// lua_setmetatable falls back to "mov ecx,[esi+10h]; add ecx,38h" when the pushed value is nil,
// which is stock Lua's defaultmeta(L) mainthread        markroot    "mov edi,[ecx+40h]" ->
// traversestack lstate            f_luaopen   "mov [ebp+44h],esi" (the second thread slot)
// dummynode         f_luaopen   zeroes +0x48/+0x50/+0x58 = i_key.tt / i_val.tt / next
// tmname[18]        luaT_init esi = 0x5C, step 4, "cmp esi,0A4h; jl" typenames[12]
// luaB_type "mov ecx,[edx+ecx*4+0A4h]" _defaultmetatypes[12] luaT_gettmbyobj "lea
// eax,[ecx+eax*8+0D4h]"; markroot loops esi = 0xD8..0x138 step 8 over the value halves
// f_luaopen allocates the object with luaM_realloc(&thread, 0, 0, 0x160u), and
// its last field write is "mov [ebp+15Ch], ebx" (hook). The struct therefore
// ends at 0x160. The same function then stores sizeof(lua_State) +
// sizeof(global_State) into nblocks as the literal 0x1A8, which cross-checks
// 0x160 against lua_State's 0x48.
#endif
