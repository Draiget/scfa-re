// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Our relayed-candidate pairing rule: a relayed candidate on a public address is not paired with a remote's private,
// loopback, link-local or unspecified address, since coturn deletes the whole allocation when its send to an address it
// can't route fails. The rule is ours, carried as
// dependencies/patches/libjuice_1_7_6_scfa_skip_private_relay_pairs.patch because the pairing happens inside libjuice.
// Addresses are built from their bytes: the repository takes no LAN address as a dotted literal.
#include "platform/PlatformDefines.h"

#if SCFA_PLATFORM_WINDOWS
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netinet/in.h>
#include <sys/socket.h>
#endif

#include <cstdint>
#include <cstring>
#include <initializer_list>

#include <gtest/gtest.h>

// The rule's two C functions, which our patch adds to libjuice's src/addr.c (src/addr.h isn't a public header).
extern "C" bool addr_is_private(const sockaddr* sa);
extern "C" bool addr_relay_can_reach(const sockaddr* relayed, const sockaddr* remote);

namespace
{
  sockaddr_storage V4(
    const std::uint8_t a,
    const std::uint8_t b,
    const std::uint8_t c,
    const std::uint8_t d
  )
  {
    sockaddr_storage ss{};
    auto* sin = reinterpret_cast<sockaddr_in*>(&ss);
    sin->sin_family = AF_INET;
    sin->sin_port = htons(3478);
    const std::uint8_t bytes[4] = {a, b, c, d};
    std::memcpy(&sin->sin_addr, bytes, sizeof(bytes));
    return ss;
  }

  sockaddr_storage V6(
    const std::initializer_list<std::uint8_t> leading,
    const std::initializer_list<std::uint8_t> trailing = {}
  )
  {
    sockaddr_storage ss{};
    auto* sin6 = reinterpret_cast<sockaddr_in6*>(&ss);
    sin6->sin6_family = AF_INET6;
    sin6->sin6_port = htons(3478);
    std::uint8_t bytes[16] = {};
    std::size_t i = 0;
    for (const std::uint8_t b : leading) {
      bytes[i++] = b;
    }
    i = 16 - trailing.size();
    for (const std::uint8_t b : trailing) {
      bytes[i++] = b;
    }
    std::memcpy(&sin6->sin6_addr, bytes, sizeof(bytes));
    return ss;
  }

  // ::ffff:a.b.c.d
  sockaddr_storage V4Mapped(
    const std::uint8_t a,
    const std::uint8_t b,
    const std::uint8_t c,
    const std::uint8_t d
  )
  {
    return V6({}, {0xFF, 0xFF, a, b, c, d});
  }

  const sockaddr* Sa(
    const sockaddr_storage& ss
  )
  {
    return reinterpret_cast<const sockaddr*>(&ss);
  }

  bool Pairs(
    const sockaddr_storage& relayed,
    const sockaddr_storage& remote
  )
  {
    return addr_relay_can_reach(Sa(relayed), Sa(remote));
  }
} // namespace

TEST(
  RelayPairing,
  PrivateRangesAndTheirEdges
)
{
  for (const sockaddr_storage& ss :
       {V4(10, 0, 0, 5),
        V4(10, 255, 255, 255),
        V4(172, 16, 0, 1),
        V4(172, 31, 255, 254),
        V4(192, 168, 1, 100),
        V4(100, 64, 0, 1),
        V4(100, 127, 255, 254),
        V4(127, 0, 0, 1),
        V4(169, 254, 10, 20),
        V4(0, 0, 0, 0),
        V6({0xFD, 0x00}, {0x01}),
        V6({0xFC, 0x00}, {0x01}),
        V6({0xFE, 0x80}, {0x01}),
        V6({}, {0x01}),
        V6({}),
        V4Mapped(192, 168, 1, 100),
        V4Mapped(127, 0, 0, 1)}) {
    EXPECT_TRUE(addr_is_private(Sa(ss)));
  }
  // Just outside each range, and the documentation ranges, which stand for public addresses here.
  for (const sockaddr_storage& ss :
       {V4(11, 0, 0, 1),
        V4(172, 15, 255, 255),
        V4(172, 32, 0, 1),
        V4(192, 169, 0, 1),
        V4(100, 63, 255, 255),
        V4(100, 128, 0, 1),
        V4(203, 0, 113, 10),
        V4(198, 51, 100, 7),
        V6({0x20, 0x01, 0x0D, 0xB8}, {0x01}),
        V6({0xFE, 0x00}, {0x01}),
        V4Mapped(203, 0, 113, 10)}) {
    EXPECT_FALSE(addr_is_private(Sa(ss)));
  }
}

TEST(
  RelayPairing,
  PublicRelaySkipsPrivateRemotes
)
{
  const sockaddr_storage relay = V4(203, 0, 113, 10);
  EXPECT_TRUE(Pairs(relay, V4(198, 51, 100, 7)));   // the peer's server-reflexive or relayed address
  EXPECT_FALSE(Pairs(relay, V4(192, 168, 1, 100))); // the peer's LAN host candidate
  EXPECT_FALSE(Pairs(relay, V4(10, 0, 0, 5)));
  EXPECT_FALSE(Pairs(relay, V4(172, 20, 0, 3)));
  EXPECT_FALSE(Pairs(relay, V4(100, 64, 0, 1))); // carrier-grade NAT, or a VPN in that range
  EXPECT_FALSE(Pairs(relay, V4(127, 0, 0, 1)));
  EXPECT_FALSE(Pairs(relay, V4(169, 254, 10, 20)));

  const sockaddr_storage relay6 = V6({0x20, 0x01, 0x0D, 0xB8}, {0x01});
  EXPECT_TRUE(Pairs(relay6, V6({0x20, 0x01, 0x0D, 0xB8}, {0x02})));
  EXPECT_FALSE(Pairs(relay6, V6({0xFD, 0x00}, {0x01})));
  EXPECT_FALSE(Pairs(relay6, V6({0xFE, 0x80}, {0x01})));
  EXPECT_FALSE(Pairs(relay6, V6({}, {0x01})));
  EXPECT_FALSE(Pairs(relay6, V4Mapped(192, 168, 1, 100)));
  EXPECT_TRUE(Pairs(relay6, V4Mapped(203, 0, 113, 20)));
}

TEST(
  RelayPairing,
  PrivateRelayPairsWithEverything
)
{
  // A TURN server on the LAN or on loopback (the tests' own) reaches private addresses.
  for (const sockaddr_storage& relay : {V4(127, 0, 0, 1), V4(192, 168, 1, 2), V4(10, 1, 2, 3)}) {
    EXPECT_TRUE(Pairs(relay, V4(192, 168, 1, 100)));
    EXPECT_TRUE(Pairs(relay, V4(127, 0, 0, 1)));
    EXPECT_TRUE(Pairs(relay, V4(198, 51, 100, 7)));
  }
  EXPECT_TRUE(Pairs(V6({0xFD, 0x00}, {0x02}), V6({0xFD, 0x00}, {0x01})));
}

TEST(
  RelayPairing,
  FamiliesNeverMix
)
{
  EXPECT_FALSE(Pairs(V4(203, 0, 113, 10), V6({0x20, 0x01, 0x0D, 0xB8}, {0x01})));
  EXPECT_FALSE(Pairs(V6({0x20, 0x01, 0x0D, 0xB8}, {0x01}), V4(198, 51, 100, 7)));
  EXPECT_FALSE(Pairs(V4(127, 0, 0, 1), V6({}, {0x01})));
}
