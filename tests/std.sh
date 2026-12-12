#!/bin/sh
set -eu

compiler=$(realpath "${1:-build/brainfuck}")
tmp=$(mktemp -d)
trap 'rm -f "$tmp/source.bf" "$tmp/default" "$tmp/before" "$tmp/after" "$tmp/-source" "$tmp/-output" "$tmp/invalid" "$tmp/stderr"; rmdir "$tmp"' EXIT

printf '++++++++[>++++++++<-]>+.' > "$tmp/source.bf"
"$compiler" "$tmp/source.bf" "$tmp/default"
"$compiler" -std=27 "$tmp/source.bf" "$tmp/before"
"$compiler" "$tmp/source.bf" "$tmp/after" -std=27
cmp "$tmp/default" "$tmp/before"
cmp "$tmp/default" "$tmp/after"
test "$("$tmp/default")" = A

cp "$tmp/source.bf" "$tmp/-source"
(cd "$tmp" && "$compiler" -- -source -output)
cmp "$tmp/default" "$tmp/-output"

for option in -std= -std=2 -std=27x -std=28; do
    if "$compiler" "$option" "$tmp/source.bf" "$tmp/invalid" 2> "$tmp/stderr"; then
        echo "accepted unsupported standard: $option" >&2
        exit 1
    fi
    grep -q 'unsupported standard' "$tmp/stderr"
    test ! -e "$tmp/invalid"
done

if "$compiler" -unknown "$tmp/source.bf" "$tmp/invalid" 2> "$tmp/stderr"; then
    echo "accepted unknown option" >&2
    exit 1
fi
grep -q 'Usage:' "$tmp/stderr"

if "$compiler" -std=27 "$tmp/source.bf" 2> "$tmp/stderr"; then
    echo "accepted missing output argument" >&2
    exit 1
fi
grep -q 'Usage:' "$tmp/stderr"
