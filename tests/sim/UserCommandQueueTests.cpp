// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
// Server-mode release of a command issue helper on a unit's command queue (src/moho/unit/core/UserCommandQueue.cpp):
// forgetting a released helper in the pending queue edits, the queue view the UI reads afterwards, and the uniform
// command-type scan over links that went null. No session and no window: WLD_GetActiveSession() is null here, so
// the helper destructor's session lookup returns early.

#include <gtest/gtest.h>

#include <cstdint>

#include "moho/command/CommandIssueHelper.h"
#include "moho/command/SSTICommandConstantData.h"
#include "moho/command/UserCommandQueue.h"
#include "moho/misc/WeakPtr.h"
#include "moho/unit/core/UserUnit.h"

namespace
{
  using namespace moho;

  /// A helper whose command type is `commandType` (the field `ResolveHelperCommandType` reads, with no local events).
  [[nodiscard]] UserCommandIssueHelper* NewHelper(
    const EUnitCommandType commandType
  )
  {
    auto* const helper = new UserCommandIssueHelper(SSTICommandConstantData{}, 0, 0);
    helper->mVariableData.mCmdType = commandType;
    return helper;
  }

  /// An Add edit for `helper`. An index with 0xFF in its top byte appends the helper without a session lookup.
  [[nodiscard]] UserManagerHelperEntry AddEdit(
    const CmdId commandId,
    UserCommandIssueHelper* const helper
  )
  {
    return UserManagerHelperEntry(commandId, EUserQueueEdit::Add, helper, static_cast<CmdId>(0xFF000000u));
  }
} // namespace

TEST(
  UserCommandQueueEdits,
  ForgetNullsOnlyTheEntriesNamingTheHelper
)
{
  UserCommandQueue queue(nullptr);
  UserCommandIssueHelper* const forgotten = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  UserCommandIssueHelper* const other = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  queue.issueQueue.push_back(AddEdit(1, forgotten));
  queue.issueQueue.push_back(AddEdit(2, other));
  queue.issueQueue.push_back(UserManagerHelperEntry(3, EUserQueueEdit::Reset, nullptr, -1));
  queue.issueQueue.push_back(AddEdit(4, forgotten));

  ForgetHelperInQueueEdits(&queue, *forgotten);

  ASSERT_EQ(queue.issueQueue.size(), 4u);
  EXPECT_EQ(queue.issueQueue[0].mHelper, nullptr);
  EXPECT_EQ(queue.issueQueue[1].mHelper, other);
  EXPECT_EQ(queue.issueQueue[2].mEdit, EUserQueueEdit::Reset);
  EXPECT_EQ(queue.issueQueue[2].mHelper, nullptr);
  EXPECT_EQ(queue.issueQueue[3].mHelper, nullptr);
  EXPECT_EQ(queue.resolvedLinksDirty, std::uint8_t{1});

  delete forgotten;
  delete other;
}

TEST(
  UserCommandQueueEdits,
  ForgetWithoutANamingEntryChangesNothing
)
{
  UserCommandQueue queue(nullptr);
  UserCommandIssueHelper* const queued = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  UserCommandIssueHelper* const absent = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  queue.issueQueue.push_back(AddEdit(1, queued));

  ForgetHelperInQueueEdits(&queue, *absent);

  ASSERT_EQ(queue.issueQueue.size(), 1u);
  EXPECT_EQ(queue.issueQueue[0].mHelper, queued);
  EXPECT_EQ(queue.resolvedLinksDirty, std::uint8_t{0});

  delete queued;
  delete absent;
}

TEST(
  UserCommandQueueEdits,
  ForgetOnNullQueueIsNoOp
)
{
  UserCommandQueue queue(nullptr);
  UserCommandIssueHelper* const helper = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  queue.issueQueue.push_back(AddEdit(1, helper));

  ForgetHelperInQueueEdits(nullptr, *helper);

  ASSERT_EQ(queue.issueQueue.size(), 1u);
  EXPECT_EQ(queue.issueQueue[0].mHelper, helper);
  EXPECT_EQ(queue.resolvedLinksDirty, std::uint8_t{0});

  delete helper;
}

TEST(
  UserCommandQueueEdits,
  QueueViewAfterForgetHoldsOnlyTheLiveHelper
)
{
  UserCommandQueue queue(nullptr);
  UserCommandIssueHelper* const released = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  UserCommandIssueHelper* const live = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  queue.issueQueue.push_back(AddEdit(1, released));
  queue.issueQueue.push_back(AddEdit(2, live));
  queue.resolvedLinksDirty = 1u; // what UserUnitManagerAdd leaves behind

  const auto* const before = GetUserUnitManagerQueueLinks(&queue);
  ASSERT_NE(before, nullptr);
  ASSERT_EQ(before->size(), 2u);

  ForgetHelperInQueueEdits(&queue, *released);

  const auto* const after = GetUserUnitManagerQueueLinks(&queue);
  ASSERT_NE(after, nullptr);
  ASSERT_EQ(after->size(), 1u);
  EXPECT_EQ((*after)[0].GetObjectPtr(), live);

  delete released;
  delete live;
}

TEST(
  UserCommandQueueUniform,
  SkipsReleasedLinkAndMatchesOneCommandType
)
{
  UserCommandQueue queue(nullptr);
  UserCommandIssueHelper* const first = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  UserCommandIssueHelper* const released = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  UserCommandIssueHelper* const second = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  queue.primaryLinks.push_back(WeakPtr<UserCommandIssueHelper>(first));
  queue.primaryLinks.push_back(WeakPtr<UserCommandIssueHelper>(released));
  queue.primaryLinks.push_back(WeakPtr<UserCommandIssueHelper>(second));

  delete released;
  ASSERT_EQ(queue.primaryLinks[1].GetObjectPtr(), nullptr);

  EXPECT_TRUE(UserUnitManagerQueueHasUniformCommandType(&queue, EUnitCommandType::UNITCOMMAND_Move));

  delete first;
  delete second;
}

TEST(
  UserCommandQueueUniform,
  OtherCommandTypeInQueueIsNotUniform
)
{
  UserCommandQueue queue(nullptr);
  UserCommandIssueHelper* const move = NewHelper(EUnitCommandType::UNITCOMMAND_Move);
  UserCommandIssueHelper* const attack = NewHelper(EUnitCommandType::UNITCOMMAND_Attack);
  queue.primaryLinks.push_back(WeakPtr<UserCommandIssueHelper>(move));
  queue.primaryLinks.push_back(WeakPtr<UserCommandIssueHelper>(attack));

  EXPECT_FALSE(UserUnitManagerQueueHasUniformCommandType(&queue, EUnitCommandType::UNITCOMMAND_Move));

  delete move;
  delete attack;
}
