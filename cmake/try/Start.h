// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
//
// For cmake/ScfaTrySettings.cmake: what the static initializers of First.cpp and Second.cpp write to.
#pragma once

struct Started
{
  virtual int Number() const
  {
    return 0;
  }

protected:
  ~Started() = default;
};

extern const Started* volatile gStarted;
