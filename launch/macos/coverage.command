#!/bin/sh
# Double-click in Finder: `scfa coverage`, documented in cmake/launch/commands/coverage.cmake.
file=$(readlink -f "$0") || exit
exec sh "${file%/*}/../double-click.sh" coverage "$@"
