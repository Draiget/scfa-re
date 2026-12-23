#!/bin/sh
# For a file manager that runs scripts: `scfa test scripts`, documented in cmake/launch/commands/test/scripts.cmake.
file=$(readlink -f "$0") || exit
exec sh "${file%/*}/../double-click.sh" test scripts "$@"
