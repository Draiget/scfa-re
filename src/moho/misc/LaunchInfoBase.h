// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "scfa/core/utils/SharedPtrUtils.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/containers/BVIntSet.h"
#include "moho/sim/SSTICommandSource.h"

namespace scfa
{
  class ReadArchive;
} // namespace scfa

namespace moho
{
  class RRuleGameRules;
  struct CWldProps;
  struct SSessionSaveData;
  class STIMap;

  struct SLaunchCommandSources
  {
    fa::vector<SSTICommandSource> mSrcs; // +0x00
    std::int32_t v4 = 0;                 // +0x10
    std::int32_t mOriginalSource = -1;   // +0x14
  };

  SCFA_LAYOUT_ASSERT(sizeof(SLaunchCommandSources) == 0x18, "SLaunchCommandSources size must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(SLaunchCommandSources, mSrcs) == 0x00,
    "SLaunchCommandSources::mSrcs offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SLaunchCommandSources, v4) == 0x10, "SLaunchCommandSources::v4 offset must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(SLaunchCommandSources, mOriginalSource) == 0x14,
    "SLaunchCommandSources::mOriginalSource offset must be 0x14"
  );

  struct ArmyLaunchInfo
  {
    /**
     * Nothing: the army's launch info is rebuilt at load, not archived.
     * `scfa::SerSaveLoadHelper<ArmyLaunchInfo>::Deserialize` and `Serialize` are a bare `ret`.
     */
    void MemberDeserialize(
      scfa::ReadArchive*
    )
    {}
    void MemberSerialize(
      scfa::WriteArchive*
    ) const
    {}

    static scfa::RType* sType;

    /**
     * Initializes the embedded unit-source bitset lane to the empty runtime
     * state expected by `ArmyLaunchInfo` callers.
     */
    ArmyLaunchInfo();

    BVIntSet mUnitSources; // +0x00
  };

  SCFA_LAYOUT_ASSERT(sizeof(ArmyLaunchInfo) == 0x20, "ArmyLaunchInfo size must be 0x20");
  SCFA_LAYOUT_ASSERT(
    offsetof(ArmyLaunchInfo, mUnitSources) == 0x00,
    "ArmyLaunchInfo::mUnitSources offset must be 0x00"
  );

  class LaunchInfoNew;
  class LaunchInfoLoad;

  class LaunchInfoBase
  {
  public:
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive);

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;

    LaunchInfoBase();

    virtual ~LaunchInfoBase();

    [[nodiscard]] virtual LaunchInfoNew* GetNew();

    [[nodiscard]] virtual LaunchInfoLoad* GetLoad();

    virtual void Create(std::shared_ptr<void>& outCreated) = 0;

    [[nodiscard]] static scfa::RType* StaticGetClass();

  public:
    RRuleGameRules* mGameRules;                 // +0x04
    STIMap* mMap;                               // +0x08
    fa::string mGameMods;                       // +0x0C
    fa::string mScenarioInfo;                   // +0x28
    fa::vector<ArmyLaunchInfo> mArmyLaunchInfo; // +0x44
    SLaunchCommandSources mCommandSources;      // +0x54
    fa::string mLanguage;                       // +0x6C
    bool mCheatsEnabled;                        // +0x88
    std::uint8_t pad_89[3];                     // +0x89
  };

  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoBase, mGameRules) == 0x04, "LaunchInfoBase::mGameRules offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoBase, mMap) == 0x08, "LaunchInfoBase::mMap offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoBase, mGameMods) == 0x0C, "LaunchInfoBase::mGameMods offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoBase, mScenarioInfo) == 0x28,
    "LaunchInfoBase::mScenarioInfo offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoBase, mArmyLaunchInfo) == 0x44,
    "LaunchInfoBase::mArmyLaunchInfo offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoBase, mCommandSources) == 0x54,
    "LaunchInfoBase::mCommandSources offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoBase, mLanguage) == 0x6C, "LaunchInfoBase::mLanguage offset must be 0x6C");
  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoBase, mCheatsEnabled) == 0x88,
    "LaunchInfoBase::mCheatsEnabled offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(sizeof(LaunchInfoBase) == 0x8C, "LaunchInfoBase size must be 0x8C");

  class LaunchInfoNew final : public LaunchInfoBase
  {
  public:
    static scfa::RType* sType;

    LaunchInfoNew();

    ~LaunchInfoNew() override;

    [[nodiscard]] LaunchInfoNew* GetNew() override;

    void Create(std::shared_ptr<void>& outCreated) override;

    /**
     * Loads `LaunchInfoNew` lanes by deserializing `LaunchInfoBase`, then
     * string-vector payload and initialization seed.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves `LaunchInfoNew` lanes by serializing `LaunchInfoBase`, then
     * string-vector payload and initialization seed.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    // Borrowed from CWldMap; the session hands the loaded map's prop list
    // straight over and Sim::Setup walks it to spawn each entry.
    CWldProps* mProps;              // +0x8C
    fa::vector<fa::string> mStrVec; // +0x90
    std::int32_t mInitSeed;         // +0xA0
  };

  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoNew, mProps) == 0x8C, "LaunchInfoNew::mProps offset must be 0x8C");
  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoNew, mStrVec) == 0x90, "LaunchInfoNew::mStrVec offset must be 0x90");
  SCFA_LAYOUT_ASSERT(offsetof(LaunchInfoNew, mInitSeed) == 0xA0, "LaunchInfoNew::mInitSeed offset must be 0xA0");
  SCFA_LAYOUT_ASSERT(sizeof(LaunchInfoNew) == 0xA4, "LaunchInfoNew size must be 0xA4");

  class LaunchInfoLoad final : public LaunchInfoBase
  {
  public:
    LaunchInfoLoad();

    ~LaunchInfoLoad() override;

    [[nodiscard]] LaunchInfoLoad* GetLoad() override;

    void Create(std::shared_ptr<void>& outCreated) override;

  public:
    scfa::ReadArchive* mReadArchive;                        // +0x8C
    std::shared_ptr<SSessionSaveData> mLoadSessionData;     // +0x90
    std::shared_ptr<LaunchInfoBase> mSharedLaunchInfo;      // +0x98
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoLoad, mReadArchive) == 0x8C,
    "LaunchInfoLoad::mReadArchive offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoLoad, mLoadSessionData) == 0x90,
    "LaunchInfoLoad::mLoadSessionData offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(LaunchInfoLoad, mSharedLaunchInfo) == 0x98,
    "LaunchInfoLoad::mSharedLaunchInfo offset must be 0x98"
  );
  SCFA_LAYOUT_ASSERT(sizeof(LaunchInfoLoad) == 0xA0, "LaunchInfoLoad size must be 0xA0");

  class ArmyLaunchInfoTypeInfo final : public scfa::RType
  {
  public:
    ~ArmyLaunchInfoTypeInfo() override;

    /**
     * Returns the reflected RTTI name string for `ArmyLaunchInfo`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Initializes size/version lanes for `ArmyLaunchInfo` reflection metadata.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(ArmyLaunchInfoTypeInfo) == 0x64, "ArmyLaunchInfoTypeInfo size must be 0x64");

  class LaunchInfoNewTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Preregisters RTTI metadata for `LaunchInfoNew`.
     */
    LaunchInfoNewTypeInfo();

    ~LaunchInfoNewTypeInfo() override;

    /**
     * Returns the reflected RTTI name string for `LaunchInfoNew`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflected size/callback lanes and binds `LaunchInfoBase` as base type.
     */
    void Init() override;

    static void __stdcall AddBase_LaunchInfoBase(scfa::RType* typeInfo);

    static scfa::RRef NewRef();

    static scfa::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  SCFA_LAYOUT_ASSERT(sizeof(LaunchInfoNewTypeInfo) == 0x64, "LaunchInfoNewTypeInfo size must be 0x64");

  /**
   * `Deserialize`/`Serialize` already forward into
   * `LaunchInfoNew::MemberDeserialize`/`MemberSerialize`, matching the template
   * exactly.
   */
  struct LaunchInfoNewSerializer : scfa::SerSaveLoadHelper<LaunchInfoNew>
  {};

  /**
   * Constructs/preregisters RTTI metadata for `vector<ArmyLaunchInfo>`.
   */
  [[nodiscard]] scfa::RType* preregister_ArmyLaunchInfoVectorTypeStartup();

  void register_LaunchInfoNewTypeInfo();

  class LaunchInfoBaseTypeInfo final : public scfa::RType
  {
  public:
    ~LaunchInfoBaseTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(LaunchInfoBaseTypeInfo) == 0x64, "LaunchInfoBaseTypeInfo size must be 0x64");

  /**
   * Appends one `ArmyLaunchInfo` entry to the launch-info army-vector lane. The
   * entry is copied; the source value remains valid after the call.
   */
  void AppendArmyLaunchInfo(fa::vector<ArmyLaunchInfo>& armyLaunchInfo, const ArmyLaunchInfo& entry);

} // namespace moho

namespace scfa
{
  RRef* RRef_LaunchInfoBase(RRef* outRef, moho::LaunchInfoBase* value);
} // namespace scfa
