// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/effects/rendering/IEffect.h"
#include "moho/effects/rendering/IEffectManager.h"
#include "moho/script/CScriptObject.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  /**
   * Emits one unowned tracked pointer lane for `IEffectManager*`.
   */
  gpg::WriteArchive* SerializeIEffectManagerPointer(
    moho::IEffectManager** const managerField,
    gpg::WriteArchive* const archive
  )
  {
    archive->WritePointer<moho::IEffectManager>(
      managerField ? *managerField : nullptr, gpg::TrackedPointerState::Unowned, gpg::RRef{}
    );
    return archive;
  }

} // namespace

namespace moho
{
  /**
   * Loads `CScriptObject` base payload, then reads one unowned
   * `IEffectManager*` pointer lane and one trailing integer lane.
   */
  void IEffect::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef nullOwner{};
    archive->Read(gpg::RTypeOf<moho::CScriptObject>(), static_cast<moho::CScriptObject*>(this), nullOwner);

    moho::IEffectManager* manager = nullptr;
    archive->ReadPointer(&manager, &nullOwner);
    mManager = manager;

    archive->ReadInt(&mScriptObjectToken);
  }

  /**
   * Saves `CScriptObject` base payload, then writes one unowned
   * `IEffectManager*` pointer lane and one trailing integer lane.
   */
  void IEffect::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef nullOwner{};
    archive->Write(gpg::RTypeOf<moho::CScriptObject>(), static_cast<const moho::CScriptObject*>(this), nullOwner);

    moho::IEffectManager* manager = GetManager();
    (void)SerializeIEffectManagerPointer(&manager, archive);

    archive->WriteInt(mScriptObjectToken);
  }
} // namespace moho

namespace moho
{
  struct IEffectSerializer : gpg::SerSaveLoadHelper<IEffect>
  {};
} // namespace moho

namespace
{
  moho::IEffectSerializer gIEffectSerializer;
} // namespace
