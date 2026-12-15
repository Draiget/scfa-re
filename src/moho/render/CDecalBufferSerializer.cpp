// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/CDecalBufferSerializer.h"

#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/render/CDecalBuffer.h"
#include "moho/render/CDecalHandle.h"
#include "moho/sim/IdPool.h"
#include "moho/sim/Sim.h"
#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  // Defined in gpg/core/containers/ArchiveSerialization.cpp; builds one reflected
  // reference for a `moho::Sim*` while preserving derived runtime type.
} // namespace gpg

namespace
{

} // namespace

namespace moho
{
  /**
   * Walks the intrusive `CDecalHandle` list (head node at +0xCB8, node link at +0x34 inside each handle) and writes
   * each live handle as an owned tracked pointer, matching the traversal used by `CreateHandle`/`DestroyHandle`.
   */
  void WriteDecalHandles(
    const CDecalBuffer* const buf,
    gpg::WriteArchive* const ar
  )
  {
    const auto* const listHead = static_cast<const CDecalHandleListNode*>(&buf->mHandleListHead);

    for (CDecalHandleListNode* node = buf->mHandleListHead.mNext; node != listHead; node = node->mNext) {
      CDecalHandle* const handle = (node != nullptr) ? CDecalHandle::FromListNode(node) : nullptr;

      ar->WritePointer<moho::CDecalHandle>(handle, gpg::TrackedPointerState::Owned, gpg::RRef{});
    }

    ar->WritePointer<moho::CDecalHandle*>(nullptr, gpg::TrackedPointerState::Owned, gpg::RRef{});
  }

  /**
   * Load body for one `CDecalBuffer`: reads the owning `Sim` (+0x00) as a tracked pointer, the `IdPool` sub-object
   * (+0x08) via reflection with a lazily-resolved `RType`, then the owned decal-handle list.
   */
  void CDecalBuffer::MemberDeserialize(
    gpg::ReadArchive* const ar
  )
  {
    const gpg::RRef simRef{};
    (void)ar->ReadPointer(&mSim, &simRef);

    ar->Read(gpg::RTypeOf<moho::IdPool>(), &mPool, gpg::RRef{});

    ReadDecalHandles(ar);
  }

  /**
   * Save body for one `CDecalBuffer`: writes the owning `Sim` (+0x00) as an unowned tracked pointer, the `IdPool`
   * sub-object (+0x08) via reflection with a lazily-resolved `RType`, then the owned decal-handle list.
   */
  void CDecalBuffer::MemberSerialize(
    gpg::WriteArchive* const ar
  ) const
  {
    ar->WritePointer<moho::Sim>(mSim, gpg::TrackedPointerState::Unowned, gpg::RRef{});

    ar->Write(gpg::RTypeOf<moho::IdPool>(), &mPool, gpg::RRef{});

    WriteDecalHandles(this, ar);
  }
} // namespace moho

namespace moho
{
  struct CDecalBufferSerializer : gpg::SerSaveLoadHelper<CDecalBuffer>
  {};
} // namespace moho

namespace
{
  moho::CDecalBufferSerializer gCDecalBufferSerializer;
} // namespace
