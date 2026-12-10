#!/bin/sh
set -eu
export LC_ALL=C

summary=$(fluffy-summary)
version=$(dpkg-query -W -f='${Version}' fluffyos-branding)
printf '%s\n' "$summary" | grep -Fx "FluffyOS $version"
printf '%s\n' "$summary" | grep -F 'Base:'
printf '%s\n' "$summary" | grep -F "Kernel: Linux $(uname -r)"
unexpected=$(printf '%s\n' "$summary" |
    grep -Ev '^(FluffyOS |Base: |Kernel: |DE: |CPU: |GPU: |Memory: |$)' || :)
test -z "$unexpected"
test -n "$(find /usr/share/konsole -name FluffyNeon.colorscheme -size +0c)"
