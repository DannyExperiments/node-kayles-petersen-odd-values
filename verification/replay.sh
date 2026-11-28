#!/bin/sh
set -eu
here=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
c++ -std=c++17 -O3 -I"$here/include" "$here/heap.cc" -o "$tmp/heap"
"$tmp/heap" control 2 5 16 > "$tmp/control.log"
for n in 27 29 31 33 35 37
do
    case "$n" in
        27|29) bits=23 ;;
        31|33) bits=25 ;;
        35|37) bits=26 ;;
    esac
    "$tmp/heap" gp 2 "$n" "$bits" > "$tmp/gp-$n.log"
done
python3 "$here/check.py" "$tmp"
