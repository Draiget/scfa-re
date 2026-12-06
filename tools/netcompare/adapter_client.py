#!/usr/bin/env python3
"""The FAF client's part for one player of the adapter designs (lab.py --design adapter, adapter-shipped).

Runs in the player's network namespace next to FAF's Java ICE adapter and drives it over its JSON-RPC port the way the
FAF client does (downlords-faf-client IceAdapterImpl): setLobbyInitMode and setIceServers once connected, then the
game's lobby commands the FAF server would send (hostGame for the host, joinGame for the others, connectToPeer for
every other pair). The FAF server's part, passing each adapter's ICE candidates to the other side (onIceMsg ->
iceMsg), goes through files in the signal folder all players share:

    ice-<from>-<to>-<n>.json   one onIceMsg of <from>'s adapter for <to>, in order
    lobby-<uid>                this player's game reached the lobby (GPGNet GameState Lobby)
    ready-<uid>                every link of this player's adapter is up: "<peer> <seconds> <local>-<remote>" lines;
                               the game (headless --live-gpgnet) waits for it before it starts, as a lobby waits for
                               every peer

Who offers follows the FAF server: the host offers to every joiner; between two joiners the lower id offers.
Every few seconds it writes the adapter's status (selected candidates per peer) into adapter-status-<uid>.jsonl.
"""

import argparse
import json
import os
import socket
import sys
import threading
import time


class Rpc:
    """Newline-delimited JSON-RPC 2.0, as the adapter's jjsonrpc server speaks it."""

    def __init__(self, port, log, handlers):
        self.log = log
        self.next_id = 1
        self.pending = {}
        self.lock = threading.Lock()
        self.handlers = handlers  # set before the reader starts: the adapter sends what it has at once
        deadline = time.time() + 60
        while True:
            try:
                self.sock = socket.create_connection(('127.0.0.1', port), timeout=5)
                break
            except OSError:
                if time.time() > deadline:
                    raise
                time.sleep(0.25)
        self.sock.settimeout(None)
        self.reader = threading.Thread(target=self.read_loop, daemon=True)
        self.reader.start()

    def read_loop(self):
        buf = b''
        while True:
            try:
                data = self.sock.recv(65536)
            except OSError:
                data = b''
            if not data:
                self.log('rpc: the adapter closed the connection')
                os._exit(0)
            buf += data
            while b'\n' in buf:
                line, buf = buf.split(b'\n', 1)
                if not line.strip():
                    continue
                msg = json.loads(line)
                if 'method' in msg:
                    fn = self.handlers.get(msg['method'])
                    if fn:
                        try:
                            fn(*msg.get('params', []))
                        except Exception as e:  # a handler's failure must not stop the reader
                            self.log('handler %s failed: %r' % (msg['method'], e))
                elif 'id' in msg:
                    with self.lock:
                        ev = self.pending.pop(msg['id'], None)
                    if ev:
                        ev[1] = msg
                        ev[0].set()

    def call(self, method, *params, wait=True):
        with self.lock:
            mid = self.next_id
            self.next_id += 1
            ev = [threading.Event(), None]
            self.pending[mid] = ev
        self.sock.sendall((json.dumps({'jsonrpc': '2.0', 'method': method, 'params': list(params), 'id': mid}) + '\n')
                          .encode())
        if wait:
            if not ev[0].wait(90):
                raise RuntimeError("no answer to %s" % method)
            if ev[1].get('error'):
                raise RuntimeError('%s: %s' % (method, ev[1]['error']))
            return ev[1].get('result')
        return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--rpc-port', type=int, required=True)
    ap.add_argument('--uid', type=int, required=True)
    ap.add_argument('--players', required=True, help='"<uid>:<login>,..." every human player, the host first')
    ap.add_argument('--map', default='lab')
    ap.add_argument('--signal-dir', required=True)
    ap.add_argument('--ice', required=True, help='ice.json: a list of {urls, username, credential}')
    ap.add_argument('--status', required=True, help='where the status lines go')
    args = ap.parse_args()

    start = time.time()

    def log(text):
        print('%8.3f %s' % (time.time() - start, text), flush=True)

    players = []
    for item in args.players.split(','):
        uid, login = item.split(':', 1)
        players.append((int(uid), login))
    host_uid = players[0][0]
    me = args.uid
    others = [(u, n) for u, n in players if u != me]
    sig = args.signal_dir

    state = {'lobby': False, 'connected': {}, 'ready': False, 'answered': set()}
    lock = threading.Lock()

    def on_gpgnet(header, chunks):
        log('gpgnet from game: %s %s' % (header, chunks))
        if header == 'GameState' and chunks and chunks[0] == 'Lobby':
            state['lobby'] = True
            open(os.path.join(sig, 'lobby-%d' % me), 'w').close()

    ice_count = {}

    def on_ice_msg(src, dst, msg):
        n = ice_count.get(dst, 0)
        ice_count[dst] = n + 1
        base = os.path.join(sig, 'ice-%d-%d-%d' % (src, dst, n))
        with open(base + '.tmp', 'w') as f:
            f.write(msg)
        os.rename(base + '.tmp', base + '.json')
        log('onIceMsg %d -> %d (%d bytes)' % (src, dst, len(msg)))

    def on_connected(local, remote, connected):
        log('onConnected %s -> %s: %s' % (local, remote, connected))
        with lock:
            if connected:
                state['connected'].setdefault(remote, time.time() - start)
            elif remote in state['connected'] and not state['ready']:
                del state['connected'][remote]

    handlers = {
        'onConnectionStateChanged': lambda s: log('onConnectionStateChanged %s' % s),
        'onGpgNetMessageReceived': on_gpgnet,
        'onIceMsg': on_ice_msg,
        'onIceConnectionStateChanged': lambda l, r, s: log('onIceConnectionStateChanged %s -> %s: %s' % (l, r, s)),
        'onConnected': on_connected,
    }
    rpc = Rpc(args.rpc_port, log, handlers)

    # As IceAdapterImpl: the init mode once connected, then the ICE servers (the FAF API's coturn list) before the game.
    rpc.call('setLobbyInitMode', 'normal')
    # The adapter reads each url with java.net.URI and takes its host (GameSession.setIceServers), so it needs the
    # hierarchical form the FAF API gives (`turn://host:port?transport=udp`); the RFC 7064 form the lab writes for the
    # native links (`turn:host:port`) has no host there and the call fails.
    servers = json.load(open(args.ice))
    for server in servers:
        server['urls'] = [u if '://' in u else u.replace(':', '://', 1) for u in server['urls']]
    rpc.call('setIceServers', servers)
    log('ice servers set: %s' % json.dumps(servers))

    # The FAF server sends the lobby commands once the game is in its lobby; here, once every player's game is.
    while not all(os.path.exists(os.path.join(sig, 'lobby-%d' % u)) for u, _ in players):
        if not state['lobby']:
            # The notification may have gone before this program connected: ask the adapter.
            if json.loads(rpc.call('status')).get('gpgpnet', {}).get('game_state') == 'Lobby':
                state['lobby'] = True
                open(os.path.join(sig, 'lobby-%d' % me), 'w').close()
                log('the game is in its lobby (status)')
        time.sleep(0.2)
    log('every game is in its lobby')
    peers_started = set()
    if me == host_uid:
        rpc.call('hostGame', args.map)
        log('hostGame %s' % args.map)
        for u, n in others:
            rpc.call('connectToPeer', n, u, True)
            peers_started.add(u)
            log('connectToPeer %s(%d) offer' % (n, u))
    else:
        host_login = dict(players)[host_uid]
        rpc.call('joinGame', host_login, host_uid)
        peers_started.add(host_uid)
        log('joinGame %s(%d)' % (host_login, host_uid))
        for u, n in others:
            if u == host_uid:
                continue
            rpc.call('connectToPeer', n, u, me < u)
            peers_started.add(u)
            log('connectToPeer %s(%d) %s' % (n, u, 'offer' if me < u else 'answer'))

    delivered = set()
    next_status = 0.0
    status_file = open(args.status, 'a')
    while True:
        # Candidates for this adapter, in the order each sender wrote them, once its peer exists here.
        fresh = []
        for name in os.listdir(sig):
            if not (name.startswith('ice-') and name.endswith('.json')) or name in delivered:
                continue
            _, src, dst, n = name[:-5].split('-')
            if int(dst) == me and int(src) in peers_started:
                fresh.append((int(src), int(n), name))
        for src, n, name in sorted(fresh):
            if any(s == src and m < n and ('ice-%d-%d-%d.json' % (s, me, m)) not in delivered
                   for s, m, _ in fresh):
                continue
            with open(os.path.join(sig, name)) as f:
                msg = f.read()
            rpc.call('iceMsg', src, msg)
            delivered.add(name)
            log('iceMsg from %d (%s)' % (src, name))
        now = time.time() - start
        if now >= next_status:
            next_status = now + 5.0
            try:
                st = json.loads(rpc.call('status'))
                status_file.write(json.dumps({'t': round(now, 3), 'status': st}) + '\n')
                status_file.flush()
            except Exception as e:
                log('status failed: %r' % e)
                st = None
        with lock:
            up = dict(state['connected'])
        if not state['ready'] and all(u in up for u, _ in others):
            try:
                st = json.loads(rpc.call('status'))
            except Exception:
                st = {'relays': []}
            how = {}
            for relay in st.get('relays', []):
                ice = relay.get('ice', {})
                how[relay.get('remote_player_id')] = '%s-%s' % (ice.get('loc_cand_type') or '?',
                                                                ice.get('rem_cand_type') or '?')
            lines = ''.join('%d %.3f %s\n' % (u, up[u], how.get(u, '?-?')) for u, _ in others)
            path = os.path.join(sig, 'ready-%d' % me)
            with open(path + '.tmp', 'w') as f:
                f.write(lines)
            os.rename(path + '.tmp', path)
            state['ready'] = True
            log('every link up: ' + lines.replace('\n', '; '))
        time.sleep(0.05)


if __name__ == '__main__':
    sys.exit(main())
