// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "CMessage.h"
#include "scfa/core/containers/DList.h"

namespace moho
{
  class IMessageReceiver;
  struct SMsgReceiverLinkage;

  /**
   * Routes each message to the receiver registered for its type byte.
   *
   * Not polymorphic and with no bases: `CNetTCPConnection`'s RTTI lists
   * `CMessageDispatcher` at mdisp 4 and nothing under it, so the linkage ring
   * at +0x00 is a member. It is a `scfa::DList`: the connection's own
   * `DListItem` base lands at +0x410 rather than +0x40C, which only an empty
   * `noncopyable` inside this ring produces.
   */
  class CMessageDispatcher
  {
  public:
    /**
     * Initializes receiver-linkage sentinel and clears 256-byte receiver table.
     */
    CMessageDispatcher();

    /**
     * Unlinks and deletes all receiver linkages owned by this dispatcher.
     */
    ~CMessageDispatcher();

    /**
     * @param lower
     * @param upper
     * @param rec
     */
    void PushReceiver(unsigned int lower, unsigned int upper, IMessageReceiver* rec);

    /**
     * @param linkage
     */
    void RemoveLinkage(SMsgReceiverLinkage* linkage);

    /**
     * Finds and removes one range receiver linkage matching `(lower, upper, rec)`.
     */
    void RemoveReceiver(unsigned int lower, unsigned int upper, IMessageReceiver* rec);

    /**
     * @param msg
     * @return
     */
    bool Dispatch(CMessage* msg);

  public:
    /// Every linkage pushed onto this dispatcher, oldest first.
    scfa::DList<SMsgReceiverLinkage, CMessageDispatcher> mLinkages; // +0x00
    /// The receiver currently answering each message type.
    IMessageReceiver* mReceivers[256]; // +0x08
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(CMessageDispatcher, mReceivers) == 0x08,
    "CMessageDispatcher::mReceivers offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CMessageDispatcher) == 0x408, "CMessageDispatcher size must be 0x408");

  /**
   * RTTI lists no base under `IMessageReceiver`, so the ring at +0x04 is a
   * member: the linkages that route messages to this receiver.
   */
  class IMessageReceiver
  {
  public:
    /**
     * Installs the interface vtable and self-links the linkage ring.
     */
    IMessageReceiver();

    virtual void ReceiveMessage(CMessage* message, CMessageDispatcher* dispatcher) = 0;

    /**
     * Removes all attached dispatch linkages registered under this receiver.
     */
    ~IMessageReceiver();

    /**
     * Added in our engine implementation: the body of `~IMessageReceiver`, which calls it, under a name. Removes every
     * linkage still routing to this receiver, through the dispatcher that owns it.
     */
    void RemoveAllLinkages();

  public:
    scfa::DList<SMsgReceiverLinkage, IMessageReceiver> mLinkages; // +0x04
  };
  SCFA_LAYOUT_ASSERT(offsetof(IMessageReceiver, mLinkages) == 0x04, "IMessageReceiver::mLinkages offset must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(IMessageReceiver) == 0x0C, "IMessageReceiver size should be 0x0C");

  /**
   * One `[mLower, mUpper)` message-type range routed to `mReceiver`, linked
   * into both the dispatcher's ring (first base, +0x00) and the receiver's
   * ring (second base, +0x0C).
   *
   * No vtable: neither the out-of-line ctor nor the one inlined in
   * `PushReceiver` stores a vptr. The second base sits at +0x0C, not +0x08,
   * because both bases are `scfa::DListItem`s and each carries a `noncopyable`.
   */
  struct SMsgReceiverLinkage :
    scfa::DListItem<SMsgReceiverLinkage, CMessageDispatcher>,
    scfa::DListItem<SMsgReceiverLinkage, IMessageReceiver>
  {
    using DispatcherLink = scfa::DListItem<SMsgReceiverLinkage, CMessageDispatcher>;
    using ReceiverLink = scfa::DListItem<SMsgReceiverLinkage, IMessageReceiver>;

    /**
     * @param lower
     * @param upper
     * @param rec
     * @param dispatcher
     */
    SMsgReceiverLinkage(unsigned int lower, unsigned int upper, IMessageReceiver* rec, CMessageDispatcher* dispatcher);

    /**
     * The two base destructors, the receiver link (+0x0C) first. Both copies are reached from nowhere; `RemoveLinkage`
     * and `~CMessageDispatcher` inline it.
     */
    ~SMsgReceiverLinkage() = default;

    unsigned int mLower;             // +0x14
    unsigned int mUpper;             // +0x18
    IMessageReceiver* mReceiver;     // +0x1C
    CMessageDispatcher* mDispatcher; // +0x20
  };
  SCFA_LAYOUT_ASSERT(offsetof(SMsgReceiverLinkage, mLower) == 0x14, "SMsgReceiverLinkage::mLower offset must be 0x14");
  SCFA_LAYOUT_ASSERT(
    offsetof(SMsgReceiverLinkage, mDispatcher) == 0x20,
    "SMsgReceiverLinkage::mDispatcher offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SMsgReceiverLinkage) == 0x24, "SMsgReceiverLinkage size must be 0x24");
} // namespace moho
