// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later

// What the router does for a link to another player never costs a game this player hosts its port: our patch of libplum
// (dependencies/patches/libplum_scfa_temporary_only.patch), with scripted routers and no network.

#include <gtest/gtest.h>

#include <chrono>
#include <functional>
#include <thread>

#include "RouterClientProbe.h"

extern "C" void probe_sleep()
{
  std::this_thread::sleep_for(std::chrono::milliseconds(5));
}

namespace
{
  using Clock = std::chrono::steady_clock;
  constexpr int kHosted = 20000;
  constexpr int kLink = 20001;
  constexpr int kRefused = 20002;

  class RouterClient : public testing::TestWithParam<router_answer>
  {
  protected:
    void TearDown() override
    {
      End();
    }

    void Begin(
      router_script script
    )
    {
      script.refused = kRefused;
      client = probe_begin(&script);
      ASSERT_NE(client, nullptr);
    }

    void End()
    {
      if (client != nullptr) {
        probe_end(client);
        client = nullptr;
      }
    }

    /**
     * The state of `id` once it is no longer waiting, or after 10 s.
     */
    port_state Settled(
      const int id
    )
    {
      const auto until = Clock::now() + std::chrono::seconds(10);
      while (probe_state(client, id) == PORT_WAITS && Clock::now() < until) {
        probe_sleep();
      }
      return probe_state(client, id);
    }

    void* client = nullptr;
  };
} // namespace

TEST_P(
  RouterClient,
  APortThatPcpDeniesALinkFailsAlone
)
{
  Begin({.pcp_link = GetParam()});
  const int link = probe_add(client, kLink, 1);
  const int refused = probe_add(client, kRefused, 1);
  const int hosted = probe_add(client, kHosted, 0);
  ASSERT_EQ(probe_start(client), 0);
  EXPECT_EQ(Settled(refused), PORT_FAILED);
  EXPECT_EQ(Settled(hosted), PORT_BY_PCP);
  EXPECT_EQ(Settled(link), PORT_BY_PCP);
  EXPECT_EQ(probe_ended(), 0);
}

TEST_P(
  RouterClient,
  APortThatUpnpDeniesALinkFailsAlone
)
{
  Begin({.pcp_link = ROUTER_REFUSES, .pcp_hosted = ROUTER_REFUSES, .upnp_link = GetParam()});
  const int refused = probe_add(client, kRefused, 1);
  const int hosted = probe_add(client, kHosted, 0);
  ASSERT_EQ(probe_start(client), 0);
  EXPECT_EQ(Settled(hosted), PORT_BY_UPNP);
  EXPECT_EQ(Settled(refused), PORT_FAILED);
}

TEST_P(
  RouterClient,
  UpnpIsAskedWhenPcpServesNobody
)
{
  Begin({.pcp_link = GetParam()});
  const int refused = probe_add(client, kRefused, 1);
  ASSERT_EQ(probe_start(client), 0);
  EXPECT_EQ(Settled(refused), PORT_BY_UPNP);
}

TEST_P(
  RouterClient,
  ALinkThatCannotBeRemovedKeepsNobodyElseWaiting
)
{
  Begin({.link_removal = GetParam()});
  const int link = probe_add(client, kLink, 1);
  const int hosted = probe_add(client, kHosted, 0);
  ASSERT_EQ(probe_start(client), 0);
  ASSERT_EQ(Settled(hosted), PORT_BY_PCP);
  probe_remove(client, link);
  const auto until = Clock::now() + std::chrono::seconds(10);
  while (probe_state(client, link) != PORT_GONE && Clock::now() < until) {
    probe_sleep();
  }
  EXPECT_EQ(probe_state(client, link), PORT_GONE);
  EXPECT_EQ(probe_state(client, hosted), PORT_BY_PCP);
  EXPECT_EQ(probe_ended(), 0);
}

TEST_P(
  RouterClient,
  TheHostedGamesPortIsRemovedAtTheEndAllTheSame
)
{
  Begin({.link_removal = GetParam()});
  const int link = probe_add(client, kLink, 1);
  const int hosted = probe_add(client, kHosted, 0);
  ASSERT_EQ(probe_start(client), 0);
  ASSERT_EQ(Settled(hosted), PORT_BY_PCP);
  probe_remove(client, link);
  probe_remove(client, hosted);
  End();
  EXPECT_EQ(probe_hosted_unmaps(), 1);
}

INSTANTIATE_TEST_SUITE_P(
  Denies,
  RouterClient,
  testing::Values(ROUTER_SILENT, ROUTER_REFUSES),
  [](const testing::TestParamInfo<router_answer>& info) {
    return info.param == ROUTER_SILENT ? "Silent" : "Refuses";
  }
);

// The search for a router takes seconds where none answers; the program's end and the next game don't wait for it.
TEST_F(
  RouterClient,
  AStopEndsTheSearchForARouter
)
{
  for (const int wait : {0, 1, 5, 100}) {
    Begin({.search_ms = 30000});
    const int link = probe_add(client, kLink, 1);
    ASSERT_EQ(probe_start(client), 0);
    std::this_thread::sleep_for(std::chrono::milliseconds(wait));
    probe_remove(client, link);
    const auto asked = Clock::now();
    End();
    EXPECT_LT(Clock::now() - asked, std::chrono::seconds(10)) << "stopped after " << wait << " ms";
  }
}
