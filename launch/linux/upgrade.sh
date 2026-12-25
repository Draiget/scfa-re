#!/bin/sh
# For a file manager that runs scripts: `scfa upgrade`, documented in cmake/launch/commands/upgrade.cmake.
file=$(readlink -f "$0") || exit
exec sh "${file%/*}/../double-click.sh" upgrade "$@"
