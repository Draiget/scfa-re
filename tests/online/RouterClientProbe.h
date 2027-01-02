// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// RouterClientProbe.c for RouterClientTests.cpp.

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
  ROUTER_AGREES,
  ROUTER_SILENT,
  ROUTER_REFUSES
} router_answer;
typedef enum
{
  PORT_GONE,
  PORT_WAITS,
  PORT_FAILED,
  PORT_BY_PCP,
  PORT_BY_UPNP
} port_state;

typedef struct
{
  int search_ms;              // how long each search for a router takes
  int refused;                // the link's port that `pcp_link` is for; PCP agrees to the other links
  router_answer pcp_link;     // PCP, asked for that port
  router_answer pcp_hosted;   // PCP, asked for a hosted game's port
  router_answer upnp_link;    // UPnP, asked for a link's port; it agrees to a hosted game's
  router_answer link_removal; // either, asked to remove a link's port
} router_script;

void* probe_begin(const router_script* answers);
int probe_add(void* client, int port, int temporary);
int probe_start(void* client);
void probe_remove(void* client, int id);
port_state probe_state(void* client, int id);
int probe_ended(void);
int probe_hosted_unmaps(void);
void probe_end(void* client);

// Defined by the test: a few milliseconds.
void probe_sleep(void);

#ifdef __cplusplus
}
#endif
