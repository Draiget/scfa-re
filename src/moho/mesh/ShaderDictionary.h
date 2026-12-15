// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

#include "legacy/containers/Map.h"
#include "legacy/containers/Set.h"
#include "legacy/containers/String.h"

namespace moho
{
  /**
   * Polymorphic global shader-remap dictionary used by mesh material creation.
   * The modern code exposes the same object as a Meyer's singleton; the C++
   * runtime emits the equivalent atexit destructor registration automatically.
   *
   * Binary identity:
   */
  class ShaderDictionary
  {
  public:
    /**
     * Initializes the shader remap dictionary with all built-in legacy-annotation -> modern-name aliases used by legacy
     * mesh assets.
     */
    ShaderDictionary();

    virtual ~ShaderDictionary();

    ShaderDictionary(const ShaderDictionary&) = delete;
    ShaderDictionary& operator=(const ShaderDictionary&) = delete;
    ShaderDictionary(ShaderDictionary&&) = delete;
    ShaderDictionary& operator=(ShaderDictionary&&) = delete;

    /**
     * Returns the process-wide shader dictionary instance.
     */
    [[nodiscard]] static ShaderDictionary& Instance() noexcept;

    /**
     * The modern name `requestedShaderName` remaps to, or null when the
     * dictionary does not know it.
     */
    [[nodiscard]] const fa::string* Lookup(const fa::string& requestedShaderName) const;

    /**
     * Whether `shaderName` is one of the names a lookup warns about. Nothing in this binary ever puts a name in that
     * set, so the warning `ResolveShaderAnnotationName` guards with this never fires.
     */
    [[nodiscard]] bool IsDeprecated(const fa::string& shaderName) const;

    /**
     * Writes one remap pair into the dictionary, stamping the resulting
     * entry with the current generation marker.
     */
    void AssignRemap(const fa::string& legacyShaderName, const fa::string& remappedShaderName);

  private:
    /**
     * The names a lookup warns about. Node 0x2C -- the constructor's header
     * allocation marks nil at `+0x29`, so the value is the bare 0x1C key with
     * colour/nil at `+0x28`/`+0x29`, which is a set and not a map. Never
     * inserted into anywhere in this binary.
     */
    fa::set<fa::string> mDeprecatedNames{}; // +0x04

    /**
     * Legacy annotation -> modern shader name. Node 0x48 -- its header
     * allocation marks nil at `+0x45`, so the pair at `node+0x0C` is 0x38, two
     * 0x1C strings. `ResolveShaderAnnotationName` reads the mapped name at
     * `node+0x28`, which is exactly `pair::second`.
     */
    fa::map<fa::string, fa::string> mRemaps{}; // +0x10

    SCFA_LAYOUT_ASSERT(sizeof(fa::set<fa::string>) == 0x0C, "the legacy set head is 0x0C");
    SCFA_LAYOUT_ASSERT(sizeof(fa::map<fa::string, fa::string>) == 0x0C, "the legacy map head is 0x0C");
  };

  SCFA_LAYOUT_ASSERT(sizeof(ShaderDictionary) == 0x1C, "ShaderDictionary size must be 0x1C");

  /**
   * Resolves one shader annotation through the shader remap dictionary, falling back to the caller-provided text (or
   * the constant "Unit" when empty).
   */
  [[nodiscard]] fa::string ResolveShaderAnnotationName(const fa::string& shaderName);
} // namespace moho
