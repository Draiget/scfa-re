// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CWldSessionPrivate.h"

namespace
{
} // namespace

namespace moho
{
  gpg::RType* SSessionSaveData::sType = nullptr;

  MouseInfo::MouseInfo()
    : mHitValid(0u)
    , pad_01{0u, 0u, 0u}
    , mMouseWorldPos(0.0f, 0.0f, 0.0f)
    , mUnitHover()
    , mIsDragger(-1)
    , mMouseScreenPos(0.0f, 0.0f)
  {}

  /**
   * Copy-constructs cursor info and relinks weak hovered-unit ownership to this instance.
   */
  MouseInfo::MouseInfo(
    const MouseInfo& other
  )
    : mHitValid(other.mHitValid)
    , pad_01{0u, 0u, 0u}
    , mMouseWorldPos(other.mMouseWorldPos)
    , mUnitHover(other.mUnitHover)
    , mIsDragger(other.mIsDragger)
    , mMouseScreenPos(other.mMouseScreenPos)
  {}

  /** Unlinks this cursor info from the hovered-unit weak-owner chain. */
  MouseInfo::~MouseInfo() = default;

  /**
   * Assigns cursor info and updates hovered-unit weak-owner chain links.
   */
  MouseInfo& MouseInfo::operator=(
    const MouseInfo& other
  )
  {
    mHitValid = other.mHitValid;
    mMouseWorldPos = other.mMouseWorldPos;
    mUnitHover = other.mUnitHover;
    mIsDragger = other.mIsDragger;
    mMouseScreenPos = other.mMouseScreenPos;
    return *this;
  }

  UserEntity* MouseInfo::HoveredEntity() const noexcept
  {
    return mUnitHover.GetObjectPtr();
  }

  void MouseInfo::SetHoveredEntity(
    UserEntity* const entity
  ) noexcept
  {
    mUnitHover.ResetFromObject(entity);
  }

  /**
   * Copy-constructs command mode state, including both cursor snapshots.
   */
  CommandModeData::CommandModeData(
    const CommandModeData& other
  )
    : mMode(other.mMode)
    , mCommandCaps(other.mCommandCaps)
    , mBlueprint(other.mBlueprint)
    , mMouseDragStart(other.mMouseDragStart)
    , mMouseDragEnd(other.mMouseDragEnd)
    , mModifiers(other.mModifiers)
    , mIsDragged(other.mIsDragged)
    , mReserved5C(other.mReserved5C)
  {}

  /**
   * Initializes command mode from one cursor snapshot and one modifier lane: clears mode/caps/blueprint,
   * copy-constructs drag-start, resets drag-end, and sets both trailing sentinel lanes to `-1`.
   */
  CommandModeData::CommandModeData(
    const MouseInfo& mouseInfo,
    const int modifiers
  )
    : mMode(COMMOD_None)
    , mCommandCaps(RULEUCC_None)
    , mBlueprint(nullptr)
    , mMouseDragStart(mouseInfo)
    , mMouseDragEnd()
    , mModifiers(modifiers)
    , mIsDragged(-1)
    , mReserved5C(-1)
  {
    mMouseDragEnd.mHitValid = 0u;
    mMouseDragEnd.mMouseWorldPos = moho::math::Vector3f(0.0f, 0.0f, 0.0f);
    mMouseDragEnd.SetHoveredEntity(nullptr);
    mMouseDragEnd.mIsDragger = -1;
    mMouseDragEnd.mMouseScreenPos = moho::math::Vector2f(0.0f, 0.0f);
  }

  /**
   * Destroys command-mode cursor snapshots and unlinks both hovered-unit
   * weak-owner lanes.
   */
  CommandModeData::~CommandModeData() = default;

  /**
   * Assigns command mode state from another value and copies both cursor-info
   * lanes via `MouseInfo::operator=`.
   */
  CommandModeData& CommandModeData::operator=(
    const CommandModeData& other
  )
  {
    mMode = other.mMode;
    mCommandCaps = other.mCommandCaps;
    mBlueprint = other.mBlueprint;
    mMouseDragStart = other.mMouseDragStart;
    mMouseDragEnd = other.mMouseDragEnd;
    mModifiers = other.mModifiers;
    mIsDragged = other.mIsDragged;
    mReserved5C = other.mReserved5C;
    return *this;
  }
} // namespace moho

namespace gpg
{
  class RMultiMapType_EntId_string : public RType
  {
  public:
    ~RMultiMapType_EntId_string() override = default;

    /**
     * Sets multimap size/version metadata and binds load/save serializers for
     * `multimap<EntId,std::string>`.
     */
    void Init() override;

    /**
     * Returns the cached lexical label for the reflected
     * `multimap<EntId,std::string>` lane.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Formats inherited lexical text and appends current multimap element count.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
  };
} // namespace gpg

namespace
{
  gpg::RType* gEntIdStringMultiMapKeyType = nullptr;
  gpg::RType* gEntIdStringMultiMapValueType = nullptr;
  using EntIdStringMultiMap = moho::SSessionSaveNodeMap;

  [[nodiscard]] gpg::RType* ResolveEntIdTypeForMultiMapName()
  {
    if (gEntIdStringMultiMapKeyType == nullptr) {
      constexpr const char* kTypeNames[] = {
        "EntId",
        "Moho::EntId",
        "int",
        "signed int",
      };

      for (const char* const typeName : kTypeNames) {
        if (gpg::RType* const resolved = gpg::REF_FindTypeNamed(typeName); resolved != nullptr) {
          gEntIdStringMultiMapKeyType = resolved;
          break;
        }
      }

      if (gEntIdStringMultiMapKeyType == nullptr) {
        gEntIdStringMultiMapKeyType = gpg::LookupRType(typeid(std::int32_t));
      }
    }

    return gEntIdStringMultiMapKeyType;
  }

  [[nodiscard]] gpg::RType* ResolveStringTypeForMultiMapName()
  {
    if (gEntIdStringMultiMapValueType == nullptr) {
      constexpr const char* kTypeNames[] = {
        "std::string",
        "fa::string",
        "string",
      };

      for (const char* const typeName : kTypeNames) {
        if (gpg::RType* const resolved = gpg::REF_FindTypeNamed(typeName); resolved != nullptr) {
          gEntIdStringMultiMapValueType = resolved;
          break;
        }
      }

      if (gEntIdStringMultiMapValueType == nullptr) {
        gEntIdStringMultiMapValueType = gpg::LookupRType(typeid(fa::string));
      }
    }

    return gEntIdStringMultiMapValueType;
  }

  [[nodiscard]] gpg::RType* ResolveEntIdArchiveType()
  {
    gpg::RType* const resolved = ResolveEntIdTypeForMultiMapName();
    if (resolved != nullptr) {
      return resolved;
    }
    return gpg::LookupRType(typeid(moho::EntId));
  }

  /**
   * Clears destination multimap storage and then loads serialized
   * `(EntId, string)` pairs in archive order.
   */
  void DeserializeEntIdStringMultiMap(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr || objectPtr == 0) {
      return;
    }

    auto* const destination = static_cast<EntIdStringMultiMap*>(objectPtr);
    unsigned int count = 0u;
    archive->ReadUInt(&count);

    destination->clear();
    gpg::RType* const entIdType = ResolveEntIdArchiveType();

    for (unsigned int index = 0u; index < count; ++index) {
      moho::EntId key = 0;
      archive->Read(entIdType, &key, *ownerRef);

      fa::string value{};
      archive->ReadString(&value);

      destination->insert(std::make_pair(key, value));
    }
  }

  /**
   * Writes multimap element count and serializes each `(EntId, string)` pair
   * in key-order.
   */
  void SerializeEntIdStringMultiMap(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (archive == nullptr) {
      return;
    }

    const auto* const source = static_cast<const EntIdStringMultiMap*>(objectPtr);
    const unsigned int count = source != nullptr ? static_cast<unsigned int>(source->size()) : 0u;
    archive->WriteUInt(count);
    if (source == nullptr) {
      return;
    }

    gpg::RType* const entIdType = ResolveEntIdArchiveType();

    for (const auto& entry : *source) {
      archive->Write(entIdType, &entry.first, *ownerRef);
      fa::string value = entry.second;
      archive->WriteString(&value);
    }
  }
} // namespace

/**
 * Sets multimap size/version metadata and binds load/save serializers for
 * `multimap<EntId,std::string>`.
 */
void gpg::RMultiMapType_EntId_string::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(EntIdStringMultiMap) == 0x0C, "EntIdStringMultiMap size must be 0x0C");
  size_ = sizeof(EntIdStringMultiMap);
  version_ = 1;
  serSaveFunc_ = &SerializeEntIdStringMultiMap;
  serLoadFunc_ = &DeserializeEntIdStringMultiMap;
}

/**
 * Builds `multimap<EntId,std::string>` once and returns it.
 */
const char* gpg::RMultiMapType_EntId_string::GetName() const
{
  static const fa::string sName = gpg::STR_Printf(
    "multimap<%s,%s>", ResolveEntIdTypeForMultiMapName()->GetName(), ResolveStringTypeForMultiMapName()->GetName()
  );
  return sName.c_str();
}

/**
 * Formats inherited lexical text and appends current multimap element count.
 */
fa::string gpg::RMultiMapType_EntId_string::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  // The reflected object is the `EntIdStringMultiMap` this type describes; a
  // private `{proxy, head, size}` view of it read the third word, which is not
  // where that container keeps its count.
  const auto* const map = static_cast<const EntIdStringMultiMap*>(ref.mObj);
  const int size = map ? static_cast<int>(map->size()) : 0;
  return gpg::STR_Printf("%s, size=%d", base.c_str(), size);
}

/**
 * Constructs/preregisters RTTI metadata for
 * `std::multimap<moho::EntId,fa::string>`.
 */
[[nodiscard]] gpg::RType* preregister_RMultiMapType_EntId_string()
{
  static gpg::RMultiMapType_EntId_string typeInfo;
  gpg::PreRegisterRType(typeid(EntIdStringMultiMap), &typeInfo);
  return &typeInfo;
}
namespace moho
{
  bool UI_RenResources = true; // 0x00F57A8E

  /**
   * See the declaration in UserTarget.h.
   */
  UserTarget::UserTarget(
    UserEntity* const entity
  ) noexcept
    : targetType(UserTargetType::Entity)
    , targetEntity(entity)
  {}

  /**
   * Copy-constructs one build-template entry (position, heading, blueprint id).
   */
  SBuildTemplateInfo::SBuildTemplateInfo(
    const SBuildTemplateInfo& other
  )
    : mPos(other.mPos)
    , mBuildOrder(other.mBuildOrder)
    , mBlueprintId(other.mBlueprintId)
  {}
  namespace
  {
    // gWldFrameAction: moho/sim/WldSessionState.cpp (WldSessionState.h).

    // `RebindAndCopyBuildTemplateBufferInline` was the hand-rolled rebind-to-inline +
    // copy-construct pass that duplicated `gpg::core::FastVectorN<SBuildTemplateInfo, 16>`'s own
    // copy constructor (`FastVectorN(const FastVectorN&): FastVectorN() { ResetFrom(other); }`,
    // FastVector.h). `gpg::fastvector_n<SBuildTemplateInfo, 16>` now being that template directly
    // (CWldSession.h); call sites use placement-new (`GetActiveBuildTemplate` below) or plain
    // copy-construction.

    constexpr std::uint32_t kBuildPreviewValidColor = 0xD800D800u;
    constexpr std::uint32_t kBuildPreviewInvalidColor = 0xD8D80000u;

    [[nodiscard]] SCoordsVec2 BuildPreviewCoordsFromWorldPosition(
      const moho::math::Vector3f& worldPosition
    ) noexcept
    {
      return SCoordsVec2{worldPosition.x, worldPosition.z};
    }

    [[nodiscard]] std::uint32_t SelectBuildPreviewColor(
      const CWldSession& session,
      const bool placementAccepted
    ) noexcept
    {
      if (placementAccepted || !session.mShowInvalidBuildPlacementPreview) {
        return kBuildPreviewValidColor;
      }

      return kBuildPreviewInvalidColor;
    }

    void CopyOccupationPositionToPreviewTransform(
      const SOccupationResult& occupation,
      VTransform& previewTransform
    ) noexcept
    {
      previewTransform.pos_ = occupation.pos;
    }

    /**
     * Evaluates build placement for one template-entry preview position, writes
     * the preview color, and snaps the preview transform to the occupation result.
     */
    [[nodiscard]] std::uint32_t ApplyBuildTemplatePlacementPreviewStatus(
      const moho::math::Vector3f& worldPosition,
      const RUnitBlueprint* const buildBlueprint,
      VTransform& previewTransform,
      CWldSession& session,
      std::uint32_t& outPreviewColor
    )
    {
      SOccupationResult occupation{};
      const SCoordsVec2 buildPosition = BuildPreviewCoordsFromWorldPosition(worldPosition);
      const bool canBuild = USERUNIT_CanBeBuiltAt(session, buildBlueprint, buildPosition, false, &occupation, nullptr);

      outPreviewColor = SelectBuildPreviewColor(session, canBuild);
      CopyOccupationPositionToPreviewTransform(occupation, previewTransform);
      return outPreviewColor;
    }

    /**
     * Evaluates single-blueprint build preview placement, including anchored
     * build-distance validation, then writes preview color and snapped transform.
     */
    [[nodiscard]] VTransform* ApplyCommandModeBuildPlacementPreviewStatus(
      const CommandModeData& commandMode,
      const moho::math::Vector3f& worldPosition,
      CWldSession& session,
      VTransform& previewTransform,
      std::uint32_t& outPreviewColor
    )
    {
      const auto* const buildBlueprint = static_cast<const RUnitBlueprint*>(commandMode.mBlueprint);
      const SCoordsVec2 buildPosition = BuildPreviewCoordsFromWorldPosition(worldPosition);

      bool withinBuildDistance = true;
      if (commandMode.mMode == COMMOD_BuildAnchored) {
        withinBuildDistance = USERUNIT_WithinBuildDistance(session, buildBlueprint, buildPosition);
      }

      SOccupationResult occupation{};
      const bool canBuild = USERUNIT_CanBeBuiltAt(session, buildBlueprint, buildPosition, false, &occupation, nullptr);

      outPreviewColor = SelectBuildPreviewColor(session, withinBuildDistance && canBuild);
      CopyOccupationPositionToPreviewTransform(occupation, previewTransform);
      return &previewTransform;
    }

  } // namespace

  /**
   * Bridge for the `cfunc_IssueDockCommandL` worker: resolves the world position of one unit's last-queued command (the
   * helper `GetLastQueuedUserCommandAnchor` returns). Forwards to `ResolveCommandIssueTargetPosition`.
   */
  moho::math::Vector3f ResolveLastQueuedCommandAnchorPosition(
    const UserCommandIssueHelper* const record
  )
  {
    moho::math::Vector3f out{};
    (void)ResolveCommandIssueTargetPosition(&out, *record);
    return out;
  }

  std::uint32_t EvaluateBuildTemplatePlacementPreview(
    const moho::math::Vector3f& worldPosition,
    const RUnitBlueprint* const buildBlueprint,
    CWldSession& session,
    VTransform& previewTransform
  )
  {
    std::uint32_t previewColor = 0u;
    return ApplyBuildTemplatePlacementPreviewStatus(
      worldPosition, buildBlueprint, previewTransform, session, previewColor
    );
  }

  std::uint32_t EvaluateCommandModeBuildPlacementPreview(
    const CommandModeData& commandMode,
    const moho::math::Vector3f& worldPosition,
    CWldSession& session,
    VTransform& previewTransform
  )
  {
    std::uint32_t previewColor = 0u;
    (void)ApplyCommandModeBuildPlacementPreviewStatus(
      commandMode, worldPosition, session, previewTransform, previewColor
    );
    return previewColor;
  }

  /**
   * Bridge for the `cfunc_IssueDockCommandL` worker: walks the whole session entity map in id order and appends every
   * live `UserUnit*`. Wraps the CWldSession.cpp-local `CollectSessionUserUnits`.
   */
  void GetSessionUserUnits(
    CWldSession* const session,
    fa::vector<UserUnit*>& outUnits
  )
  {
    CollectSessionUserUnits(session, outUnits);
  }

  SSessionSaveData::SSessionSaveData() = default;

  SSessionSaveData::~SSessionSaveData() = default;

} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_RMultiMapType_EntId_string_933d97,
  preregister_RMultiMapType_EntId_string
)
namespace moho
{
  /**
   * Loads the save-node map. Inlined into
   * `gpg::SerSaveLoadHelper<SSessionSaveData>::Deserialize`.
   */
  void SSessionSaveData::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    archive->Read(gpg::RTypeOf<moho::SSessionSaveNodeMap>(), &mNodeMap, ownerRef);
  }

  /**
   * Saves the save-node map. Inlined into
   * `gpg::SerSaveLoadHelper<SSessionSaveData>::Serialize`.
   */
  void SSessionSaveData::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  ) const
  {
    archive->Write(gpg::RTypeOf<moho::SSessionSaveNodeMap>(), &mNodeMap, ownerRef);
  }
  struct SSessionSaveDataSerializer : gpg::SerSaveLoadHelper<SSessionSaveData>
  {};
} // namespace moho

namespace
{
  moho::SSessionSaveDataSerializer gSSessionSaveDataSerializer;
} // namespace
