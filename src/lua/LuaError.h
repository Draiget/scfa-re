// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "legacy/exceptions/StdExcept.h"
#include "lua/LuaPrimitives.h"

namespace lua
{
  /**
   * C++ exception thrown by the Lua runtime when an error condition occurs.
   * Wraps the Lua error message and stores the originating `lua_State*` and
   * numeric error code.
   */
  class lua_Error : public fa::runtime_error
  {
  public:
    /**
     * Constructs a `lua_Error` from an error message string, stores the originating `lua_State` and numeric error code.
     * Inherits message storage from `fa::runtime_error`.
     */
    lua_Error(lua_State* lua_state, int errcode, const char* err);

    /**
     * Constructs a `lua_Error` whose message is whatever string sits on top of the Lua stack - the form the error
     * machinery uses once a handler has already produced the text.
     */
    lua_Error(lua_State* lua_state, int errcode);

    /**
     * Copy-constructs one Lua error payload, preserving the source runtime
     * error text plus `L` and `code` lanes.
     */
    lua_Error(const lua_Error& error);

    /**
     * Destroys one base Lua error payload by delegating to the inherited
     * `fa::runtime_error` destruction lane.
     */
    ~lua_Error() override;

    lua_State* L; // originating lua state
    int code;     // numeric lua error code (e.g. LUA_ERRMEM, LUA_ERRRUN)
  };

  // The constructor confirms both, either side of the vtable store.
  SCFA_LAYOUT_ASSERT(offsetof(lua_Error, L) == 0x28, "lua_Error::L offset must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(lua_Error, code) == 0x2C, "lua_Error::code offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(sizeof(lua_Error) == 0x30, "lua_Error size must be 0x30");
} // namespace lua

/**
 * Specialized Lua memory-allocation exception lane used by `luaM_realloc`
 * throw paths.
 */
class lua_MemError : public lua::lua_Error
{
public:
  /**
   * Copy-constructs one memory-error lane from an existing Lua error payload
   * and installs the derived `lua_MemError` vtable.
   */
  lua_MemError(const lua::lua_Error& error);

  /**
   * Destroys one `lua_MemError` object and releases exception storage through
   * the usual C++ virtual-destruction path.
   */
  ~lua_MemError() override;
};

SCFA_LAYOUT_ASSERT(sizeof(lua_MemError) == 0x30, "lua_MemError size must be 0x30");

/**
 * Runtime-error exception lane used by Lua protected-call failure paths.
 */
class lua_RuntimeError : public lua::lua_Error
{
public:
  /**
   * Copy-constructs one runtime-error lane from an existing Lua error payload
   * and installs the derived `lua_RuntimeError` vtable.
   */
  lua_RuntimeError(const lua::lua_Error& error);

  /**
   * Destroys one `lua_RuntimeError` object and releases exception storage
   * through the normal scalar-deleting destructor path.
   */
  ~lua_RuntimeError() override;
};

SCFA_LAYOUT_ASSERT(sizeof(lua_RuntimeError) == 0x30, "lua_RuntimeError size must be 0x30");

/**
 * Secondary error lane used when Lua error handling itself faults.
 */
class lua_ErrorError : public lua::lua_Error
{
public:
  /**
   * Copy-constructs one error-error lane from an existing Lua error payload
   * and installs the derived `lua_ErrorError` vtable.
   */
  lua_ErrorError(const lua::lua_Error& error);

  /**
   * Destroys one `lua_ErrorError` object and releases exception storage
   * through the normal scalar-deleting destructor path.
   */
  ~lua_ErrorError() override;
};

SCFA_LAYOUT_ASSERT(sizeof(lua_ErrorError) == 0x30, "lua_ErrorError size must be 0x30");

class lua_SyntaxError : public lua::lua_Error
{
public:
  /**
   * Copies an existing Lua error payload into a syntax-error exception object
   * and installs the derived vtable.
   */
  lua_SyntaxError(const lua::lua_Error& error);

  /**
   * Destroys one `lua_SyntaxError` object and releases exception storage
   * through the normal scalar-deleting destructor path.
   */
  ~lua_SyntaxError() override;
};

SCFA_LAYOUT_ASSERT(sizeof(lua_SyntaxError) == 0x30, "lua_SyntaxError size must be 0x30");
