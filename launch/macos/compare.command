#!/bin/sh
# Double-click in Finder: `scfa compare`, documented in cmake/launch/commands/compare.cmake.
file=$(readlink -f "$0") || exit
exec sh "${file%/*}/../double-click.sh" compare "$@"
