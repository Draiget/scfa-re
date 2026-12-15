// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "LuaObject.h"

namespace LuaPlus
{
  class LuaTableIterator
  {
  public:
    LuaObject* m_tableObj;   // +0x00
    LuaObject m_keyObj;      // +0x04
    LuaObject m_valueObj;    // +0x18
    bool m_isDone;           // +0x2C
    std::uint8_t m_pad2D[3]; // +0x2D

    /**
     * Binds one table-object iterator view, initializes key/value lane
     * wrappers, and optionally resets to the first `(key, value)` pair.
     */
    LuaTableIterator(LuaObject* tableObj, int doReset);
    LuaTableIterator(
      LuaObject& tableObj,
      int doReset
    )
      : LuaTableIterator(&tableObj, doReset)
    {}
    LuaTableIterator(
      const LuaObject& tableObj,
      int doReset
    )
      : LuaTableIterator(const_cast<LuaObject*>(&tableObj), doReset)
    {}

    /**
     * Destroys iterator-owned key/value object wrappers.
     */
    ~LuaTableIterator();

    /**
     * Resets iteration to the first table entry and updates `m_isDone`.
     */
    bool Reset();

    /**
     * Reports whether the iterator currently references a live entry.
     */
    [[nodiscard]]
    bool IsValid() const;

    /**
     * Boolean validity conversion for iterator loops.
     */
    explicit operator bool() const;

    /**
     * Advances to the next table entry and updates done-state when exhausted.
     */
    bool Next();

    /**
     * Advances to the next table entry and returns this iterator.
     */
    LuaTableIterator& operator++();

    /**
     * Returns the current key object; throws when iteration is exhausted.
     */
    [[nodiscard]]
    LuaObject& GetKey();

    /**
     * Returns the current value object; throws when iteration is exhausted.
     */
    [[nodiscard]]
    LuaObject& GetValue();
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(LuaTableIterator, m_tableObj) == 0x00,
    "LuaTableIterator::m_tableObj offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(offsetof(LuaTableIterator, m_keyObj) == 0x04, "LuaTableIterator::m_keyObj offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(LuaTableIterator, m_valueObj) == 0x18,
    "LuaTableIterator::m_valueObj offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(offsetof(LuaTableIterator, m_isDone) == 0x2C, "LuaTableIterator::m_isDone offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(sizeof(LuaTableIterator) == 0x30, "LuaTableIterator size must be 0x30");
} // namespace LuaPlus
