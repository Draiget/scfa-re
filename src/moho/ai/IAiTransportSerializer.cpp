// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiTransport.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

} // namespace

namespace moho
{
  /**
   * Loads the `Broadcaster<EAiTransportEvent>` base.
   */
  void IAiTransport::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->Read(
      gpg::RTypeOf<moho::Broadcaster<moho::EAiTransportEvent>>(),
      static_cast<Broadcaster<EAiTransportEvent>*>(this),
      gpg::RRef{}
    );
  }

  /**
   * Saves the `Broadcaster<EAiTransportEvent>` base.
   */
  void IAiTransport::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->Write(
      gpg::RTypeOf<moho::Broadcaster<moho::EAiTransportEvent>>(),
      static_cast<const Broadcaster<EAiTransportEvent>*>(this),
      gpg::RRef{}
    );
  }
} // namespace moho

namespace moho
{
  struct IAiTransportSerializer : gpg::SerSaveLoadHelper<IAiTransport>
  {};
} // namespace moho

namespace
{
  moho::IAiTransportSerializer gIAiTransportSerializer;
} // namespace
