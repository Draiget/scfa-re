// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa
{
  class RType;
}

namespace moho
{
  /**
   * RTTI-only intrusive-counted pointer wrapper.
   *
   * Binary layout contract:
   * - one raw pointee lane at +0x00
   * - static `sType` cache lane for reflected descriptor lookup
   */
  /**
   * Intrusive owning pointer for `CountedObject`-derived payloads.
   *
   * The reference counting is not decoration: `moho::SParticle::~SParticle` is a
   * compiler-generated member destructor whose entire body is the string teardown at
   * +0x68 followed by, for each of the two counted pointers at +0x60 and +0x5C
   * (reverse declaration order, as an implicit destructor emits),
   *
   *     lock xadd [ptr+4], -1          ; atomic decrement of CountedObject::mRefCount
   *     jnz  skip                      ; only the thread that saw 1 destroys
   *     call [[ptr]](1)                ; vtable slot 0, scalar deleting destructor
   *
   * which is exactly `ReleaseReferenceAtomic`. That destructor exists only
   * because this template has one, so the counting belongs here and `SParticle`
   * declares no destructor of its own.
   *
   * Every instantiation in the tree (`CParticleTexture`, `IFormationInstance`,
   * `CountedObject` itself) derives from `CountedObject`, so the constraints below
   * are satisfied throughout; they remain as the statement of what this template
   * needs from `T`.
   */
  template <class T>
  struct CountedPtr
  {
    inline static scfa::RType* sType = nullptr;
    T* tex = nullptr;

    CountedPtr() noexcept = default;

    CountedPtr(
      const CountedPtr& other
    ) noexcept
      : tex(other.tex)
    {
      Retain(tex);
    }

    CountedPtr& operator=(
      const CountedPtr& other
    ) noexcept
    {
      if (this != &other) {
        T* const previous = tex;
        tex = other.tex;
        Retain(tex);
        Release(previous); // released last, so self-referential aliases survive
      }
      return *this;
    }

    void reset(
      T* const payload = nullptr
    ) noexcept
    {
      if (tex != payload) {
        T* const previous = tex;
        tex = payload;
        Retain(tex);
        Release(previous);
      }
    }

    ~CountedPtr()
    {
      Release(tex);
      tex = nullptr;
    }

  private:
    static void Retain(
      T* const payload
    ) noexcept
    {
      if constexpr (requires(T* p) { p->AddReferenceAtomic(); }) {
        if (payload != nullptr) {
          payload->AddReferenceAtomic();
        }
      }
    }

    static void Release(
      T* const payload
    ) noexcept
    {
      if constexpr (requires(T* p) { p->ReleaseReferenceAtomic(); }) {
        if (payload != nullptr) {
          (void)payload->ReleaseReferenceAtomic();
        }
      }
    }
  };

  class CountedObject
  {
  public:
    /**
     * Resets this object's vtable to `CountedObject` and optionally deletes `this`.
     */
    virtual ~CountedObject();

    /**
     * Increments intrusive reference count for this object.
     */
    void AddReference() noexcept;

    /**
     * Atomically increments intrusive reference count.
     */
    void AddReferenceAtomic() noexcept;

    /** Decrements intrusive reference count and deletes this object when it reaches zero. */
    [[nodiscard]] bool ReleaseReference() noexcept;

    /** Atomically decrements intrusive reference count and deletes this object when it reaches zero. */
    [[nodiscard]] bool ReleaseReferenceAtomic() noexcept;

  protected:
    /**
     * Initializes the base counted-object lanes and clears reference count.
     */
    CountedObject() noexcept;

  public:
    // Intrusive reference counter used by `CountedPtr<T>`-style ownership paths.
    std::int32_t mRefCount; // +0x04
  };

  SCFA_LAYOUT_ASSERT(offsetof(CountedObject, mRefCount) == 0x04, "CountedObject::mRefCount offset must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(CountedObject) == 0x08, "CountedObject size must be 0x08");
} // namespace moho
