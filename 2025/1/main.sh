#!/usr/bin/env bash
# https://adventofcode.com/2025/day/1
set -euo pipefail

# space: O(1)
# time:  O(n)
p1() {
    local data="$1"
    local pos=50
    local count=0
    local line dir n
    while IFS= read -r line; do
        dir="${line:0:1}"
        n="${line:1}"
        if [[ "$dir" == "R" ]]; then
            pos=$(( (pos + n) % 100 ))
        else
            pos=$(( ((pos - n) % 100 + 100) % 100 ))
        fi
        if [[ "$pos" == "0" ]]; then
            count=$((count + 1))
        fi
    done <<< "$data"
    echo "$count"
}

# space: O(1)
# time:  O(n)
p2() {
    local data="$1"
    awk '
    BEGIN { pos = 50; count = 0 }
    {
        dir = substr($0, 1, 1)
        n = substr($0, 2) + 0
        if (dir == "R") {
            count += int((pos + n) / 100)
            pos = (pos + n) % 100
        } else {
            if (pos > 0) {
                if (n >= pos) count += int((n - pos) / 100) + 1
            } else {
                count += int(n / 100)
            }
            pos = ((pos - n) % 100 + 100) % 100
        }
    }
    END { print count }
    ' <<< "$data"
}

main() {
    local data
    data="$(cat input.txt)"
    echo "1: $(p1 "$data")"
    echo "2: $(p2 "$data")"
}

main
