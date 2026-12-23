#!/bin/sh
# Double-click in Finder: `scfa test replays dev`, documented in cmake/launch/commands/test/replays.cmake.
file=$(readlink -f "$0") || exit
exec sh "${file%/*}/../double-click.sh" test replays dev "$@"
