// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/IUnitWeakPtrReflection.h"

#include <cstddef>
#include <cstdint>
#include <new>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/FastVector.h"
#include "legacy/containers/Vector.h"
#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  class IUnitTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "IUnit";
    }

    void Init() override
    {
      size_ = sizeof(moho::IUnit);
      gpg::RType::Init();
      Finish();
    }
  };

  using WeakPtrIUnitType = moho::RWeakPtrType<moho::IUnit>;
  using FastVectorWeakPtrIUnitType = gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>;

  constexpr const char kReflectWeakPtrHeaderPath[] = "c:\\work\\rts\\main\\code\\src\\core/ReflectWeakPtr.h";

  [[nodiscard]] gpg::RType* CachedIUnitType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::IUnit));
      if (!cached) {
        cached = moho::preregister_IUnitTypeInfoStartup();
      }
    }
    return cached;
  }

  [[nodiscard]] gpg::RType* CachedWeakPtrIUnitType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::WeakPtr<moho::IUnit>));
      if (!cached) {
        cached = moho::preregister_WeakPtrIUnitTypeStartup();
      }
    }
    return cached;
  }

  [[nodiscard]] FastVectorWeakPtrIUnitType* AcquireFastVectorWeakPtrIUnitType()
  {
    static FastVectorWeakPtrIUnitType sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RRef MakeIUnitRefFromRawObject(
    void* rawObject
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedIUnitType();

    if (!rawObject) {
      return out;
    }

    auto* const iunit = static_cast<moho::IUnit*>(rawObject);
    gpg::RType* dynamicType = CachedIUnitType();
    try {
      dynamicType = gpg::LookupRType(typeid(*iunit));
    } catch (...) {
      dynamicType = CachedIUnitType();
    }

    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType->IsDerivedFrom(CachedIUnitType(), &baseOffset);
    GPG_ASSERT(isDerived);
    if (!isDerived) {
      out.mType = dynamicType;
      return out;
    }

    out.mObj = gpg::CompleteObject(rawObject, baseOffset);
    out.mType = dynamicType;
    return out;
  }

  [[nodiscard]] gpg::RRef MakeIUnitRefFromWeakPtr(
    const moho::WeakPtr<moho::IUnit>& weak
  )
  {
    return MakeIUnitRefFromRawObject(weak.GetObjectPtr());
  }

  struct BoundThiscallInvoker
  {
    using InvokeFn = int(__thiscall*)(void* boundObject);

    InvokeFn invoke;   // +0x00
    void* boundObject; // +0x04
  };
  SCFA_LAYOUT_ASSERT(sizeof(BoundThiscallInvoker) == 0x08, "BoundThiscallInvoker size must be 0x08");

  /**
   * Loads tracked pointer payload and assigns the weak pointer from the upcast IUnit object.
   */
  void LoadWeakPtrIUnit(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<moho::WeakPtr<moho::IUnit>*>(objectPtr);
    GPG_ASSERT(weak != nullptr);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, owner);
    if (!tracked.object) {
      weak->ResetFromObject(nullptr);
      return;
    }

    gpg::RRef trackedRef{};
    trackedRef.mObj = tracked.object;
    trackedRef.mType = tracked.type;

    const gpg::RRef upcast = gpg::REF_UpcastPtr(trackedRef, CachedIUnitType());
    if (!upcast.mObj) {
      const char* const expected = CachedIUnitType()->GetName();
      const char* const actual = trackedRef.GetTypeName();
      const fa::string msg = gpg::STR_Printf(
        "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
        "instead",
        expected ? expected : "IUnit",
        actual ? actual : "unknown"
      );
      throw std::runtime_error(msg.c_str());
    }

    weak->ResetFromObject(static_cast<moho::IUnit*>(upcast.mObj));
  }

  /**
   * Converts the weak pointer payload into `RRef` and writes it as an unowned raw pointer.
   */
  void SaveWeakPtrIUnit(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<moho::WeakPtr<moho::IUnit>*>(objectPtr);
    GPG_ASSERT(weak != nullptr);

    const gpg::RRef objectRef = MakeIUnitRefFromWeakPtr(*weak);
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
  }

  /**
   * Reads the element count, resizes the `fastvector<WeakPtr<IUnit>>` to it with empty weak pointers (`resize`), then
   * reads every element through the archive as a `WeakPtr<IUnit>` owned by `ownerRef` (`ReadArchive::Read`).
   */
  void LoadFastVectorWeakPtrIUnit(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto& weakUnits = *static_cast<gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);
    weakUnits.resize(count, moho::WeakPtr<moho::IUnit>{});
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(CachedWeakPtrIUnitType(), &weakUnits[i], *ownerRef);
    }
  }

  /**
   * Writes the element count, then every element through the archive
   * (`WriteArchive::Write`) owned by `ownerRef`.
   */
  void SaveFastVectorWeakPtrIUnit(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    const auto& weakUnits =
      *reinterpret_cast<const gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>*>(objectPtr);

    const unsigned int count = static_cast<unsigned int>(weakUnits.Size());
    archive->WriteUInt(count);
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(CachedWeakPtrIUnitType(), &weakUnits[i], *ownerRef);
    }
  }

} // namespace

/**
 * Builds lexical type name `"WeakPtr<%s>"` once from the reflected IUnit
 * pointee type and returns it.
 */
const char* moho::RWeakPtrType<moho::IUnit>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("WeakPtr<%s>", CachedIUnitType()->GetName());
  return sName.c_str();
}

/**
 * Returns `"NULL"` for empty weak pointers, otherwise wraps pointee lexical
 * text inside square brackets.
 */
fa::string moho::RWeakPtrType<moho::IUnit>::GetLexical(
  const gpg::RRef& ref
) const
{
  auto* const weak = static_cast<const moho::WeakPtr<moho::IUnit>*>(ref.mObj);
  if (!weak || !weak->HasValue()) {
    return fa::string("NULL");
  }

  const gpg::RRef pointee = MakeIUnitRefFromWeakPtr(*weak);
  if (!pointee.mObj) {
    return fa::string("NULL");
  }

  const fa::string inner = pointee.GetLexical();
  return gpg::STR_Printf("[%s]", inner.c_str());
}

const gpg::RIndexed* moho::RWeakPtrType<moho::IUnit>::IsIndexed() const
{
  return this;
}

const gpg::RIndexed* moho::RWeakPtrType<moho::IUnit>::IsPointer() const
{
  return this;
}

void moho::RWeakPtrType<moho::IUnit>::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::WeakPtr<moho::IUnit>) == 0x08, "moho::WeakPtr<moho::IUnit> is 0x08 bytes on x86");
  size_ = sizeof(moho::WeakPtr<moho::IUnit>);
  version_ = 1;
  serLoadFunc_ = &LoadWeakPtrIUnit;
  serSaveFunc_ = &SaveWeakPtrIUnit;
}

/**
 * Asserts `index == 0` and returns the pointed `IUnit` as a reflected `RRef`.
 */
gpg::RRef moho::RWeakPtrType<moho::IUnit>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  if (ind != 0) {
    gpg::HandleAssertFailure("index == 0", 64, kReflectWeakPtrHeaderPath);
  }

  auto* const weak = static_cast<moho::WeakPtr<moho::IUnit>*>(obj);
  return MakeIUnitRefFromWeakPtr(*weak);
}

size_t moho::RWeakPtrType<moho::IUnit>::GetCount(
  void* obj
) const
{
  auto* const weak = static_cast<moho::WeakPtr<moho::IUnit>*>(obj);
  if (!weak) {
    return 0;
  }
  return weak->HasValue() ? 1u : 0u;
}

gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::~RFastVectorType() = default;

/**
 * Builds lexical type name `"fastvector<%s>"` once from the reflected
 * `WeakPtr<IUnit>` element type and returns it.
 */
const char* gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("fastvector<%s>", CachedWeakPtrIUnitType()->GetName());
  return sName.c_str();
}

/**
 * Formats vector lexical text and appends the runtime weak-pointer element count.
 */
fa::string gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  const int count = static_cast<int>(GetCount(ref.mObj));
  return gpg::STR_Printf("%s, size=%d", base.c_str(), count);
}

const gpg::RIndexed* gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>) == 0x10,
    "gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorWeakPtrIUnit;
  serSaveFunc_ = &SaveFastVectorWeakPtrIUnit;
}

gpg::RRef gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto* const weakUnits = static_cast<gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>*>(obj);
  GPG_ASSERT(weakUnits != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));

  if (!weakUnits || ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj)) {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedIUnitType();
    return out;
  }

  return MakeIUnitRefFromWeakPtr((*weakUnits)[ind]);
}

size_t gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::GetCount(
  void* obj
) const
{
  if (!obj) {
    return 0u;
  }
  return static_cast<const gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>*>(obj)->Size();
}

/**
 * Resizes the reflected `fastvector<WeakPtr<IUnit>>` to `count`, filling with
 * an empty `WeakPtr<IUnit>` built on the stack and released after the `resize`.
 */
void gpg::RFastVectorType<moho::WeakPtr<moho::IUnit>>::SetCount(
  void* obj,
  const int count
) const
{
  static_cast<gpg::core::FastVectorInline<moho::WeakPtr<moho::IUnit>>*>(obj)->resize(
    static_cast<std::size_t>(count), moho::WeakPtr<moho::IUnit>{}
  );
}

/**
 * Constructs/preregisters RTTI metadata for `IUnit`.
 */
gpg::RType* moho::preregister_IUnitTypeInfoStartup()
{
  static IUnitTypeInfo sInstance;
  gpg::PreRegisterRType(typeid(moho::IUnit), &sInstance);
  return &sInstance;
}

/**
 * Constructs/preregisters RTTI metadata for `WeakPtr<IUnit>`.
 */
gpg::RType* moho::preregister_WeakPtrIUnitTypeStartup()
{
  static WeakPtrIUnitType sInstance;
  gpg::PreRegisterRType(typeid(moho::WeakPtr<moho::IUnit>), &sInstance);
  return &sInstance;
}

/**
 * Constructs/preregisters RTTI metadata for
 * `gpg::fastvector<moho::WeakPtr<moho::IUnit>>`.
 */
gpg::RType* gpg::preregister_FastVectorWeakPtrIUnitTypeStartup()
{
  auto* const typeInfo = AcquireFastVectorWeakPtrIUnitType();
  gpg::PreRegisterRType(typeid(gpg::fastvector<moho::WeakPtr<moho::IUnit>>), typeInfo);
  return typeInfo;
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_IUnitTypeInfoStartup_b5549d,
  moho::preregister_IUnitTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  preregister_WeakPtrIUnitTypeStartup_b5549d,
  moho::preregister_WeakPtrIUnitTypeStartup
)
GPG_PREREGISTER_INIT(
  preregister_FastVectorWeakPtrIUnitTypeStartup_b5549d,
  gpg::preregister_FastVectorWeakPtrIUnitTypeStartup
)
