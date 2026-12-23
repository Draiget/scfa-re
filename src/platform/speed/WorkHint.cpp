// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "platform/speed/WorkHint.h"

#if SCFA_PLATFORM_ANDROID // the Performance Hint API: no other system has one
#ifndef __ANDROID_UNAVAILABLE_SYMBOLS_ARE_WEAK__
#error "cmake/ScfaPosixClient.cmake defines it for this file: the calls below are newer than the Android we build for"
#endif
#include <android/performance_hint.h>
#include <android/versioning.h>
#include <time.h>
#include <unistd.h>
#endif

namespace platform::speed
{
  void WorkHint::Follow(
    const std::vector<int>& threads,
    const WorkTime target
  )
  {
    if (threads.empty() || target <= WorkTime::zero()) {
      Stop();
      return;
    }
    if (mCalls.open == nullptr) {
      return;
    }
    if (threads != mThreads) {
      // A new session for new threads: setThreads needs a newer Android than the oldest we support.
      Stop();
      mThreads = threads;
      mTarget = target;
      mSession = mCalls.open(mThreads, mTarget);
      return;
    }
    if (mSession != nullptr && target != mTarget) {
      mTarget = target;
      if (!mCalls.target(mSession, mTarget)) {
        mCalls.close(mSession);
        mSession = nullptr; // mThreads stays, so that a system without hints isn't asked again each frame
      }
    }
  }

  void WorkHint::Report(
    const WorkTime work
  )
  {
    if (mSession != nullptr && work > WorkTime::zero() && !mCalls.report(mSession, work)) {
      mCalls.close(mSession);
      mSession = nullptr;
    }
  }

  void WorkHint::Stop() noexcept
  {
    if (mSession != nullptr) {
      mCalls.close(mSession);
      mSession = nullptr;
    }
    mThreads.clear();
  }

#if SCFA_PLATFORM_ANDROID // the Performance Hint API: no other system has one
  namespace
  {
    __INTRODUCED_IN(
      33
    )
    void* Open(
      const std::vector<int>& threads,
      const WorkTime target
    )
    {
      APerformanceHintManager* const manager = APerformanceHint_getManager();
      return manager != nullptr
        ? APerformanceHint_createSession(manager, threads.data(), threads.size(), target.count())
        : nullptr;
    }

    __INTRODUCED_IN(
      33
    )
    bool Target(
      void* const session,
      const WorkTime target
    )
    {
      return APerformanceHint_updateTargetWorkDuration(
               static_cast<APerformanceHintSession*>(session), target.count()
             ) == 0;
    }

    __INTRODUCED_IN(
      33
    )
    bool Report(
      void* const session,
      const WorkTime work
    )
    {
      return APerformanceHint_reportActualWorkDuration(static_cast<APerformanceHintSession*>(session), work.count()) ==
        0;
    }

    __INTRODUCED_IN(
      33
    )
    void CloseSession(
      void* const session
    )
    {
      APerformanceHint_closeSession(static_cast<APerformanceHintSession*>(session));
    }
  } // namespace

  WorkHintCalls SystemWorkHints() noexcept
  {
    if (__builtin_available(android 33, *)) {
      return {.open = &Open, .target = &Target, .report = &Report, .close = &CloseSession};
    }
    return {};
  }

  int ThisThreadForHints() noexcept
  {
    return static_cast<int>(::gettid());
  }

  WorkTime ThisThreadsWork() noexcept
  {
    timespec spent{};
    return ::clock_gettime(CLOCK_THREAD_CPUTIME_ID, &spent) == 0
      ? std::chrono::seconds(spent.tv_sec) + WorkTime(spent.tv_nsec)
      : WorkTime::zero();
  }
#else
  WorkHintCalls SystemWorkHints() noexcept
  {
    return {};
  }

  int ThisThreadForHints() noexcept
  {
    return 0;
  }

  WorkTime ThisThreadsWork() noexcept
  {
    return WorkTime::zero();
  }
#endif
} // namespace platform::speed
