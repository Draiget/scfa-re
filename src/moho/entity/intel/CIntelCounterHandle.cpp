// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "CIntelCounterHandle.h"

#include <new>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/Logging.h"
#include "moho/ai/IAiReconDB.h"
#include "moho/ai/CAiReconDBImpl.h"
#include "moho/sim/CArmyImpl.h"
#include "moho/sim/CIntelGrid.h"
#include "moho/sim/Sim.h"

namespace
{

  [[noreturn]] void ThrowPointerTypeMismatch(
    gpg::RType* const expectedType,
    const gpg::RRef& source
  )
  {
    const char* const expected = expectedType ? expectedType->GetName() : "null";
    const char* const actual = source.mType ? source.mType->GetName() : "null";
    const fa::string message = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected,
      actual
    );
    throw std::runtime_error(message.c_str());
  }

  template <class TPointer>
  [[nodiscard]] gpg::RRef MakeIntelHandleRef(
    TPointer* const object,
    gpg::RType* expectedType
  )
  {
    gpg::RRef out{};
    out.mObj = object;
    out.mType = expectedType;
    if (!object || !expectedType) {
      return out;
    }

    try {
      gpg::RType* dynamicType = gpg::LookupRType(typeid(*object));
      if (!dynamicType) {
        return out;
      }

      std::int32_t baseOffset = 0;
      if (!dynamicType->IsDerivedFrom(expectedType, &baseOffset)) {
        out.mType = dynamicType;
        return out;
      }

      out.mObj = gpg::CompleteObject(object, baseOffset);
      out.mType = dynamicType;
      return out;
    } catch (...) {
      return out;
    }
  }

  template <class TPointer>
  [[nodiscard]]
  TPointer* ReadTypedPointer(
    gpg::ReadArchive* const archive,
    gpg::RType* const expectedType,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, expectedType);
    if (!upcast.mObj) {
      ThrowPointerTypeMismatch(expectedType, source);
    }

    return static_cast<TPointer*>(upcast.mObj);
  }

  void ApplyCounterIntelToReconGrid(
    moho::CIntelCounterHandle& handle,
    moho::IAiReconDB* reconDB,
    const bool doAdd
  )
  {
    if (reconDB == nullptr) {
      return;
    }

    std::shared_ptr<moho::CIntelGrid> grid{};
    switch (handle.mType) {
    case moho::INTELCOUNTER_RadarStealthField:
      grid = reconDB->ReconGetRCIGrid();
      break;
    case moho::INTELCOUNTER_SonarStealthField:
      grid = reconDB->ReconGetSCIGrid();
      break;
    case moho::INTELCOUNTER_CloakField:
      grid = reconDB->ReconGetVCIGrid();
      break;
    default:
      gpg::Warnf(
        "Moho::CIntelCounterHandle::%s: unsupported counter intel type %i",
        doAdd ? "AddViz" : "SubViz",
        static_cast<int>(handle.mType)
      );
      return;
    }

    if (grid.get() != nullptr) {
      if (doAdd) {
        grid.get()->AddCircle(handle.mLastPos, handle.mRadius);
      } else {
        grid.get()->SubtractCircle(handle.mLastPos, handle.mRadius);
      }
    }

    grid.reset();
  }

  void ApplyCounterIntelToForeignArmies(
    moho::CIntelCounterHandle& handle,
    const bool doAdd
  )
  {
    if (handle.mSim == nullptr) {
      return;
    }

    for (moho::CArmyImpl* const army : handle.mSim->mArmiesList) {
      if (army == nullptr) {
        continue;
      }

      moho::IAiReconDB* const reconDB = army->GetReconDB();
      if (reconDB == handle.mReconDB) {
        continue;
      }

      ApplyCounterIntelToReconGrid(handle, reconDB, doAdd);
    }
  }

} // namespace

namespace moho
{
  gpg::RType* CIntelCounterHandle::sType = nullptr;

  gpg::RType* CIntelCounterHandle::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(CIntelCounterHandle));
    }
    return sType;
  }

  /**
   * Initializes counter-intel handle state, owner pointers, and type selector.
   */
  CIntelCounterHandle::CIntelCounterHandle(
    const std::uint32_t radius,
    Sim* const sim,
    const EIntelCounter type,
    CAiReconDBImpl* const reconDB
  )
    : CIntelPosHandle(radius, std::shared_ptr<CIntelGrid>{})
    , mSim(sim)
    , mReconDB(reconDB)
    , mType(type)
  {
    mLastPos = {};
    mRadius = radius;
    mLastTickUpdated = 0;
    mEnabled = 0;
    mGrid = {};
  }

  /**
   * Removes currently applied counter-intel coverage and then tears down base
   * intel-handle ownership.
   */
  CIntelCounterHandle::~CIntelCounterHandle()
  {
    SubViz();
    mEnabled = 0;
  }

  /**
   * Loads `mSim`, `mReconDB`, `mType`, then deserializes the
   * `CIntelPosHandle` base payload.
   */
  void CIntelCounterHandle::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef ownerRef{};
    mSim = ReadTypedPointer<Sim>(archive, gpg::RTypeOf<moho::Sim>(), ownerRef);
    mReconDB = ReadTypedPointer<IAiReconDB>(archive, gpg::RTypeOf<moho::IAiReconDB>(), ownerRef);

    int counterType = static_cast<int>(INTELCOUNTER_None);
    archive->ReadInt(&counterType);
    mType = static_cast<EIntelCounter>(counterType);

    archive->Read(CIntelPosHandle::StaticGetClass(), static_cast<CIntelPosHandle*>(this), ownerRef);
  }

  /**
   * Saves `mSim` and `mReconDB` as unowned pointers, writes `mType`,
   * then serializes the `CIntelPosHandle` base payload.
   */
  void CIntelCounterHandle::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef ownerRef{};

    const gpg::RRef simRef = MakeIntelHandleRef(mSim, gpg::RTypeOf<moho::Sim>());
    gpg::WriteRawPointer(archive, simRef, gpg::TrackedPointerState::Unowned, ownerRef);

    const gpg::RRef reconDbRef = MakeIntelHandleRef(mReconDB, gpg::RTypeOf<moho::IAiReconDB>());
    gpg::WriteRawPointer(archive, reconDbRef, gpg::TrackedPointerState::Unowned, ownerRef);

    archive->WriteInt(static_cast<int>(mType));
    archive->Write(CIntelPosHandle::StaticGetClass(), static_cast<const CIntelPosHandle*>(this), ownerRef);
  }

  /**
   * Applies this counter-intel radius to matching foreign-army recon grids.
   */
  void CIntelCounterHandle::AddViz()
  {
    if (mEnabled == 0u || mRadius == 0u) {
      return;
    }

    ApplyCounterIntelToForeignArmies(*this, true);
  }

  /**
   * Removes this counter-intel radius from matching foreign-army recon grids.
   */
  void CIntelCounterHandle::SubViz()
  {
    if (mEnabled == 0u || mRadius == 0u) {
      return;
    }

    ApplyCounterIntelToForeignArmies(*this, false);
  }

  /**
   * Runs non-virtual destructor body and conditionally frees the object
   * allocation when `shouldDelete & 1` is set.
   */
  void CIntelCounterHandle::Destroy(
    const int shouldDelete
  )
  {
    this->CIntelCounterHandle::~CIntelCounterHandle();
    if ((shouldDelete & 1) != 0) {
      SCFA_PART_SLAB_FREE(this); // Added in our engine implementation, sim_UnitParts: the class's own allocation
    }
  }
} // namespace moho

namespace moho
{
  void CIntelCounterHandle::MemberConstruct(
    gpg::ReadArchive&,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    result.SetUnowned(gpg::MakeRRef(new CIntelCounterHandle(0u, nullptr, INTELCOUNTER_None, nullptr)), 0u);
  }

  struct CIntelCounterHandleConstruct : gpg::SerConstructHelper<CIntelCounterHandle>
  {};
} // namespace moho

namespace
{
  moho::CIntelCounterHandleConstruct gCIntelCounterHandleConstruct;
} // namespace

namespace moho
{
  struct CIntelCounterHandleSerializer : gpg::SerSaveLoadHelper<CIntelCounterHandle>
  {};
} // namespace moho

namespace
{
  moho::CIntelCounterHandleSerializer gCIntelCounterHandleSerializer;
} // namespace
