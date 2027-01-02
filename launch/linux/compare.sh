#!/bin/sh
# For a file manager that runs scripts: `scfa compare`, documented in cmake/launch/commands/compare.cmake.
file=$(readlink -f "$0") || exit
exec sh "${file%/*}/../double-click.sh" compare "$@"
