// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/sim/CMersenneTwister.h"

namespace scfa
{
  struct MD5Context;
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  /**
   * Reflection type init for `CRandomStream` (`sizeof = 0x9CC`).
   */
  class CRandomStream
  {
  public:
    static scfa::RType* sType;

    /// MT19937 reference seed the default constructor uses (0x1571).
    static constexpr std::uint32_t kDefaultSeed = 5489u;

    /**
     * Seeds the embedded twister with `kDefaultSeed` and clears the cached
     * gaussian sample state.
     */
    CRandomStream() noexcept;

    /**
     * Seeds the embedded twister state and clears cached gaussian sample state.
     */
    explicit CRandomStream(std::uint32_t seed) noexcept;

    CMersenneTwister twister;      // +0x0000 (mTwister)
    float marsagliaPair;           // +0x09C4 (mMarsagliaPair)
    bool hasMarsagliaPair;         // +0x09C8 (mHasMarsagliaPair)
    std::uint8_t pad_09C9_09CC[3]; // +0x09C9

    /**
     * Returns one uniform random sample in [0,1) from the embedded twister.
     */
    float FRand() noexcept;

    /**
     * Returns one uniform random sample in [lower, upper) from the embedded twister.
     */
    float FRand(float lower, float upper) noexcept;

    /**
     * Hashes twister state words plus gaussian-cache lanes into MD5.
     */
    void Checksum(scfa::MD5Context& md5) const;

    /**
     * Generates a standard-normal random value using Marsaglia polar method
     * with one-value cache in `marsagliaPair/hasMarsagliaPair`.
     */
    float FRandGaussian() noexcept;

    /**
     * Deserializes the embedded MT state, cached gaussian sample, and cache flag.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes the embedded MT state, cached gaussian sample, and cache flag.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(offsetof(CRandomStream, twister) == 0x0000, "CRandomStream::twister offset must be 0x0000");
  SCFA_LAYOUT_ASSERT(
    offsetof(CRandomStream, marsagliaPair) == 0x09C4,
    "CRandomStream::marsagliaPair offset must be 0x09C4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CRandomStream, hasMarsagliaPair) == 0x09C8,
    "CRandomStream::hasMarsagliaPair offset must be 0x09C8"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CRandomStream) == 0x9CC, "CRandomStream size must be 0x9CC");
} // namespace moho
