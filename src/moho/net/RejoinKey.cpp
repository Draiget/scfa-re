// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/net/RejoinKey.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <system_error>

#include "scfa/core/utils/Logging.h"
#include "monocypher.h"
#include "moho/misc/StartupHelpers.h"
#include "platform/OpenFile.h"

namespace moho
{
  namespace
  {
    constexpr std::size_t kSeedBytes = 32u;
    constexpr char kProofLabel[] = "FAF rejoin proof 1";

    std::array<std::uint8_t, 64> sSecretKey{};
    SRejoinPublicKey sPublicKey{};
    bool sHasKey = false;

    [[nodiscard]] std::filesystem::path KeyFilePath()
    {
      if (std::filesystem::path given = CFG_GetArgPath("/rejoinkeyfile"); !given.empty()) {
        return given;
      }
      std::error_code ignored;
      return std::filesystem::temp_directory_path(ignored) / "scfa_rejoin_seat.key";
    }

    void FillRandom(
      std::uint8_t* const out,
      const std::size_t size
    )
    {
      std::random_device source;
      for (std::size_t index = 0; index < size;) {
        const unsigned int word = source();
        for (std::size_t byte = 0; byte < sizeof(word) && index < size; ++byte, ++index) {
          out[index] = static_cast<std::uint8_t>(word >> (byte * 8u));
        }
      }
    }

    void UseSeed(
      std::array<std::uint8_t, kSeedBytes>& seed
    )
    {
      crypto_eddsa_key_pair(sSecretKey.data(), sPublicKey.data(), seed.data());
      crypto_wipe(seed.data(), seed.size());
      sHasKey = true;
    }

    /// What a signature covers: the challenge, the seat and the peer, so it answers nothing else.
    [[nodiscard]] std::array<std::uint8_t, sizeof(kProofLabel) + sizeof(SRejoinNonce) + 8u> ProofMessage(
      const SRejoinNonce& nonce,
      const int source,
      const int peerIndex
    )
    {
      std::array<std::uint8_t, sizeof(kProofLabel) + sizeof(SRejoinNonce) + 8u> message{};
      std::uint8_t* out = message.data();
      std::memcpy(out, kProofLabel, sizeof(kProofLabel));
      out += sizeof(kProofLabel);
      std::memcpy(out, nonce.data(), nonce.size());
      out += nonce.size();
      const std::int32_t numbers[2] = {source, peerIndex};
      std::memcpy(out, numbers, sizeof(numbers));
      return message;
    }
  } // namespace

  bool REJOIN_CreateKey()
  {
    sHasKey = false;
    std::array<std::uint8_t, kSeedBytes> seed{};
    FillRandom(seed.data(), seed.size());

    const std::filesystem::path path = KeyFilePath();
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write(reinterpret_cast<const char*>(seed.data()), static_cast<std::streamsize>(seed.size()));
    file.close();
    if (!file) {
      scfa::Warnf("REJOIN: cannot write the seat's key to %s; this seat cannot rejoin", DISK_PathText(path).c_str());
      crypto_wipe(seed.data(), seed.size());
      return false;
    }
    UseSeed(seed);
    return true;
  }

  bool REJOIN_LoadKey()
  {
    sHasKey = false;
    const std::filesystem::path path = KeyFilePath();
    std::ifstream file(path, std::ios::binary);
    if (!file) {
      scfa::Warnf("REJOIN: this computer has no key for that seat (%s)", DISK_PathText(path).c_str());
      return false;
    }
    std::array<std::uint8_t, kSeedBytes> seed{};
    if (!file.read(reinterpret_cast<char*>(seed.data()), static_cast<std::streamsize>(seed.size()))) {
      scfa::Warnf("REJOIN: the seat's key file %s is damaged", DISK_PathText(path).c_str());
      return false;
    }
    UseSeed(seed);
    return true;
  }

  bool REJOIN_HasKey()
  {
    return sHasKey;
  }

  const SRejoinPublicKey& REJOIN_PublicKey()
  {
    return sPublicKey;
  }

  SRejoinNonce REJOIN_MakeNonce()
  {
    SRejoinNonce nonce{};
    FillRandom(nonce.data(), nonce.size());
    return nonce;
  }

  SRejoinSignature REJOIN_SignChallenge(
    const SRejoinNonce& nonce,
    const int source,
    const int peerIndex
  )
  {
    const auto message = ProofMessage(nonce, source, peerIndex);
    SRejoinSignature signature{};
    crypto_eddsa_sign(signature.data(), sSecretKey.data(), message.data(), message.size());
    return signature;
  }

  bool REJOIN_CheckProof(
    const SRejoinPublicKey& key,
    const SRejoinNonce& nonce,
    const int source,
    const int peerIndex,
    const SRejoinSignature& signature
  )
  {
    const auto message = ProofMessage(nonce, source, peerIndex);
    return crypto_eddsa_check(signature.data(), key.data(), message.data(), message.size()) == 0;
  }
} // namespace moho
