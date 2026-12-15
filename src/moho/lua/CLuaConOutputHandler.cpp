// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/lua/CScrLuaInitForm.h"
#include "moho/lua/CLuaConOutputHandler.h"

#include <cstdint>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "gpg/core/utils/Logging.h"
#include "moho/lua/CScrLuaBinder.h"
#include "moho/lua/CScrLuaObjectFactory.h"

namespace
{
  constexpr const char* kAddConOutputReceiverHelp = "handler AddConsoleOutputReciever(func(text))";
  constexpr const char* kRemoveConOutputReceiverHelp = "RemoveConsoleOutputReciever(handler)";

  /**
   * Builds `gpg::RRef` for `CLuaConOutputHandler*` userdata payload. A `gpg::RRef` names a value *by address*: `mObj`
   * points at storage holding a `mType`, which here is the reflected type of `CLuaConOutputHandler*`.
   */
  gpg::RRef MakeConOutputHandlerPointerRef(
    moho::CLuaConOutputHandler*& handlerSlot
  )
  {
    gpg::RRef ref{};
    ref.mObj = &handlerSlot;
    ref.mType = moho::CLuaConOutputHandler::GetPointerType();
    return ref;
  }

  /**
   * Recreates LuaPlus userdata extraction shape: - `mObj` is pointer to userdata value slot (pointer-to-pointer
   * payload), - `mType` is reflection type stored next to that slot.
   */
  gpg::RRef ExtractUserDataSlotRef(
    const LuaPlus::LuaObject& userDataObject
  )
  {
    if (!userDataObject.IsUserData()) {
      return gpg::RRef{};
    }

    return userDataObject.GetUserData();
  }

  void ValidateLuaArgCount(
    LuaPlus::LuaState* const state,
    const char* const help,
    const int expectedCount
  )
  {
    const int actualCount = lua_gettop(state->m_state);
    if (actualCount != expectedCount) {
      luaL_error(state->m_state, "%s\n  expected %d args, but got %d", help, expectedCount, actualCount);
    }
  }

  [[nodiscard]]
  bool IsLuaFunctionLike(
    const LuaPlus::LuaState* const state,
    const int stackIndex
  )
  {
    return (lua_type(state->m_state, stackIndex) | 1) == LUA_TFUNCTION;
  }

  /**
   * Calls callback with one string argument and restores prior stack top.
   */
  void LuaCallStr(
    const LuaPlus::LuaObject& callback,
    const char* text
  )
  {
    lua_State* const activeState = callback.GetActiveCState();
    const int savedTop = lua_gettop(activeState);
    const_cast<LuaPlus::LuaObject&>(callback).PushStack(activeState);
    lua_pushstring(activeState, text ? text : "");
    lua_call(activeState, 1, 1);
    lua_settop(activeState, savedTop);
  }

  /**
   * Unlinks handler from its current list position and relinks it at the tail
   * of the global console output handler list.
   */
  void RelinkConOutputHandlerTail(
    moho::CLuaConOutputHandler* const handler
  )
  {
    if (handler == nullptr) {
      return;
    }

    handler->ListLinkBefore(&moho::CON_GetOutputHandlers());
  }

  template <typename TObject>
  void MaterializeReflectionSingleton(
    TObject& singleton
  )
  {
    (void)singleton;
  }
} // namespace

namespace moho
{
  gpg::RType* CLuaConOutputHandler::sType = nullptr;
  gpg::RType* CLuaConOutputHandler::sPointerType = nullptr;
  CLuaConOutputHandlerTypeInfo gCLuaConOutputHandlerTypeInfo{};

  gpg::RType* CLuaConOutputHandler::GetPointerType()
  {
    if (!sPointerType) {
      sPointerType = gpg::LookupRType(typeid(CLuaConOutputHandler*));
    }
    return sPointerType;
  }
  CScrLuaMetatableFactory<CLuaConOutputHandler*> CScrLuaMetatableFactory<CLuaConOutputHandler*>::sInstance{};

  /**
   * Reallocates startup metatable-factory index lane for
   * `CScrLuaMetatableFactory<CLuaConOutputHandler*>`.
   */
  void RegisterCLuaConOutputHandlerFactoryIndexBootstrap()
  {
    const std::int32_t index = CScrLuaObjectFactory::AllocateFactoryObjectIndex();
    CScrLuaMetatableFactory<CLuaConOutputHandler*>::Instance().SetFactoryObjectIndexForRecovery(index);
  }

  /**
   * Materializes the global reflection descriptor for CLuaConOutputHandler.
   */
  void RegisterCLuaConOutputHandlerTypeInfoBootstrap()
  {
    MaterializeReflectionSingleton(gCLuaConOutputHandlerTypeInfo);
  }
} // namespace moho

namespace
{
  struct CLuaConOutputHandlerTypeInfoBootstrap
  {
    CLuaConOutputHandlerTypeInfoBootstrap()
    {
      moho::RegisterCLuaConOutputHandlerFactoryIndexBootstrap();
      moho::RegisterCLuaConOutputHandlerTypeInfoBootstrap();
    }
  };

  CLuaConOutputHandlerTypeInfoBootstrap gCLuaConOutputHandlerTypeInfoBootstrap;
} // namespace

moho::CLuaConOutputHandler::CLuaConOutputHandler(
  const LuaPlus::LuaObject& callback
)
  : IConOutputHandler()
  , mCallback(callback)
{}

/**
 * Preregisters the CLuaConOutputHandler RTTI descriptor for global lookup.
 */
moho::CLuaConOutputHandlerTypeInfo::CLuaConOutputHandlerTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(moho::CLuaConOutputHandler), this);
}

moho::CLuaConOutputHandler::~CLuaConOutputHandler() = default;

gpg::RType* moho::CLuaConOutputHandler::GetClass() const
{
  return gpg::RTypeOf<moho::CLuaConOutputHandler>();
}

gpg::RRef moho::CLuaConOutputHandler::GetDerivedObjectRef()
{
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::CLuaConOutputHandler>(this);
  return out;
}

void moho::CLuaConOutputHandler::Handle(
  const char* const text
)
{
  LuaCallStr(mCallback, text);
}

moho::CScrLuaMetatableFactory<moho::CLuaConOutputHandler*>::CScrLuaMetatableFactory()
  : CScrLuaObjectFactory(CScrLuaObjectFactory::AllocateFactoryObjectIndex())
{}

moho::CScrLuaMetatableFactory<moho::CLuaConOutputHandler*>&
moho::CScrLuaMetatableFactory<moho::CLuaConOutputHandler*>::Instance()
{
  return sInstance;
}

LuaPlus::LuaObject moho::CScrLuaMetatableFactory<moho::CLuaConOutputHandler*>::Create(
  LuaPlus::LuaState* const state
)
{
  return SCR_CreateSimpleMetatable(state);
}

moho::CLuaConOutputHandlerTypeInfo::~CLuaConOutputHandlerTypeInfo() = default;

const char* moho::CLuaConOutputHandlerTypeInfo::GetName() const
{
  return "CLuaConOutputHandler";
}

void moho::CLuaConOutputHandlerTypeInfo::AddBaseRObject(
  gpg::RType* const typeInfo
)
{
  gpg::RType* const rObjectType = gpg::RTypeOf<gpg::RObject>();
  gpg::AddReflectedBaseType(typeInfo, rObjectType, gpg::BaseSubobjectOffset<CLuaConOutputHandler, gpg::RObject>());
}

void moho::CLuaConOutputHandlerTypeInfo::Init()
{
  size_ = sizeof(CLuaConOutputHandler);
  AddBaseRObject(this);
  gpg::RType::Init();
  Finish();
}

/**
 * Returns the binder definition used to expose AddConsoleOutputReciever to Lua.
 */
moho::CScrLuaInitForm* moho::func_AddConsoleOutputReciever_LuaFuncDef()
{
  static CScrLuaBinder binder(
    moho::SCR_UserLuaInitSet(),
    "AddConsoleOutputReciever",
    &moho::cfunc_AddConsoleOutputReciever,
    nullptr,
    "<global>",
    kAddConOutputReceiverHelp
  );
  return &binder;
}

/**
 * Returns the binder definition used to expose RemoveConsoleOutputReciever to Lua.
 */
moho::CScrLuaInitForm* moho::func_RemoveConsoleOutputReciever_LuaFuncDef()
{
  static CScrLuaBinder binder(
    moho::SCR_UserLuaInitSet(),
    "RemoveConsoleOutputReciever",
    &moho::cfunc_RemoveConsoleOutputReciever,
    nullptr,
    "<global>",
    kRemoveConOutputReceiverHelp
  );
  return &binder;
}

moho::CScrLuaInitForm* moho::register_AddConsoleOutputReciever_LuaFuncDef()
{
  return func_AddConsoleOutputReciever_LuaFuncDef();
}

moho::CScrLuaInitForm* moho::register_RemoveConsoleOutputReciever_LuaFuncDef()
{
  return func_RemoveConsoleOutputReciever_LuaFuncDef();
}

LuaPlus::LuaObject moho::SCR_CreateLuaConOutputHandlerObject(
  LuaPlus::LuaState* const state,
  CLuaConOutputHandler* const handler
)
{
  LuaPlus::LuaObject out;
  LuaPlus::LuaObject metatable = CScrLuaMetatableFactory<CLuaConOutputHandler*>::Instance().Get(state);
  // The ref names this local, not the handler: `AssignNewUserData` copies the
  // pointer out of it into the userdata payload, which is where
  // `SCR_GetLuaConOutputHandlerSlot` later reads it from.
  CLuaConOutputHandler* handlerPointer = handler;
  out.AssignNewUserData(state, MakeConOutputHandlerPointerRef(handlerPointer));
  out.SetMetaTable(metatable);
  return out;
}

moho::CLuaConOutputHandler** moho::SCR_GetLuaConOutputHandlerSlot(
  const LuaPlus::LuaObject& object
)
{
  LuaPlus::LuaObject payload(object);
  if (payload.IsTable()) {
    payload = moho::SCR_GetLuaTableField(payload.GetActiveState(), payload, "_c_object");
  }

  if (!payload.IsUserData()) {
    return nullptr;
  }

  const gpg::RRef userDataRef = ExtractUserDataSlotRef(payload);
  const gpg::RRef upcast = gpg::REF_UpcastPtr(userDataRef, moho::CLuaConOutputHandler::GetPointerType());
  return static_cast<CLuaConOutputHandler**>(upcast.mObj);
}

int moho::cfunc_AddConsoleOutputReciever(
  lua_State* const luaContext
)
{
  auto* const state = moho::SCR_ResolveBindingState(luaContext);
  return cfunc_AddConsoleOutputRecieverL(state);
}

int moho::cfunc_AddConsoleOutputRecieverL(
  LuaPlus::LuaState* const state
)
{
  ValidateLuaArgCount(state, kAddConOutputReceiverHelp, 1);
  if (!IsLuaFunctionLike(state, 1)) {
    gpg::Warnf("AddConsoleOutputReciever received an object that was not a function!");
    return 0;
  }

  const LuaPlus::LuaObject callback(LuaPlus::LuaStackObject(state, 1));
  auto* const handler = new CLuaConOutputHandler(callback);
  LuaPlus::LuaObject wrapped = SCR_CreateLuaConOutputHandlerObject(state, handler);

  RelinkConOutputHandlerTail(handler);

  wrapped.PushStack(state);
  return 1;
}

int moho::cfunc_RemoveConsoleOutputReciever(
  lua_State* const luaContext
)
{
  auto* const state = moho::SCR_ResolveBindingState(luaContext);
  return cfunc_RemoveConsoleOutputRecieverL(state);
}

int moho::cfunc_RemoveConsoleOutputRecieverL(
  LuaPlus::LuaState* const state
)
{
  ValidateLuaArgCount(state, kRemoveConOutputReceiverHelp, 1);

  const LuaPlus::LuaObject payload(LuaPlus::LuaStackObject(state, 1));
  CLuaConOutputHandler** const slot = SCR_GetLuaConOutputHandlerSlot(payload);
  GPG_ASSERT(slot != nullptr);
  if (!slot) {
    return 0;
  }

  CLuaConOutputHandler* const handler = *slot;
  GPG_ASSERT(handler != nullptr);
  if (!handler) {
    return 0;
  }

  handler->ListUnlink();
  delete handler;
  return 0;
}

namespace
{
  /**
   * Drives this file's Lua binder registrations.
   *
   * Nothing in this tree reproduces that array, so a thunk that no source line
   * names is simply never run - the binder is never constructed, the form never
   * joins its init-form set, and the global it publishes is missing at runtime
   * with no diagnostic beyond FAF's own "access to nonexistent global
   * variable".
   *
   * This object is that call, and it is also the source-level invocation
   * that keeps the thunks out of the linker's dead-strip.
   */
  struct CLuaConOutputHandlerLuaBinderBootstrap
  {
    CLuaConOutputHandlerLuaBinderBootstrap()
    {
      (void)::moho::register_AddConsoleOutputReciever_LuaFuncDef();
      (void)::moho::register_RemoveConsoleOutputReciever_LuaFuncDef();
    }
  };

  const CLuaConOutputHandlerLuaBinderBootstrap gCLuaConOutputHandlerLuaBinderBootstrap{};
} // namespace
