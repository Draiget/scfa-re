// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/Broadcaster.h"

#include <cstddef>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/utils/Global.h"
#include "moho/misc/Listener.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/EUnitCommandQueueStatus.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace gpg
{
  void SaveBroadcasterListenerChainEUnitCommandQueueStatus(
    WriteArchive* archive,
    void* objectPtr,
    int version,
    RRef* ownerRef
  );
} // namespace gpg

namespace
{

  /**
   * Resolves and caches the reflected runtime type for `ECommandEvent`.
   */
  [[nodiscard]] gpg::RType* ResolveECommandEventTypeCachePrimary()
  {
    return gpg::RTypeOf<moho::ECommandEvent>();
  }

  class RBroadcasterRType_ECommandEvent final : public gpg::RType
  {
  public:
    ~RBroadcasterRType_ECommandEvent() override;

    /**
     * Deserializes one intrusive `Broadcaster<ECommandEvent>` lane by reading listener pointers until a null sentinel
     * and relinking each listener node into the broadcaster ring.
     */
    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Serializes one intrusive `Broadcaster<ECommandEvent>` lane by writing each linked listener pointer as `UNOWNED`
     * and terminating with one null pointer record.
     */
    static void SerSave(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Builds `Broadcaster<ECommandEvent>` once from the reflected
     * `ECommandEvent` descriptor's name and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName =
        gpg::STR_Printf("Broadcaster<%s>", ResolveECommandEventTypeCachePrimary()->GetName());
      return sName.c_str();
    }

    void Init() override
    {
      size_ = sizeof(moho::Broadcaster<moho::ECommandEvent>);
      version_ = 1;
      serLoadFunc_ = &RBroadcasterRType_ECommandEvent::SerLoad;
      serSaveFunc_ = &RBroadcasterRType_ECommandEvent::SerSave;
      Finish();
    }
  };

  class RBroadcasterRType_EUnitCommandQueueStatus final : public gpg::RType
  {
  public:
    /**
     * Deserializes one intrusive `Broadcaster<EUnitCommandQueueStatus>` lane by reading listener pointers until a null
     * sentinel and relinking each listener node into the broadcaster ring.
     */
    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);

    /**
     * Tears down one broadcaster-status type-info descriptor and releases
     * inherited `gpg::RType` reflection storage lanes.
     */
    ~RBroadcasterRType_EUnitCommandQueueStatus() override;

    /**
     * Builds `Broadcaster<EUnitCommandQueueStatus>` once from the reflected
     * `EUnitCommandQueueStatus` descriptor's name and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName =
        gpg::STR_Printf("Broadcaster<%s>", gpg::RTypeOf<moho::EUnitCommandQueueStatus>()->GetName());
      return sName.c_str();
    }

    /**
     * Binds serializer load/save callback lanes and version metadata for
     * `Broadcaster<EUnitCommandQueueStatus>` reflection.
     */
    void Init() override
    {
      size_ = sizeof(moho::Broadcaster<moho::EUnitCommandQueueStatus>);
      version_ = 1;
      serLoadFunc_ = &RBroadcasterRType_EUnitCommandQueueStatus::SerLoad;
      serSaveFunc_ = &gpg::SaveBroadcasterListenerChainEUnitCommandQueueStatus;
    }
  };

  class RListenerRType_ECommandEvent final : public gpg::RType
  {
  public:
    /**
     * Builds `Listener<ECommandEvent>` once from the reflected
     * `ECommandEvent` descriptor's name and returns it.
     */
    [[nodiscard]] const char* GetName() const override;

    void Init() override
    {
      size_ = sizeof(moho::Listener<moho::ECommandEvent>);
      Finish();
    }
  };

  class RListenerRType_EUnitCommandQueueStatus final : public gpg::RType
  {
  public:
    /**
     * Tears down one listener-status type-info descriptor and releases
     * inherited `gpg::RType` reflection storage lanes.
     */
    ~RListenerRType_EUnitCommandQueueStatus() override;

    /**
     * Builds `Listener<EUnitCommandQueueStatus>` once from the reflected
     * `EUnitCommandQueueStatus` descriptor's name and returns it.
     */
    [[nodiscard]] const char* GetName() const override
    {
      static const fa::string sName =
        gpg::STR_Printf("Listener<%s>", gpg::RTypeOf<moho::EUnitCommandQueueStatus>()->GetName());
      return sName.c_str();
    }

    void Init() override
    {
      size_ = sizeof(moho::Listener<moho::EUnitCommandQueueStatus>);
      Finish();
    }
  };

  /**
   * Clears reflected base/field vector lanes for one `RBroadcasterRType_ECommandEvent` instance while preserving outer
   * storage ownership.
   */
  void DestroyBroadcasterCommandEventRTypeBody(
    RBroadcasterRType_ECommandEvent* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  RBroadcasterRType_ECommandEvent::~RBroadcasterRType_ECommandEvent()
  {
    DestroyBroadcasterCommandEventRTypeBody(this);
  }

  /**
   * Tears down one broadcaster-status type-info descriptor and releases
   * inherited `gpg::RType` reflection storage lanes.
   */
  RBroadcasterRType_EUnitCommandQueueStatus::~RBroadcasterRType_EUnitCommandQueueStatus() = default;

  /**
   * Tears down one listener-status type-info descriptor and releases
   * inherited `gpg::RType` reflection storage lanes.
   */
  RListenerRType_EUnitCommandQueueStatus::~RListenerRType_EUnitCommandQueueStatus() = default;

  [[nodiscard]] RBroadcasterRType_EUnitCommandQueueStatus& BroadcasterStatusRType()
  {
    static RBroadcasterRType_EUnitCommandQueueStatus sType;
    return sType;
  }

  [[nodiscard]] RBroadcasterRType_ECommandEvent& BroadcasterCommandEventRType()
  {
    static RBroadcasterRType_ECommandEvent sType;
    return sType;
  }

  [[nodiscard]] RListenerRType_EUnitCommandQueueStatus& ListenerStatusRType()
  {
    static RListenerRType_EUnitCommandQueueStatus sType;
    return sType;
  }

  [[nodiscard]] RListenerRType_ECommandEvent& ListenerCommandEventRType()
  {
    static RListenerRType_ECommandEvent sType;
    return sType;
  }

  /**
   * Reads listener pointers until a null sentinel and relinks each listener's
   * intrusive broadcaster node before the destination broadcaster sentinel.
   */
  void RBroadcasterRType_ECommandEvent::SerLoad(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    auto* const broadcaster = static_cast<moho::Broadcaster<moho::ECommandEvent>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(broadcaster != nullptr);
    if (!archive || !broadcaster) {
      return;
    }

    moho::Listener<moho::ECommandEvent>* listener = nullptr;
    archive->ReadPointer(&listener, ownerRef);
    while (listener != nullptr) {
      broadcaster->AddListener(listener);
      archive->ReadPointer(&listener, ownerRef);
    }
  }

  /**
   * Serializes one intrusive broadcaster lane by writing each linked command
   * listener pointer as `UNOWNED` and appending a null sentinel pointer.
   */
  void RBroadcasterRType_ECommandEvent::SerSave(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const
  )
  {
    auto* const broadcaster = static_cast<moho::Broadcaster<moho::ECommandEvent>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(broadcaster != nullptr);
    if (!archive || !broadcaster) {
      return;
    }

    const gpg::RRef nullOwner{};

    for (moho::Listener<moho::ECommandEvent>* const listener : broadcaster->mListeners.owners()) {
      archive->WritePointer<moho::Listener<moho::ECommandEvent>>(
        listener, gpg::TrackedPointerState::Unowned, nullOwner
      );
    }

    archive->WritePointer<moho::Listener<moho::ECommandEvent>>(nullptr, gpg::TrackedPointerState::Unowned, nullOwner);
  }

  /**
   * Reads listener pointers until a null sentinel and relinks each `Listener<EUnitCommandQueueStatus>` node before the
   * destination broadcaster sentinel.
   */
  void RBroadcasterRType_EUnitCommandQueueStatus::SerLoad(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    auto* const broadcaster = static_cast<moho::Broadcaster<moho::EUnitCommandQueueStatus>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(broadcaster != nullptr);
    if (!archive || !broadcaster) {
      return;
    }

    moho::Listener<moho::EUnitCommandQueueStatus>* listener = nullptr;
    archive->ReadPointer(&listener, ownerRef);
    while (listener != nullptr) {
      broadcaster->AddListener(listener);
      archive->ReadPointer(&listener, ownerRef);
    }
  }

  /**
   * Builds `Listener<ECommandEvent>` once from the reflected
   * `ECommandEvent` descriptor's name and returns it.
   */
  const char* RListenerRType_ECommandEvent::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("Listener<%s>", ResolveECommandEventTypeCachePrimary()->GetName());
    return sName.c_str();
  }
} // namespace

namespace moho
{
  /**
   * Initializes/preregisters reflection type metadata for the
   * `Broadcaster< ECommandEvent >` event-link family.
   */
  gpg::RType* register_Broadcaster_ECommandEvent_RType()
  {
    auto& type = BroadcasterCommandEventRType();
    gpg::PreRegisterRType(typeid(moho::Broadcaster<moho::ECommandEvent>), &type);
    return &type;
  }

  /**
   * Initializes/preregisters reflection type metadata for the
   * `Listener< ECommandEvent >` event-link family.
   */
  gpg::RType* register_Listener_ECommandEvent_RType()
  {
    auto& type = ListenerCommandEventRType();
    gpg::PreRegisterRType(typeid(moho::Listener<moho::ECommandEvent>), &type);
    return &type;
  }

  /**
   * Runs broadcaster command-event type registration.
   */
  void register_Broadcaster_ECommandEvent_RTypeStartup()
  {
    (void)register_Broadcaster_ECommandEvent_RType();
  }

  /**
   * Initializes/preregisters reflection type metadata for the
   * `Broadcaster< EUnitCommandQueueStatus >` event-link family.
   */
  gpg::RType* register_Broadcaster_EUnitCommandQueueStatus_RType()
  {
    auto& type = BroadcasterStatusRType();
    gpg::PreRegisterRType(typeid(moho::Broadcaster<moho::EUnitCommandQueueStatus>), &type);
    return &type;
  }

  /**
   * Initializes/preregisters reflection type metadata for the
   * `Listener< EUnitCommandQueueStatus >` event-link family.
   */
  gpg::RType* register_Listener_EUnitCommandQueueStatus_RType()
  {
    auto& type = ListenerStatusRType();
    gpg::PreRegisterRType(typeid(moho::Listener<moho::EUnitCommandQueueStatus>), &type);
    return &type;
  }

} // namespace moho

namespace gpg
{
  /**
   * Serializes one intrusive `Broadcaster<EUnitCommandQueueStatus>` lane by writing each linked listener pointer as
   * `UNOWNED` and terminating the run with one null pointer record.
   */
  void SaveBroadcasterListenerChainEUnitCommandQueueStatus(
    WriteArchive* const archive,
    void* objectPtr,
    int,
    RRef*
  )
  {
    auto* const broadcaster = static_cast<moho::Broadcaster<moho::EUnitCommandQueueStatus>*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(broadcaster != nullptr);
    if (!archive || !broadcaster) {
      return;
    }

    const gpg::RRef nullOwner{};

    for (moho::Listener<moho::EUnitCommandQueueStatus>* const listener : broadcaster->mListeners.owners()) {
      archive->WritePointer<moho::Listener<moho::EUnitCommandQueueStatus>>(
        listener, gpg::TrackedPointerState::Unowned, nullOwner
      );
    }

    archive->WritePointer<moho::Listener<moho::EUnitCommandQueueStatus>>(
      nullptr, gpg::TrackedPointerState::Unowned, nullOwner
    );
  }
} // namespace gpg

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_Broadcaster_ECommandEvent_RType_566e21,
  moho::register_Broadcaster_ECommandEvent_RType
)
GPG_PREREGISTER_INIT(
  register_Listener_ECommandEvent_RType_566e21,
  moho::register_Listener_ECommandEvent_RType
)
GPG_PREREGISTER_INIT(
  register_Broadcaster_EUnitCommandQueueStatus_RType_566e21,
  moho::register_Broadcaster_EUnitCommandQueueStatus_RType
)
GPG_PREREGISTER_INIT(
  register_Listener_EUnitCommandQueueStatus_RType_566e21,
  moho::register_Listener_EUnitCommandQueueStatus_RType
)
