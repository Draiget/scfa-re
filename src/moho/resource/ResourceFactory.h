// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/utils/NonCopyable.h"
#include <memory>
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/resource/RScmResource.h"

namespace moho
{
  /**
   * The type-erased face of a resource loader. `ResourceManager` keeps its
   * factories keyed on `mResourceType` and drives them through the four slots
   * below; the typed templates underneath forward each one into a typed
   * `*Impl` that a concrete factory fills in.
   */
  class ResourceFactoryBase : private gpg::NonCopyable
  {
  public:
    /**
     * Resolves `mResourceType` / `mPrefetchType`. `ResourceManager:: ActivatePendingFactories` calls it before
     * registering the factory under `mResourceType`.
     */
    virtual void Init() = 0;

    /**
     * Slot 1. `ResourceManager::LoadRequest` calls it with the request's type
     * when nothing was prefetched.
     */
    virtual std::shared_ptr<void> Load(gpg::StrArg path, const gpg::RType* type) = 0;

    /**
     * Slot 2. The prefetch thread calls it with `mPrefetchType`.
     */
    virtual std::shared_ptr<void> Preload(gpg::StrArg path, const gpg::RType* type) = 0;

    /**
     * Slot 3. `ResourceManager::LoadRequest` calls it when the prefetch thread
     * already produced `prefetchData`.
     */
    virtual std::shared_ptr<void> LoadFrom(
      gpg::StrArg path,
      const gpg::RType* type,
      std::shared_ptr<void> prefetchData,
      const gpg::RType* prefetchType
    ) = 0;

    /** What `Load` produces; the manager's registration key (factory +0x04). */
    const gpg::RType* mResourceType = nullptr; // +0x04
    /** What `Preload` produces and `LoadFrom` consumes (factory +0x08). */
    const gpg::RType* mPrefetchType = nullptr; // +0x08

  protected:
    /**
     * Attaches this factory to the resource manager.
     */
    ResourceFactoryBase();

    /**
     * Detaches this factory from the resource manager.
     */
    ~ResourceFactoryBase();
  };

  SCFA_LAYOUT_ASSERT(sizeof(ResourceFactoryBase) == 0x0C, "ResourceFactoryBase size must be 0x0C");

  /**
   * A factory whose prefetch step produces the resource itself: `Preload`
   * defaults to `LoadImpl` and `LoadFrom` hands the prefetched object straight
   * back, so a concrete factory only supplies `LoadImpl`.
   */
  template <class T>
  class ResourceFactory : public ResourceFactoryBase
  {
  public:
    /**
     * Runs the attaching base constructor.
     */
    ResourceFactory() = default;

    /**
     * Both type slots are `T`: the prefetch step produces the resource itself.
     */
    void Init() override
    {
      mPrefetchType = gpg::RTypeOf<T>();
      mResourceType = gpg::RTypeOf<T>();
    }

    std::shared_ptr<void> Load(
      const gpg::StrArg path,
      const gpg::RType*
    ) override
    {
      return LoadImpl(path);
    }

    std::shared_ptr<void> Preload(
      const gpg::StrArg path,
      const gpg::RType*
    ) override
    {
      return PreloadImpl(path);
    }

    std::shared_ptr<void> LoadFrom(
      const gpg::StrArg path,
      const gpg::RType*,
      const std::shared_ptr<void> prefetchData,
      const gpg::RType*
    ) override
    {
      return LoadFromImpl(path, std::static_pointer_cast<T>(prefetchData));
    }

    /** Slot 4, pure here; the concrete factory's loader. */
    virtual std::shared_ptr<T> LoadImpl(gpg::StrArg path) = 0;

    virtual std::shared_ptr<T> PreloadImpl(
      const gpg::StrArg path
    )
    {
      return LoadImpl(path);
    }

    virtual std::shared_ptr<T> LoadFromImpl(
      gpg::StrArg,
      const std::shared_ptr<T> prefetchData
    )
    {
      return prefetchData;
    }
  };

  /**
   * A factory whose prefetch step produces a different object `P` (raw file
   * bytes, say) that `LoadFromImpl` turns into the resource. All three `*Impl`
   * slots are pure.
   */
  template <class T, class P>
  class ResourceFactoryPreload : public ResourceFactoryBase
  {
  public:
    ResourceFactoryPreload() = default;

    void Init() override
    {
      mPrefetchType = gpg::RTypeOf<P>();
      mResourceType = gpg::RTypeOf<T>();
    }

    std::shared_ptr<void> Load(
      const gpg::StrArg path,
      const gpg::RType*
    ) override
    {
      return LoadImpl(path);
    }

    std::shared_ptr<void> Preload(
      const gpg::StrArg path,
      const gpg::RType*
    ) override
    {
      return PreloadImpl(path);
    }

    std::shared_ptr<void> LoadFrom(
      const gpg::StrArg path,
      const gpg::RType*,
      const std::shared_ptr<void> prefetchData,
      const gpg::RType*
    ) override
    {
      return LoadFromImpl(path, std::static_pointer_cast<P>(prefetchData));
    }

    virtual std::shared_ptr<T> LoadImpl(gpg::StrArg path) = 0;
    virtual std::shared_ptr<P> PreloadImpl(gpg::StrArg path) = 0;
    virtual std::shared_ptr<T> LoadFromImpl(gpg::StrArg path, std::shared_ptr<P> prefetchData) = 0;
  };

  class CScmResourceFactory final : public ResourceFactory<RScmResource>
  {
  public:
    CScmResourceFactory() = default;

    ~CScmResourceFactory() = default;

    /**
     * Reads one SCM file and wraps it in an `RScmResource`; files shorter than
     * the 0x30-byte header load as nothing.
     */
    std::shared_ptr<RScmResource> LoadImpl(gpg::StrArg path) override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CScmResourceFactory) == 0x0C, "CScmResourceFactory size must be 0x0C");
} // namespace moho
