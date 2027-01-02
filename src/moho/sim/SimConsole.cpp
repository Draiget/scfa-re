// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/sim/SimConsole.h"

#include <functional>
#include <utility>

#include "moho/console/CConCommand.h"
#include "moho/console/ConOwnerQueue.h"
#include "moho/sim/SimThreadRole.h"

namespace moho
{
  namespace
  {
    thread_local bool tRunsBeat = false;

    CConOwnerQueue& Queue()
    {
      static CConOwnerQueue queue;
      return queue;
    }

    [[maybe_unused]] const bool gOwnerSet = [] {
      (void)CON_SetOwnerThread(EConOwner::Simulation, {[] {
        return tIsSimThread || tRunsBeat || !Queue().IsOpen();
      }, [](std::function<void()> work) {
        Queue().Hand(std::move(work));
      }});
      return true;
    }();
  } // namespace

  CSimConsoleOpen::CSimConsoleOpen()
  {
    Queue().Open();
  }

  CSimConsoleOpen::~CSimConsoleOpen()
  {
    const CSimConsoleBeat here;
    Queue().Close();
  }

  CSimConsoleBeat::CSimConsoleBeat() noexcept
    : mBefore(std::exchange(tRunsBeat, true))
  {}

  CSimConsoleBeat::~CSimConsoleBeat()
  {
    tRunsBeat = mBefore;
  }

  bool SIMCON_HasWaiting() noexcept
  {
    return Queue().HasWaiting();
  }

  void SIMCON_RunWaiting()
  {
    const CSimConsoleBeat here;
    Queue().RunWaiting();
  }
} // namespace moho
