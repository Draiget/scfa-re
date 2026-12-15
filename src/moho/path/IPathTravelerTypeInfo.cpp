// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/path/IPathTravelerTypeInfo.h"

#include <cstdlib>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/DList.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/Global.h"
#include "moho/path/IPathTraveler.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace gpg
{
  class RDListType_IPathTraveler : public RType
  {
  public:
    ~RDListType_IPathTraveler() override;

    /**
     * Returns the cached lexical label for the reflected
     * `DList<IPathTraveler,void>` lane.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Returns inherited lexical text for the reflected DList lane.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    /**
     * Initializes reflected size/version lanes and serializer callbacks for
     * one `DList<IPathTraveler,void>` payload.
     */
    void Init() override;

    /**
     * Reads unowned `IPathTraveler` pointers until null and links each
     * traveler node into the destination intrusive list.
     */
    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Serializes each intrusive-list traveler as an unowned raw-pointer lane,
     * then emits a trailing null traveler sentinel.
     */
    static void SerSave(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };
} // namespace gpg

namespace
{
  using PathTravelerList = gpg::DList<moho::IPathTraveler>;

} // namespace

gpg::RDListType_IPathTraveler::~RDListType_IPathTraveler() = default;

/**
 * Builds `DList<IPathTraveler,void>` once and returns it.
 */
const char* gpg::RDListType_IPathTraveler::GetName() const
{
  static const fa::string sName =
    gpg::STR_Printf("DList<%s,%s>", gpg::RTypeOf<moho::IPathTraveler>()->GetName(), gpg::RTypeOf<void>()->GetName());
  return sName.c_str();
}

/**
 * Returns inherited lexical text for the reflected DList lane.
 */
fa::string gpg::RDListType_IPathTraveler::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s", base.c_str());
}

/**
 * Initializes reflected size/version lanes and serializer callbacks for one
 * `DList<IPathTraveler,void>` payload.
 */
void gpg::RDListType_IPathTraveler::Init()
{
  size_ = sizeof(PathTravelerList);
  version_ = 1;
  serLoadFunc_ = &RDListType_IPathTraveler::SerLoad;
  serSaveFunc_ = &RDListType_IPathTraveler::SerSave;
}

/**
 * Reads unowned `IPathTraveler` pointers until null and links each traveler
 * node into the destination intrusive list.
 */
void gpg::RDListType_IPathTraveler::SerLoad(
  gpg::ReadArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const ownerRef
)
{
  auto* const listHead = static_cast<PathTravelerList*>(objectPtr);
  GPG_ASSERT(archive != nullptr);
  GPG_ASSERT(listHead != nullptr);
  if (!archive || !listHead) {
    return;
  }

  // Unlink, then link before the head -- a push_back, so the list comes back in
  // the order it was saved. The tree linked after the head, reversing it.
  moho::IPathTraveler* traveler = nullptr;
  archive->ReadPointer(&traveler, ownerRef);
  while (traveler != nullptr) {
    listHead->push_back(traveler);

    traveler = nullptr;
    archive->ReadPointer(&traveler, ownerRef);
  }
}

/**
 * Walks one intrusive `DList<IPathTraveler,void>` lane from head `mNext` to sentinel, writes each traveler as an
 * unowned raw pointer, then writes one trailing null pointer sentinel.
 */
void gpg::RDListType_IPathTraveler::SerSave(
  gpg::WriteArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const ownerRef
)
{
  auto* const listHead = static_cast<PathTravelerList*>(objectPtr);
  if (archive == nullptr || listHead == nullptr) {
    return;
  }

  const gpg::RRef owner = ownerRef != nullptr ? *ownerRef : gpg::RRef{};

  for (moho::IPathTraveler* const traveler : listHead->owners()) {
    archive->WritePointer<moho::IPathTraveler>(traveler, gpg::TrackedPointerState::Unowned, owner);
  }

  archive->WritePointer<moho::IPathTraveler>(nullptr, gpg::TrackedPointerState::Unowned, owner);
}

/**
 * Constructs/preregisters RTTI metadata for
 * `gpg::DList<moho::IPathTraveler,void>`.
 */
[[nodiscard]] gpg::RType* preregister_RDListType_IPathTraveler()
{
  static gpg::RDListType_IPathTraveler typeInfo;
  gpg::PreRegisterRType(typeid(gpg::DList<moho::IPathTraveler, void>), &typeInfo);
  return &typeInfo;
}

/**
 * Constructs/preregisters RTTI metadata for `moho::IPathTraveler`.
 */
[[nodiscard]] gpg::RType* preregister_IPathTravelerTypeInfo()
{
  static moho::IPathTravelerTypeInfo typeInfo;
  gpg::PreRegisterRType(typeid(moho::IPathTraveler), &typeInfo);
  return &typeInfo;
}

namespace moho
{
  IPathTravelerTypeInfo::~IPathTravelerTypeInfo() = default;

  const char* IPathTravelerTypeInfo::GetName() const
  {
    return "IPathTraveler";
  }

  void IPathTravelerTypeInfo::Init()
  {
    size_ = sizeof(IPathTraveler);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_RDListType_IPathTraveler_4b32d3,
  preregister_RDListType_IPathTraveler
)
GPG_PREREGISTER_INIT(
  preregister_IPathTravelerTypeInfo_4b32d3,
  preregister_IPathTravelerTypeInfo
)
