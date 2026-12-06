#!/usr/bin/env python3
"""Charts of the network comparison (docs/NETWORK_COMPARISON.md) from lab runs with summaries (report.py summarize).

    charts.py <runs folder> <images folder>

The runs are named as tools/netcompare/README.md's queue names them (A-r100-sv, B-bad-one-ls, ...). Each design keeps
its colour in every chart: the server blue, lockstep on the game channel orange, lockstep on the shipped transport
green. A chart whose runs are missing is left out.
"""

import csv
import json
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'netbench'))
import svgchart  # noqa: E402

BLUE, ORANGE, GREEN = svgchart.SERIES[0], svgchart.SERIES[1], svgchart.SERIES[2]
DESIGNS = [('sv', 'Server', BLUE), ('ls', 'Lockstep, game channel', ORANGE), ('lx', 'Lockstep, shipped transport', GREEN)]
SKIP_START, SKIP_END = 20.0, 10.0


def summary(runs, tag):
    p = os.path.join(runs, tag, 'summary.json')
    return json.load(open(p)) if os.path.exists(p) else None


def get(s, *path):
    for k in path:
        if s is None:
            return None
        s = s.get(k) if isinstance(s, dict) else None
    return s


def latencies(runs, tag, column):
    """Every measured order's latency (ms) in a run, pooled over its players."""
    d = os.path.join(runs, tag)
    run = json.load(open(os.path.join(d, 'run.json')))
    server = run['design'] == 'server'
    out = []
    for uid in run['uids']:
        beats = list(csv.DictReader(open(os.path.join(d, 'beat-%d.csv' % uid))))
        end = max(float(b['arrived_s' if server else 'shown_s']) for b in beats)
        for o in csv.DictReader(open(os.path.join(d, 'order-%d.csv' % uid))):
            given = float(o['given_s'])
            at = float(o[column])
            if SKIP_START <= given <= end - SKIP_END and at >= 0:
                out.append((at - given) * 1000.0)
    return sorted(out)


def cdf(values, xmax):
    n = len(values)
    pts = [(0.0, 0.0)]
    for i, v in enumerate(values):
        if v > xmax:
            break
        pts.append((v, 100.0 * i / n))
        pts.append((v, 100.0 * (i + 1) / n))
    pts.append((xmax, pts[-1][1]))
    return pts


def main():
    runs, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    made = []

    # Test A: the distribution of every order's time to the screen, at round trip 100 ms with jitter.
    if all(os.path.exists(os.path.join(runs, 'A-r100-%s' % k, 'summary.json')) for k, _, _ in DESIGNS):
        series = [('Server: view on screen', cdf(latencies(runs, 'A-r100-sv', 'shown_s'), 1000)),
                  ('Server: view arrived', cdf(latencies(runs, 'A-r100-sv', 'arrived_s'), 1000)),
                  ('Lockstep, game channel', cdf(latencies(runs, 'A-r100-ls', 'shown_s'), 1000)),
                  ('Lockstep, shipped transport', cdf(latencies(runs, 'A-r100-lx', 'shown_s'), 1000))]
        svgchart.line_chart(os.path.join(out, 'latency_cdf_r100.svg'),
                            'Order given to shown on screen, round trip 100 ms with jitter',
                            series, xlabel='ms after the order was given', ylabel='orders shown by then (%)',
                            subtitle='4 measured players, 10 minutes each design, the same orders', ymax=100, xmax=1000,
                            dashed=(1,), colors=[BLUE, BLUE, ORANGE, GREEN])
        made.append('latency_cdf_r100.svg')

    rows = [('r0', '0'), ('r50', '50'), ('r100', '100'), ('r150', '150')]
    for stat, label in (('p50', 'median'), ('p99', '99th percentile')):
        cats, series = [], [[n, []] for _, n, _ in DESIGNS]
        for row, rtt in rows:
            if not summary(runs, 'A-%s-sv' % row):
                continue
            cats.append('RTT %s ms' % rtt)
            for i, (k, _, _) in enumerate(DESIGNS):
                series[i][1].append(get(summary(runs, 'A-%s-%s' % (row, k)), 'all', 'shown_ms', stat))
        if cats:
            name = 'latency_%s_by_rtt.svg' % stat
            svgchart.bar_chart(os.path.join(out, name), 'Order to screen by round trip, %s' % label, cats,
                               [tuple(s) for s in series], ylabel='ms', colors=[c for _, _, c in DESIGNS],
                               subtitle='jitter 5 ms on every home connection (none at RTT 0)')
            made.append(name)

    cats, series = [], [[n, []] for _, n, _ in DESIGNS]
    for row, loss in (('r100', '0 %'), ('l1', '1 %'), ('l3', '3 %'), ('l5', '5 %')):
        if not summary(runs, 'A-%s-sv' % row):
            continue
        cats.append(loss)
        for i, (k, _, _) in enumerate(DESIGNS):
            series[i][1].append(get(summary(runs, 'A-%s-%s' % (row, k)), 'all', 'shown_ms', 'p99'))
    if cats:
        svgchart.bar_chart(os.path.join(out, 'latency_p99_by_loss.svg'),
                           'Order to screen by loss on every home connection, 99th percentile', cats,
                           [tuple(s) for s in series], xlabel='loss each way on each home connection', ylabel='ms',
                           colors=[c for _, _, c in DESIGNS], subtitle='round trip 100 ms, jitter 5 ms')
        made.append('latency_p99_by_loss.svg')

    # Test A: how long the picture stood still, per condition.
    cats, series = [], [[n, []] for _, n, _ in DESIGNS]
    for row, label in (('r0', 'RTT 0'), ('r50', 'RTT 50'), ('r100', 'RTT 100'), ('r150', 'RTT 150'), ('l1', '1 % loss'),
                       ('l3', '3 % loss'), ('l5', '5 % loss')):
        if not summary(runs, 'A-%s-sv' % row):
            continue
        cats.append(label)
        for i, (k, _, _) in enumerate(DESIGNS):
            series[i][1].append(get(summary(runs, 'A-%s-%s' % (row, k)), 'all', 'stall_ms_per_min', 'mean'))
    if cats:
        svgchart.bar_chart(os.path.join(out, 'stall_test_a.svg'), 'Time the picture stood still, by condition', cats,
                           [tuple(s) for s in series], ylabel='ms per minute', colors=[c for _, _, c in DESIGNS],
                           subtitle='mean of the 4 players; loss rows at round trip 100 ms; 600 ms a minute is 1 % of play')
        made.append('stall_test_a.svg')

    # Test B: stalls under the bench's conditions, on one home connection and on all of them.
    profiles = ['lan', 'good', 'typical', 'wifi', 'bad', 'worst']
    for scope, part, title in (('all', 'all', 'every home connection'),
                               ('one', 'bad', 'one home connection: that player'),
                               ('one', 'others', 'one home connection: the other players')):
        cats, series = [], [[n, []] for _, n, _ in DESIGNS]
        for prof in profiles:
            if not summary(runs, 'B-%s-%s-sv' % (prof, scope)):
                continue
            cats.append(prof)
            for i, (k, _, _) in enumerate(DESIGNS):
                series[i][1].append(get(summary(runs, 'B-%s-%s-%s' % (prof, scope, k)), part, 'stall_ms_per_min',
                                        'mean'))
        if cats:
            name = 'stall_%s_%s.svg' % (scope, part)
            svgchart.bar_chart(os.path.join(out, name), 'Time the picture stood still, conditions on %s' % title, cats,
                               [tuple(s) for s in series], ylabel='ms per minute', colors=[c for _, _, c in DESIGNS],
                               subtitle='mean of the players, 5 minutes each; 60 ms a minute is 0.1 % of play')
            made.append(name)

    # Sweeps: stalls and the slowest orders as jitter or loss grows on every home connection.
    for kind, values, xlabel, fmt in (('j', (10, 20, 40, 60, 80, 120), 'jitter on each home connection (ms)', '%d'),
                                      ('l', (2, 5, 8, 12, 16, 20), 'loss each way on each home connection (%)', '%d'),
                                      ('b', (2, 5, 8, 12), 'loss in runs of 4, each way (%)', '%d')):
        for metric, path, ylabel, label in (('stall', ('all', 'stall_ms_per_min', 'mean'), 'ms per minute',
                                             'Time the picture stood still'),
                                            ('p99', ('all', 'shown_ms', 'p99'), 'ms', 'Order to screen, 99th percentile')):
            series = []
            colors = []
            for k, n, c in DESIGNS[:2]:
                pts = []
                for v in values:
                    s = summary(runs, 'B-sweep-%s%d-%s' % (kind, v, k))
                    val = get(s, *path)
                    if val is not None:
                        pts.append((float(v), val))
                if pts:
                    series.append((n, pts))
                    colors.append(c)
            if len(series) == 2:
                name = 'sweep_%s_%s.svg' % (kind, metric)
                svgchart.line_chart(os.path.join(out, name), '%s as conditions worsen' % label, series, xlabel=xlabel,
                                    ylabel=ylabel, colors=colors,
                                    subtitle='round trip 100 ms, every home connection, 3 minutes each' + ('' if kind == 'j' else ', jitter 5 ms'),
                                    refs=(('0.1 % of play', 60.0),) if metric == 'stall' else ())
                made.append(name)

    # Bandwidth: each player's download and upload.
    cats, down, up = [], [], []
    for tag, label in (('A-r100-sv', 'Server, 4 players'), ('B-p8-sv', 'Server, 8 players'),
                       ('A-r100-ls', 'Lockstep, 4 players'), ('B-p8-ls', 'Lockstep, 8 players')):
        s = summary(runs, tag)
        if not s:
            continue
        ps = s['players']
        if tag.endswith('sv'):
            d = sum(get(p, 'wire_in_kbs', 'mean') or 0 for p in ps) / len(ps)
            u = sum(get(p, 'wire_out_kbs', 'mean') or 0 for p in ps) / len(ps)
        else:
            u = sum(get(p, 'wire_out_kbs', 'mean') or 0 for p in ps) / len(ps)
            d = u  # every player sends to every other: a player receives what the others send it, as much as it sends
        cats.append(label)
        down.append(d)
        up.append(u)
    if cats:
        svgchart.bar_chart(os.path.join(out, 'bandwidth.svg'), 'What a player sends and receives', cats,
                           [('Received', down), ('Sent', up)], ylabel='KB/s, mean over the game',
                           subtitle='game bytes on the wire, without UDP and IP headers')
        made.append('bandwidth.svg')

    print('\n'.join(made))


if __name__ == '__main__':
    main()
