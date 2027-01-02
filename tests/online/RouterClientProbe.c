// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later

// libplum's client as we patch it, with two routers that answer as a test tells them to (RouterClientTests.cpp). The
// client is compiled here once more, so that it calls these in place of the library's PCP and UPnP.

#include "scfa_plum_names.h"

#undef client_create
#undef client_destroy
#undef client_start
#undef client_add_mapping
#undef client_get_mapping
#undef client_remove_mapping
#undef client_run
#undef client_run_protocol
#undef client_interrupt
#undef client_thread_entry
#define client_create probe_client_create
#define client_destroy probe_client_destroy
#define client_start probe_client_start
#define client_add_mapping probe_client_add_mapping
#define client_get_mapping probe_client_get_mapping
#define client_remove_mapping probe_client_remove_mapping
#define client_run probe_client_run
#define client_run_protocol probe_client_run_protocol
#define client_interrupt probe_client_interrupt
#define client_thread_entry probe_client_thread_entry

#undef pcp_init
#undef pcp_cleanup
#undef pcp_discover
#undef pcp_map
#undef pcp_unmap
#undef pcp_idle
#undef pcp_interrupt
#undef upnp_init
#undef upnp_cleanup
#undef upnp_discover
#undef upnp_map
#undef upnp_unmap
#undef upnp_idle
#undef upnp_interrupt
#define pcp_init probe_init
#define pcp_cleanup probe_cleanup
#define pcp_discover probe_discover
#define pcp_map probe_pcp_map
#define pcp_unmap probe_pcp_unmap
#define pcp_idle probe_idle
#define pcp_interrupt probe_interrupt
#define upnp_init probe_init
#define upnp_cleanup probe_cleanup
#define upnp_discover probe_discover
#define upnp_map probe_upnp_map
#define upnp_unmap probe_upnp_unmap
#define upnp_idle probe_idle
#define upnp_interrupt probe_interrupt

#include "client.c"

#include "RouterClientProbe.h"

static router_script script;
static atomic(int) ended;         // protocols given up
static atomic(int) hosted_unmaps; // times a router was asked to remove a hosted game's port
static atomic(bool) hard_stop;

int probe_init(
  protocol_state_t* state
)
{
  (void)state;
  return PROTOCOL_ERR_SUCCESS;
}

int probe_cleanup(
  protocol_state_t* state
)
{
  (void)state;
  atomic_store(&ended, atomic_load(&ended) + 1);
  return PROTOCOL_ERR_SUCCESS;
}

// As the library's two: a soft interrupt doesn't end the search.
int probe_discover(
  protocol_state_t* state,
  timediff_t duration
)
{
  (void)state;
  (void)duration;
  const timestamp_t end = current_timestamp() + script.search_ms;
  while (current_timestamp() < end) {
    if (atomic_load(&hard_stop))
      return PROTOCOL_ERR_INTERRUPTED;
    probe_sleep();
  }
  return PROTOCOL_ERR_SUCCESS;
}

static int answer(
  int err,
  plum_mapping_protocol_t by,
  const struct client_mapping* mapping,
  protocol_map_output_t* output
)
{
  if (err != PROTOCOL_ERR_SUCCESS)
    return err;
  memset(output, 0, sizeof(*output));
  output->state = PROTOCOL_MAP_STATE_SUCCESS;
  output->mapping_protocol = by;
  output->refresh_timestamp = current_timestamp() + 600000;
  return addr_set(AF_INET, "203.0.113.9", mapping->internal_port, &output->external_addr) < 0 ? PROTOCOL_ERR_UNKNOWN
                                                                                              : PROTOCOL_ERR_SUCCESS;
}

static int code(
  router_answer a
)
{
  return a == ROUTER_AGREES ? PROTOCOL_ERR_SUCCESS
    : a == ROUTER_SILENT    ? PROTOCOL_ERR_TIMEOUT
                            : PROTOCOL_ERR_PROTOCOL_FAILED;
}

int probe_pcp_map(
  protocol_state_t* state,
  const struct client_mapping* mapping,
  protocol_map_output_t* output,
  timediff_t duration
)
{
  (void)state;
  (void)duration;
  const router_answer a = !mapping->temporary_only ? script.pcp_hosted
    : mapping->internal_port == script.refused     ? script.pcp_link
                                                   : ROUTER_AGREES;
  return answer(code(a), PLUM_MAPPING_PROTOCOL_PCP, mapping, output);
}

int probe_upnp_map(
  protocol_state_t* state,
  const struct client_mapping* mapping,
  protocol_map_output_t* output,
  timediff_t duration
)
{
  (void)state;
  (void)duration;
  return answer(
    mapping->temporary_only ? code(script.upnp_link) : PROTOCOL_ERR_SUCCESS, PLUM_MAPPING_PROTOCOL_UPNP, mapping, output
  );
}

int probe_pcp_unmap(
  protocol_state_t* state,
  const struct client_mapping* mapping,
  timediff_t duration
)
{
  (void)state;
  (void)duration;
  if (mapping->temporary_only)
    return code(script.link_removal);
  atomic_store(&hosted_unmaps, atomic_load(&hosted_unmaps) + 1);
  return PROTOCOL_ERR_SUCCESS;
}

int probe_upnp_unmap(
  protocol_state_t* state,
  const struct client_mapping* mapping,
  timediff_t duration
)
{
  return probe_pcp_unmap(state, mapping, duration);
}

int probe_idle(
  protocol_state_t* state,
  timediff_t duration
)
{
  (void)state;
  (void)duration;
  probe_sleep();
  return PROTOCOL_ERR_TIMEOUT;
}

int probe_interrupt(
  protocol_state_t* state,
  bool hard
)
{
  (void)state;
  if (hard)
    atomic_store(&hard_stop, true);
  return PROTOCOL_ERR_SUCCESS;
}

void* probe_begin(
  const router_script* answers
)
{
  script = *answers;
  atomic_store(&ended, 0);
  atomic_store(&hosted_unmaps, 0);
  atomic_store(&hard_stop, false);
  // As plum_init, which makes a client of its own.
  plum_log_init();
  plum_random_init();
  dummytls_init();
  client_t* client = client_create();
  if (client) {
    client->discover_timeout = 3000;
    client->mapping_timeout = 3000;
    client->recheck_period = 600000;
  }
  return client;
}

int probe_add(
  void* client,
  int port,
  int temporary
)
{
  plum_mapping_t mapping;
  memset(&mapping, 0, sizeof(mapping));
  mapping.protocol = PLUM_IP_PROTOCOL_UDP;
  mapping.internal_port = (uint16_t)port;
  mapping.temporary_only = temporary;
  return client_add_mapping(client, &mapping, NULL);
}

int probe_start(
  void* client
)
{
  return client_start(client);
}

void probe_remove(
  void* client,
  int id
)
{
  client_remove_mapping(client, id);
}

port_state probe_state(
  void* client,
  int id
)
{
  plum_state_t state = PLUM_STATE_DESTROYED;
  plum_mapping_t mapping;
  if (client_get_mapping(client, id, &state, &mapping) < 0)
    return PORT_GONE;
  if (state == PLUM_STATE_SUCCESS)
    return mapping.mapping_protocol == PLUM_MAPPING_PROTOCOL_PCP ? PORT_BY_PCP : PORT_BY_UPNP;
  return state == PLUM_STATE_FAILURE ? PORT_FAILED : PORT_WAITS;
}

int probe_ended(
  void
)
{
  return atomic_load(&ended);
}

int probe_hosted_unmaps(
  void
)
{
  return atomic_load(&hosted_unmaps);
}

void probe_end(
  void* client
)
{
  client_destroy(client);
  dummytls_cleanup();
  plum_log_cleanup();
  plum_random_cleanup();
}
