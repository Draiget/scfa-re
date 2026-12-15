// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "legacy/containers/Vector.h"
#include "moho/sim/SConditionTriggerTypes.h"

#include <cstdlib>
#include <cstdint>
#include <list>
#include <map>
#include <new>
#include <string>
#include <typeinfo>

#include <memory>
#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/RListType.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/utils/SharedPtrUtils.h"
#include "moho/misc/Stats.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/sim/CArmyStats.h"
#include "gpg/core/reflection/RSharedPointerType.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "legacy/thread/Mutex.h"

namespace
{
  class ETriggerOperatorTypeInfo final : public gpg::REnumType
  {
  public:
    ETriggerOperatorTypeInfo()
      : gpg::REnumType()
    {
      gpg::PreRegisterRType(typeid(moho::ETriggerOperator), this);
    }

    ~ETriggerOperatorTypeInfo() override = default;

    [[nodiscard]] const char* GetName() const override
    {
      return "ETriggerOperator";
    }

    void Init() override
    {
      size_ = sizeof(moho::ETriggerOperator);
      gpg::RType::Init();
      AddEnums();
      Finish();
    }

    void AddEnums()
    {
      mPrefix = "TRIGGER_";
      AddEnum(StripPrefix("TRIGGER_GreaterThan"), moho::TRIGGER_GreaterThan);
      AddEnum(StripPrefix("TRIGGER_GreaterThanOrEqual"), moho::TRIGGER_GreaterThanOrEqual);
      AddEnum(StripPrefix("TRIGGER_LessThan"), moho::TRIGGER_LessThan);
      AddEnum(StripPrefix("TRIGGER_LessThanOrEqual"), moho::TRIGGER_LessThanOrEqual);
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(ETriggerOperatorTypeInfo) == 0x78, "ETriggerOperatorTypeInfo size must be 0x78");

  class SConditionTypeInfo final : public gpg::RType
  {
  public:
    SConditionTypeInfo()
      : gpg::RType()
    {
      gpg::PreRegisterRType(typeid(moho::SCondition), this);
    }

    ~SConditionTypeInfo() override = default;

    [[nodiscard]] const char* GetName() const override
    {
      return "SCondition";
    }

    void Init() override
    {
      size_ = sizeof(moho::SCondition);
      gpg::RType::Init();
      Finish();
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(SConditionTypeInfo) == 0x64, "SConditionTypeInfo size must be 0x64");

  [[nodiscard]] gpg::RRef MakeSTriggerRef(
    moho::STrigger* const trigger
  )
  {
    gpg::RRef out{};
    out.mObj = trigger;
    out.mType = moho::STrigger::StaticGetClass();
    return out;
  }

  class STriggerTypeInfo final : public gpg::RType
  {
  public:
    STriggerTypeInfo()
      : gpg::RType()
    {
      gpg::PreRegisterRType(typeid(moho::STrigger), this);
    }

    ~STriggerTypeInfo() override = default;

    [[nodiscard]] const char* GetName() const override
    {
      return "STrigger";
    }

    static gpg::RRef NewRef()
    {
      moho::STrigger* const object = new (std::nothrow) moho::STrigger();
      return MakeSTriggerRef(object);
    }

    static gpg::RRef CtrRef(
      void* const objectPtr
    )
    {
      auto* const object = static_cast<moho::STrigger*>(objectPtr);
      if (object) {
        new (object) moho::STrigger();
      }
      return MakeSTriggerRef(object);
    }

    static void Delete(
      void* const objectPtr
    )
    {
      auto* const object = static_cast<moho::STrigger*>(objectPtr);
      delete object;
    }

    static void Destruct(
      void* const objectPtr
    )
    {
      auto* const object = static_cast<moho::STrigger*>(objectPtr);
      if (object) {
        object->~STrigger();
      }
    }

    /**
     * Installs `STrigger` allocation/construct/delete/destruct callback slots
     * on one reflected type descriptor.
     */
    static gpg::RType* AssignSTriggerLifecycleCallbacks(
      gpg::RType* const typeInfo
    )
    {
      typeInfo->newRefFunc_ = &STriggerTypeInfo::NewRef;
      typeInfo->ctorRefFunc_ = &STriggerTypeInfo::CtrRef;
      typeInfo->deleteFunc_ = &STriggerTypeInfo::Delete;
      typeInfo->dtrFunc_ = &STriggerTypeInfo::Destruct;
      return typeInfo;
    }

    void Init() override
    {
      size_ = sizeof(moho::STrigger);
      (void)AssignSTriggerLifecycleCallbacks(this);
      gpg::RType::Init();
      Finish();
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(STriggerTypeInfo) == 0x64, "STriggerTypeInfo size must be 0x64");

#if defined(MOHO_ABI_MSVC8_COMPAT)
#endif

#if defined(MOHO_ABI_MSVC8_COMPAT)
#endif

  class RFastVectorSConditionTypeInfo final : public gpg::RType, public gpg::RIndexed
  {
  public:
    RFastVectorSConditionTypeInfo()
      : gpg::RType()
      , gpg::RIndexed()
    {
      gpg::PreRegisterRType(typeid(gpg::fastvector<moho::SCondition>), this);
    }

    ~RFastVectorSConditionTypeInfo() override = default;

    /**
     * Builds `fastvector<SCondition>` once and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName = gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::SCondition>()->GetName());
      return sName.c_str();
    }

    /**
     * Formats inherited lexical text and appends current fastvector size.
     */
    [[nodiscard]] fa::string GetLexical(
      const gpg::RRef& ref
    ) const override
    {
      const fa::string base = gpg::RType::GetLexical(ref);
      return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
    }

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override
    {
      return this;
    }

    /**
     * Inverse of `Serialize`: reads the element count through `ReadArchive::ReadUInt`, sizes the
     * `fastvector<SCondition>` lane to it with a default-constructed fill element.
     */
    static void Deserialize(
      gpg::ReadArchive* archive,
      void* const objectPtr,
      const int,
      gpg::RRef* const ownerRef
    )
    {
      auto& vec = *static_cast<gpg::fastvector_n<moho::SCondition, 2>*>(objectPtr);
      unsigned int count = 0;
      archive->ReadUInt(&count);

      const moho::SCondition fill{};
      vec.Resize(static_cast<std::size_t>(count), fill);

      const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
      for (unsigned int i = 0; i < count; ++i) {
        archive->Read(moho::SCondition::StaticGetClass(), &vec[i], owner);
      }
    }

    /**
     * Serializes one `fastvector<SCondition>` lane by writing element count and
     * then each `SCondition` payload through reflected write callbacks.
     */
    static void Serialize(
      gpg::WriteArchive* archive,
      void* const objectPtr,
      const int,
      gpg::RRef* const ownerRef
    )
    {
      auto& vec = *static_cast<gpg::fastvector_n<moho::SCondition, 2>*>(objectPtr);
      const unsigned int count = static_cast<unsigned int>(vec.size());
      archive->WriteUInt(count);

      const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
      for (unsigned int i = 0; i < count; ++i) {
        archive->Write(moho::SCondition::StaticGetClass(), &vec[i], owner);
      }
    }

    void Init() override
    {
      SCFA_LAYOUT_ASSERT(
        sizeof(gpg::core::FastVectorInline<moho::SCondition>) == 0x10,
        "gpg::core::FastVectorInline<moho::SCondition> is 0x10 bytes on x86"
      );
      size_ = sizeof(gpg::core::FastVectorInline<moho::SCondition>);
      version_ = 1;
      serLoadFunc_ = &RFastVectorSConditionTypeInfo::Deserialize;
      serSaveFunc_ = &RFastVectorSConditionTypeInfo::Serialize;
    }

    gpg::RRef SubscriptIndex(
      void* const obj,
      const int ind
    ) const override
    {
      gpg::RRef out{};
      out.mType = moho::SCondition::StaticGetClass();

      if (!obj || ind < 0) {
        return out;
      }

      auto& vec = *static_cast<gpg::fastvector_n<moho::SCondition, 2>*>(obj);
      if (vec.Data() == nullptr || static_cast<std::size_t>(ind) >= vec.size()) {
        return out;
      }

      out.mObj = &vec[static_cast<std::size_t>(ind)];
      return out;
    }

    size_t GetCount(
      void* const obj
    ) const override
    {
      if (!obj) {
        return 0u;
      }

      auto& vec = *static_cast<gpg::fastvector_n<moho::SCondition, 2>*>(obj);
      return vec.size();
    }

    /**
     * Resizes one reflected `fastvector<SCondition>` lane and value-initializes
     * appended elements.
     */
    void SetCount(
      void* const obj,
      const int count
    ) const override
    {
      if (!obj || count < 0) {
        return;
      }

      auto& vec = *static_cast<gpg::fastvector_n<moho::SCondition, 2>*>(obj);
      const moho::SCondition fill{};
      vec.Resize(static_cast<unsigned int>(count), fill);
    }
  };
  SCFA_LAYOUT_ASSERT(sizeof(RFastVectorSConditionTypeInfo) == 0x68, "RFastVectorSConditionTypeInfo size must be 0x68");

  using UnitBlueprintWeightMap = moho::ArmyBlueprintStatTree;
  SCFA_LAYOUT_ASSERT(sizeof(UnitBlueprintWeightMap) == 0x0C, "UnitBlueprintWeightMap size must be 0x0C");
  using StringToArmyStatItemMap = decltype(moho::CArmyStats::mNameIndex);
  SCFA_LAYOUT_ASSERT(sizeof(StringToArmyStatItemMap) == 0x0C, "StringToArmyStatItemMap size must be 0x0C");

  /**
   * Clears destination storage, then reads `count` serialized
   * `RUnitBlueprint* -> float` lanes from the archive.
   */
  void DeserializeUnitBlueprintWeightMap(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr || objectPtr == 0) {
      return;
    }

    auto* const destination = static_cast<UnitBlueprintWeightMap*>(objectPtr);
    unsigned int count = 0u;
    archive->ReadUInt(&count);
    destination->clear();

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int index = 0u; index < count; ++index) {
      moho::RUnitBlueprint* blueprint = nullptr;
      float value = 0.0f;
      archive->ReadPointer(&blueprint, &owner);
      archive->ReadFloat(&value);
      destination->insert(std::make_pair(blueprint, value));
    }
  }

  /**
   * Writes map size followed by each `RUnitBlueprint* -> float` pair in
   * map-order.
   */
  void SerializeUnitBlueprintWeightMap(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr) {
      return;
    }

    const auto* const source = static_cast<const UnitBlueprintWeightMap*>(objectPtr);
    const unsigned int count = source != nullptr ? static_cast<unsigned int>(source->size()) : 0u;
    archive->WriteUInt(count);
    if (source == nullptr) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (const auto& entry : *source) {
      archive->WritePointer(entry.first, gpg::TrackedPointerState::Unowned, owner);
      archive->WriteFloat(entry.second);
    }
  }

  /**
   * Clears destination storage, then reads `count` serialized `string -> CArmyStatItem*` lanes from the archive. Paired
   * with the save lane below, which the same `Init` installs as `serSaveFunc_`.
   */
  void DeserializeStringArmyStatItemMap(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr || objectPtr == 0) {
      return;
    }

    auto* const destination = static_cast<StringToArmyStatItemMap*>(objectPtr);
    unsigned int count = 0u;
    archive->ReadUInt(&count);
    destination->clear();

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int index = 0u; index < count; ++index) {
      fa::string key{};
      moho::CArmyStatItem* value = nullptr;
      archive->ReadString(&key);
      archive->ReadPointer(&value, &owner);
      destination->insert(std::make_pair(key, value));
    }
  }

  /**
   * Writes map size followed by each `string -> CArmyStatItem*` pair in
   * map-order.
   */
  void SerializeStringArmyStatItemMap(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr) {
      return;
    }

    const auto* const source = static_cast<const StringToArmyStatItemMap*>(objectPtr);
    const unsigned int count = source != nullptr ? static_cast<unsigned int>(source->size()) : 0u;
    archive->WriteUInt(count);
    if (source == nullptr) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (const auto& entry : *source) {
      archive->WriteString(const_cast<fa::string*>(&entry.first));

      gpg::RRef pointerRef{};
      gpg::RRef_CArmyStatItem(&pointerRef, entry.second);
      gpg::WriteRawPointer(archive, pointerRef, gpg::TrackedPointerState::Unowned, owner);
    }
  }

  /**
   * Locks one `Stats<CArmyStatItem>` lane, reads an owned root pointer from
   * archive, swaps it into `mItem`, and deletes the previous root.
   */
  void DeserializeStatsCArmyStatItemOwnedRootLane(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef*
  )
  {
    auto* const stats = static_cast<moho::Stats<moho::CArmyStatItem>*>(objectPtr);
    if (archive == nullptr || stats == nullptr) {
      return;
    }

    fa::mutex::scoped_lock lock(stats->mLock);
    moho::CArmyStatItem* loadedRoot = nullptr;
    const gpg::RRef owner{};
    archive->ReadPointerOwned(&loadedRoot, &owner);

    stats->mItem.reset(loadedRoot);
  }

  /**
   * Writes the root stat item as an owned pointer with no owner, under the stats lock: `RRef_CArmyStatItem`, then
   * `WriteRawPointer` with state 2. The lock is taken on `+0x08` itself; the load half above locks the same way.
   */
  void SerializeStatsCArmyStatItemOwnedRoot(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    auto* const stats = static_cast<moho::Stats<moho::CArmyStatItem>*>(objectPtr);
    fa::mutex::scoped_lock lock(stats->mLock);
    archive->WritePointer(stats->mItem.get(), gpg::TrackedPointerState::Owned, gpg::RRef{});
  }

  /**
   * Allocates one `Stats<CArmyStatItem>`, wraps it in typed `RRef`, and
   * publishes it as an unowned serializer construct result.
   */
  void ConstructStatsCArmyStatItemForSerializer(
    gpg::ReadArchive* const,
    const int,
    gpg::RRef* const,
    gpg::SerConstructResult* const constructResult
  )
  {
    auto* const stats = new (std::nothrow) moho::Stats<moho::CArmyStatItem>();
    if (constructResult == nullptr) {
      GPG_NONVIRTUAL_DESTROY(delete stats);
      return;
    }

    gpg::RRef statsRef{};
    statsRef = gpg::MakeRRef<moho::Stats<moho::CArmyStatItem>>(stats);
    constructResult->SetUnowned(statsRef, 0u);
  }

  /**
   * Destroys one `Stats<CArmyStatItem>` object and releases its storage when
   * the pointer is non-null.
   */
  void DeleteStatsCArmyStatItemOwnedObject(
    void* const object
  )
  {
    GPG_NONVIRTUAL_DESTROY(delete static_cast<moho::Stats<moho::CArmyStatItem>*>(object));
  }

  class RMapUnitBlueprintFloatTypeInfo final : public gpg::RType
  {
  public:
    RMapUnitBlueprintFloatTypeInfo()
      : gpg::RType()
    {
      gpg::PreRegisterRType(typeid(UnitBlueprintWeightMap), this);
    }

    ~RMapUnitBlueprintFloatTypeInfo() override = default;

    /**
     * Builds `map<RUnitBlueprint*,float>` once from the key/value RTTI names
     * and returns it. The key is `RUnitBlueprint::GetPointerType()`.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName = gpg::STR_Printf(
        "map<%s,%s>", moho::RUnitBlueprint::GetPointerType()->GetName(), gpg::LookupRType(typeid(float))->GetName()
      );
      return sName.c_str();
    }

    /**
     * Formats inherited lexical text and appends current map element count.
     */
    [[nodiscard]] fa::string GetLexical(
      const gpg::RRef& ref
    ) const override
    {
      const fa::string base = gpg::RType::GetLexical(ref);
      const auto* const map = static_cast<const UnitBlueprintWeightMap*>(ref.mObj);
      const int size = map ? static_cast<int>(map->size()) : 0;
      return gpg::STR_Printf("%s, size=%d", base.c_str(), size);
    }

    /**
     * Sets reflected map storage size/version lanes.
     */
    void Init() override
    {
      size_ = sizeof(UnitBlueprintWeightMap);
      version_ = 1;
      serLoadFunc_ = &DeserializeUnitBlueprintWeightMap;
      serSaveFunc_ = &SerializeUnitBlueprintWeightMap;
    }
  };

  class StatsCArmyStatItemTypeInfo final : public gpg::RType
  {
  public:
    StatsCArmyStatItemTypeInfo()
      : gpg::RType()
    {
      gpg::PreRegisterRType(typeid(moho::Stats<moho::CArmyStatItem>), this);
    }

    ~StatsCArmyStatItemTypeInfo() override = default;

    /**
     * Builds `Stats<CArmyStatItem>` once and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName = gpg::STR_Printf("Stats<%s>", moho::CArmyStatItem::StaticGetClass()->GetName());
      return sName.c_str();
    }

    void Init() override
    {
      size_ = sizeof(moho::Stats<moho::CArmyStatItem>);
      version_ = 1;
      serLoadFunc_ = &DeserializeStatsCArmyStatItemOwnedRootLane;
      serSaveFunc_ = &SerializeStatsCArmyStatItemOwnedRoot;
      serConstructFunc_ = &ConstructStatsCArmyStatItemForSerializer;
      deleteFunc_ = &DeleteStatsCArmyStatItemOwnedObject;
    }
  };

  class RMapStringArmyStatItemPtrTypeInfo final : public gpg::RType
  {
  public:
    RMapStringArmyStatItemPtrTypeInfo()
      : gpg::RType()
    {
      gpg::PreRegisterRType(typeid(StringToArmyStatItemMap), this);
    }

    ~RMapStringArmyStatItemPtrTypeInfo() override = default;

    /**
     * Builds `map<std::string,CArmyStatItem*>` once from the key/value RTTI names and returns it. The key is the engine
     * ABI string type (see RMapStringFloatTypeInfo.cpp); the value is `CArmyStatItem::GetPointerType()`.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName = gpg::STR_Printf(
        "map<%s,%s>", gpg::LookupRType(typeid(fa::string))->GetName(), moho::CArmyStatItem::GetPointerType()->GetName()
      );
      return sName.c_str();
    }

    /**
     * Formats inherited lexical text and appends current map element count.
     */
    [[nodiscard]] fa::string GetLexical(
      const gpg::RRef& ref
    ) const override
    {
      const fa::string base = gpg::RType::GetLexical(ref);
      const auto* const map = static_cast<const StringToArmyStatItemMap*>(ref.mObj);
      const int size = map ? static_cast<int>(map->size()) : 0;
      return gpg::STR_Printf("%s, size=%d", base.c_str(), size);
    }

    /**
     * Sets reflected map storage size/version lanes.
     */
    void Init() override
    {
      size_ = sizeof(StringToArmyStatItemMap);
      version_ = 1;
      serLoadFunc_ = &DeserializeStringArmyStatItemMap;
      serSaveFunc_ = &SerializeStringArmyStatItemMap;
    }
  };

  ETriggerOperatorTypeInfo gETriggerOperatorTypeInfo;

  /**
   * Confirmed via raw asm: default-constructs `gpg::SerHelperBase`, installs the
   * `PrimitiveSerHelper<ETriggerOperator,int>` vtable -- modeled by the template's own real destructor, no explicit
   * `atexit` call needed.
   *
   * It is a vtable-slot-0 target shared by both the real `PrimitiveSerHelper<ETriggerOperator,int>` vtable and a dead,
   * zero-writer `SerSaveLoadHelper<ETriggerOperator>` sibling vtable, same shared-body pattern documented on
   * `PrimitiveSerHelper` for ESquadClass/EThreatType/EScrollType.
   *
   * They are not competitors; both belong to this one self-registering `PrimitiveSerHelper<ETriggerOperator,int>`
   * instantiation, and neither is a dead/unreachable duplicate of the other.
   *
   * Ground-truth asm contains no `LookupRType` call, no `typeid` push, and no direct field store at all: it is the
   * standard `SerHelperBase`-derived ctor shape (base-ctor call, callback fields, vtable install, `atexit`) used by
   * every other confirmed `PrimitiveSerHelper<T,int>` instantiation in this codebase -- the "fabricated eager register
   * free-function" anti-pattern the `PrimitiveSerHelper` class comment (Reflection.h) already warns about. Both are
   * replaced by this self-registering template instantiation, the actual live wiring.
   */
  gpg::PrimitiveSerHelper<moho::ETriggerOperator, int> gETriggerOperatorPrimitiveSerializer;

  SConditionTypeInfo gSConditionTypeInfo;
  STriggerTypeInfo gSTriggerTypeInfo;

  RFastVectorSConditionTypeInfo gFastVectorSConditionTypeInfo;
  gpg::RSharedPointerType<moho::STrigger> gSharedPointerSTriggerTypeInfo;
  /**
   * `gpg::RListType<boost::shared_ptr<moho::STrigger>>` (the trigger lists):
   */
  gpg::RListType<std::shared_ptr<moho::STrigger>> gListSharedPtrSTriggerTypeInfo;
  RMapUnitBlueprintFloatTypeInfo gMapUnitBlueprintFloatTypeInfo;
  StatsCArmyStatItemTypeInfo gStatsCArmyStatItemTypeInfo;
  RMapStringArmyStatItemPtrTypeInfo gMapStringArmyStatItemPtrTypeInfo;

  std::string gDesktopPath;

  [[nodiscard]] gpg::RType* GetFastVectorSConditionTypeInfo()
  {
    return &gFastVectorSConditionTypeInfo;
  }

  [[nodiscard]] gpg::RType* GetSharedPtrSTriggerTypeInfo()
  {
    return &gSharedPointerSTriggerTypeInfo;
  }

  [[nodiscard]] gpg::RType* GetMapUnitBlueprintFloatTypeInfo()
  {
    return &gMapUnitBlueprintFloatTypeInfo;
  }

  [[nodiscard]] gpg::RType* GetStatsCArmyStatItemTypeInfo()
  {
    return &gStatsCArmyStatItemTypeInfo;
  }

  [[nodiscard]] gpg::RType* GetMapStringArmyStatItemPtrTypeInfo()
  {
    return &gMapStringArmyStatItemPtrTypeInfo;
  }

} // namespace

namespace moho
{
  void register_ETriggerOperatorTypeInfo()
  {
    (void)gETriggerOperatorTypeInfo;
  }

  /** Forces the self-registering `gpg::PrimitiveSerHelper<ETriggerOperator, int>` global to link in. */
  void register_ETriggerOperatorPrimitiveSerializer()
  {
    (void)gETriggerOperatorPrimitiveSerializer;
  }

  void register_SConditionTypeInfo()
  {
    (void)gSConditionTypeInfo;
  }

  void register_STriggerTypeInfo()
  {
    (void)gSTriggerTypeInfo;
  }

  void register_desktop_path_string()
  {
    gDesktopPath.clear();
  }

  void register_fastvector_SCondition_type()
  {
    (void)GetFastVectorSConditionTypeInfo();
  }

  void register_shared_ptr_STrigger_type()
  {
    (void)GetSharedPtrSTriggerTypeInfo();
  }

  void register_map_RUnitBlueprintFloat_type()
  {
    (void)GetMapUnitBlueprintFloatTypeInfo();
  }

  void register_stats_CArmyStatItem_type()
  {
    (void)GetStatsCArmyStatItemTypeInfo();
  }

  void register_map_StringCArmyStatItemPtr_type()
  {
    (void)GetMapStringArmyStatItemPtrTypeInfo();
  }
} // namespace moho

namespace
{
  struct SConditionTriggerBootstrap
  {
    SConditionTriggerBootstrap()
    {
      moho::register_ETriggerOperatorTypeInfo();
      moho::register_ETriggerOperatorPrimitiveSerializer();
      moho::register_SConditionTypeInfo();
      moho::register_STriggerTypeInfo();
      moho::register_desktop_path_string();
      moho::register_fastvector_SCondition_type();
      moho::register_shared_ptr_STrigger_type();
      moho::register_map_RUnitBlueprintFloat_type();
      moho::register_stats_CArmyStatItem_type();
      moho::register_map_StringCArmyStatItemPtr_type();
    }
  };

  SConditionTriggerBootstrap gSConditionTriggerBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_ETriggerOperatorTypeInfo_61eef0,
  moho::register_ETriggerOperatorTypeInfo
)
GPG_PREREGISTER_INIT(
  register_SConditionTypeInfo_61eef0,
  moho::register_SConditionTypeInfo
)
GPG_PREREGISTER_INIT(
  register_STriggerTypeInfo_61eef0,
  moho::register_STriggerTypeInfo
)
