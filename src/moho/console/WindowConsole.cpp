// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/console/WindowConsole.h"

#include <atomic>
#include <functional>
#include <utility>

#include "moho/console/CConCommand.h"
#include "moho/console/ConOwnerQueue.h"
#include "moho/core/Thread.h"

namespace moho
{
  namespace
  {
    CConOwnerQueue& Queue()
    {
      static CConOwnerQueue queue;
      return queue;
    }

    std::atomic<DWORD> gWindowsThread{0}; // the one that opened it: the main thread

    [[maybe_unused]] const bool gOwnerSet = [] {
      (void)CON_SetOwnerThread(EConOwner::Window, {[] {
        return !Queue().IsOpen() || ::GetCurrentThreadId() == gWindowsThread.load();
      }, [](std::function<void()> work) {
        Queue().Hand(std::move(work));
        THREAD_InvokeAsync([] {}, 0U); // a main thread that waits for input begins a frame
      }});
      return true;
    }();
  } // namespace

  CWindowConsoleOpen::CWindowConsoleOpen()
  {
    gWindowsThread = ::GetCurrentThreadId();
    Queue().Open();
  }

  CWindowConsoleOpen::~CWindowConsoleOpen()
  {
    Queue().CloseAndForget();
  }

  void WINCON_RunWaiting()
  {
    Queue().RunWaiting();
  }
} // namespace moho
