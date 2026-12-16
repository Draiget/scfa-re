// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include "legacy/containers/Set.h"
#include "legacy/containers/Map.h"
#include <cstdint>

#include <memory>
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/misc/WeakObject.h"

namespace scfa::gal
{
  class Effect;
  class EffectTechnique;
} // namespace scfa::gal

namespace moho
{
  class CD3DDevice;
  class ID3DTextureSheet;

  /**
   * Added in our engine implementation, set by the map editor before the device loads its effects: FAF's `mesh.fx`
   * gets the editor's outline techniques appended (`EditorOutline`, `EditorOutlineAlpha`: the model's front faces
   * pushed out along their normals by a share of their distance to the camera, in the instance's colour, over
   * everything; `EditorPropOver`: the prop drawn again over the shell's middle, so a rim stays). Off in the game.
   */
  extern bool ren_EditorMeshOutline;

  /**
   * The weak-reference head at +0x00 is `ShaderVar::mEffectLink`'s chain: an
   * effect going away clears every shader var still bound to it.
   */
  class CD3DEffect : public WeakObject
  {
  public:
    template <typename NodeT>
    struct TreeMap
    {
      void* mAllocatorProxy; // +0x00
      NodeT* mHead;          // +0x04
      std::uint32_t mSize;   // +0x08
    };

    class Technique
    {
    public:
      class Implementation final
      {
      public:
        // The two annotation trees. Node geometry names both element types: the
        // integer node is 0x30 with the colour byte at +0x2C, so its value is
        // `pair<const fa::string, std::int32_t>` (the key's `_Bx` at node+0x10,
        // the int at node+0x28); the string node is 0x48 with the colour at
        // +0x44, so its value is `pair<const fa::string, fa::string>`.
        using IntAnnotationTree = fa::map<fa::string, std::int32_t>;
        using StringAnnotationTree = fa::map<fa::string, fa::string>;

        SCFA_LAYOUT_ASSERT(
          sizeof(IntAnnotationTree) == 0x0C,
          "CD3DEffect::Technique::Implementation::IntAnnotationTree size must be 0x0C"
        );
        SCFA_LAYOUT_ASSERT(
          sizeof(StringAnnotationTree) == 0x0C,
          "CD3DEffect::Technique::Implementation::StringAnnotationTree size must be 0x0C"
        );

        /**
         * Initializes one technique implementation lane with empty annotation trees.
         */
        Implementation();

        /**
         * Initializes one implementation lane and copies one lane-name string.
         */
        explicit Implementation(const fa::string& implementationName);

        /**
         * Destroys both annotation trees and releases the implementation name.
         */
        ~Implementation();

        /**
         * Copies the lane name and both annotation maps from another implementation.
         */
        Implementation& operator=(const Implementation& other);

        /**
         * Looks up one integer annotation by key and writes the found value.
         */
        [[nodiscard]] bool TryGetIntegerAnnotation(const fa::string& annotationName, std::int32_t* outValue) const;

        /**
         * Looks up one string annotation by key and copies the stored value.
         */
        [[nodiscard]] bool TryGetStringAnnotation(const fa::string& annotationName, fa::string* outValue) const;

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunnecessary-virtual-specifier"
        virtual void UnknownVirtualSlot();
#pragma clang diagnostic pop

      public:
        fa::string mName;                        // +0x04
        IntAnnotationTree mIntegerAnnotations;   // +0x20
        StringAnnotationTree mStringAnnotations; // +0x2C
      };

      // Every offset below is a direct store in the constructor: mov [esi], bl
      // mName.bx +0x08 mov [esi+18h], ebx
      // mName.mySize mov [esi+1Ch], 0Fh                             mName.myRes
      // mov [esi+24h], eax / mov [esi+28h], ebx        integer tree head, size
      // mov [esi+30h], eax / mov [esi+34h], ebx        string tree head, size
      // The 0x38 stride is corroborated by the lane arithmetic.
      SCFA_LAYOUT_ASSERT(
        offsetof(Implementation, mName) == 0x04,
        "CD3DEffect::Technique::Implementation::mName offset must be 0x04"
      );
      SCFA_LAYOUT_ASSERT(
        offsetof(Implementation, mIntegerAnnotations) == 0x20,
        "CD3DEffect::Technique::Implementation::mIntegerAnnotations offset must be 0x20"
      );
      SCFA_LAYOUT_ASSERT(
        offsetof(Implementation, mStringAnnotations) == 0x2C,
        "CD3DEffect::Technique::Implementation::mStringAnnotations offset must be 0x2C"
      );
      SCFA_LAYOUT_ASSERT(sizeof(Implementation) == 0x38, "CD3DEffect::Technique::Implementation size must be 0x38");

      /**
       * Initializes one technique with name text and three implementation lanes.
       */
      explicit Technique(const fa::string& techniqueName);

      /**
       * Destroys all implementation lanes and releases the technique name.
       */
      virtual ~Technique();

      /**
       * Finalizes one technique so all three fidelity implementation lanes are valid.
       */
      void FinalizeMissingImplementations();

    public:
      fa::string mName;                                                                        // +0x04
      Implementation mImplementations[3]; // +0x20, one per fidelity
    };

    /**
     * The whole `Technique` is the element and its name is the key, which is
     * why the node is 0xD8 rather than a pair's worth of bytes: `_Lbound` reads
     * the node's key at `node+0x10`, four past the value start, because
     * `Technique` is polymorphic and its `mName` follows the vptr. Colour and
     * nil sit at `+0xD4`/`+0xD5`, so the node is links (0x0C) plus the 0xC8
     * element plus two bytes, rounded to 0xD8.
     */
    struct TechniqueNameLess
    {
      [[nodiscard]] static bool operator()(
        const Technique& lhs,
        const Technique& rhs
      )
      {
        return lhs.mName < rhs.mName;
      }
    };

    using TechniqueSet = fa::set<Technique, TechniqueNameLess>;

    SCFA_LAYOUT_ASSERT(sizeof(TechniqueSet) == 0x0C, "CD3DEffect::TechniqueSet size must be 0x0C");
    SCFA_LAYOUT_ASSERT(sizeof(Technique) == 0xC8, "CD3DEffect::Technique size must be 0xC8");

    /**
     * Initializes one effect object with empty technique tree, metadata strings,
     * and cleared gal effect handles.
     */
    CD3DEffect();

    /**
     * Releases effect/technique shared handles, tears down technique definitions,
     * and unlinks all attached callback links.
     */
    ~CD3DEffect();

    /**
     * Console command handler that forwards one integer sample count to the
     * active D3D device anti-aliasing slot.
     */
    static void CON_d3d_AntiAliasingSamples(const fa::vector<fa::string>& args);

    /**
     * Loads one effect source file, merges compatibility preamble state, creates
     * the gal effect handle, and rebuilds technique fidelity definitions.
     */
    [[nodiscard]] bool InitEffectFromFile(const char* effectFilePath);

    /**
     * Queries the current effect for all valid techniques and appends their names.
     */
    void EnumerateValidTechniques(fa::vector<fa::string>& outTechniqueNames);

    /**
     * Resolves one fidelity-definition node by technique name, returning the
     * tree sentinel when no exact match exists.
     */
    [[nodiscard]] TechniqueSet::iterator GetFidelityDefinitions(const Technique& technique);

    /**
     * Selects one technique on the backing gal effect, using the current
     * fidelity lane when the definition tree contains it.
     */
    void SetTechnique(const char* techniqueName);

    /**
     * Reads one integer annotation from one implementation technique lane.
     */
    [[nodiscard]] bool
    GetImplAnnotation(std::int32_t* outValue, const fa::string& implementationName, const fa::string& annotationName);

    /**
     * Returns one integer annotation for the selected technique/fidelity lane,
     * resolving from implementation annotation when cache is missing.
     */
    [[nodiscard]] std::int32_t
    GetIntegerAnnotation(const fa::string& techniqueName, const fa::string& annotationName, std::int32_t defaultValue);

    /**
     * Reads one string annotation from one implementation technique lane.
     */
    [[nodiscard]] bool
    GetImplAnnotation(fa::string* outValue, const fa::string& implementationName, const fa::string& annotationName);

    /**
     * Returns one string annotation for the selected technique/fidelity lane,
     * resolving from implementation annotation when cache is missing.
     */
    [[nodiscard]] fa::string GetStringAnnotation(
      const fa::string& techniqueName,
      const fa::string& annotationName,
      const fa::string& defaultValue
    );

    /**
     * Returns a new reference to the gal effect.
     */
    [[nodiscard]] std::shared_ptr<scfa::gal::Effect> GetBaseEffect();

    /**
     * Resolves one effect variable by name and binds one texture handle (or
     * clears the slot when texture is null).
     */
    void SetTexture(const char* variableName, std::shared_ptr<ID3DTextureSheet> texture);

  public:
    TechniqueSet mTechniques;                                       // +0x04
    fa::string mName;                                               // +0x10
    fa::string mFile;                                               // +0x2C
    std::shared_ptr<scfa::gal::Effect> mEffect;                     // +0x48
    std::shared_ptr<scfa::gal::EffectTechnique> mCurrentTechnique;  // +0x50
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DEffect::Technique::Implementation, mName) == 0x04,
    "CD3DEffect::Technique::Implementation::mName offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DEffect::Technique::Implementation, mIntegerAnnotations) == 0x20,
    "CD3DEffect::Technique::Implementation::mIntegerAnnotations offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DEffect::Technique::Implementation, mStringAnnotations) == 0x2C,
    "CD3DEffect::Technique::Implementation::mStringAnnotations offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(CD3DEffect::Technique::Implementation) == 0x38,
    "CD3DEffect::Technique::Implementation size must be 0x38"
  );

  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DEffect::Technique, mName) == 0x04,
    "CD3DEffect::Technique::mName offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DEffect::Technique, mImplementations) == 0x20,
    "CD3DEffect::Technique::mImplementations offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CD3DEffect::Technique) == 0xC8, "CD3DEffect::Technique size must be 0xC8");

  SCFA_LAYOUT_ASSERT(offsetof(CD3DEffect, mTechniques) == 0x04, "CD3DEffect::mTechniques offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DEffect, mName) == 0x10, "CD3DEffect::mName offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DEffect, mFile) == 0x2C, "CD3DEffect::mFile offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DEffect, mEffect) == 0x48, "CD3DEffect::mEffect offset must be 0x48");
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DEffect, mCurrentTechnique) == 0x50,
    "CD3DEffect::mCurrentTechnique offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CD3DEffect) == 0x58, "CD3DEffect size must be 0x58");
} // namespace moho
