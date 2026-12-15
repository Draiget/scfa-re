// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/SSTIUnitConstantDataSerializer.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/SharedPtrUtils.h"
#include "gpg/core/utils/Global.h"
#include "moho/misc/Stats.h"
#include "moho/unit/core/Unit.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  class SSTIUnitConstantDataTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "SSTIUnitConstantData";
    }

    /**
     * Sets the native object size and archive version 1, then finishes the descriptor.
     */
    void Init() override
    {
      size_ = sizeof(moho::SSTIUnitConstantData);
      gpg::RType::Init();
      Version(1);
      Finish();
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(SSTIUnitConstantDataTypeInfo) == 0x64, "SSTIUnitConstantDataTypeInfo size must be 0x64");

  [[nodiscard]] gpg::RRef NullOwnerRef() noexcept
  {
    return gpg::RRef{};
  }

  [[nodiscard]] gpg::RRef MakeStatsStatItemRef(
    moho::Stats<moho::StatItem>* const value
  )
  {
    return gpg::RRef(value, gpg::RTypeOf<moho::Stats<moho::StatItem>>());
  }

} // namespace

namespace moho
{
  gpg::RType* SSTIUnitConstantData::sType = nullptr;

  /**
   * Constructs/preregisters RTTI metadata for `SSTIUnitConstantData`.
   */
  gpg::RType* preregister_SSTIUnitConstantDataTypeInfo()
  {
    static SSTIUnitConstantDataTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(SSTIUnitConstantData), &typeInfo);
    SSTIUnitConstantData::sType = &typeInfo;
    return &typeInfo;
  }

  /**
   * Initializes one unit constant-data payload and seeds a default
   * `Stats<StatItem>` shared root.
   */
  SSTIUnitConstantData::SSTIUnitConstantData()
    : mBuildStateTag(0u)
    , pad_01{0u, 0u, 0u}
    , mStatsRoot()
    , mFake(0u)
    , pad_0D{0u, 0u, 0u}
  {
    auto* const allocation =
      static_cast<moho::Stats<moho::StatItem>*>(::operator new(sizeof(moho::Stats<moho::StatItem>), std::nothrow));
    moho::Stats<moho::StatItem>* statsRoot = nullptr;
    if (allocation != nullptr) {
      statsRoot = new (allocation) moho::Stats<moho::StatItem>();
    }

    // `delete` of the exact type, written here so the non-virtual-destructor warning is silenced where the delete is.
    mStatsRoot.reset(statsRoot, [](moho::Stats<moho::StatItem>* const root) {
      GPG_NONVIRTUAL_DESTROY(delete root);
    });
  }

  /**
   * Loads build-state tag, stats root shared-pointer lane, and fake flag from
   * archive payload.
   */
  void SSTIUnitConstantData::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int version
  )
  {
    if (version < 1) {
      throw gpg::SerializationError("unsupported version.");
    }

    bool buildStateTag = false;
    archive->ReadBool(&buildStateTag);
    mBuildStateTag = static_cast<std::uint8_t>(buildStateTag ? 1u : 0u);

    const gpg::RRef ownerRef = NullOwnerRef();
    archive->ReadPointerShared(&mStatsRoot, &ownerRef);

    bool fake = false;
    archive->ReadBool(&fake);
    mFake = static_cast<std::uint8_t>(fake ? 1u : 0u);
  }

  /**
   * Saves build-state tag, stats root shared-pointer lane, and fake flag to
   * archive payload.
   */
  void SSTIUnitConstantData::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int version
  ) const
  {
    if (version < 1) {
      throw gpg::SerializationError("unsupported version.");
    }

    archive->WriteBool(mBuildStateTag != 0u);
    gpg::WriteRawPointer(
      archive, MakeStatsStatItemRef(mStatsRoot.get()), gpg::TrackedPointerState::Shared, NullOwnerRef()
    );
    archive->WriteBool(mFake != 0u);
  }

} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SSTIUnitConstantDataTypeInfo_f5d847,
  moho::preregister_SSTIUnitConstantDataTypeInfo
)

namespace moho
{
  struct SSTIUnitConstantDataSerializer : gpg::SerSaveLoadHelper<SSTIUnitConstantData>
  {};
} // namespace moho

namespace
{
  moho::SSTIUnitConstantDataSerializer gSSTIUnitConstantDataSerializer;
} // namespace
