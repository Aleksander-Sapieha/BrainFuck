#!/bin/sh
set -eu

binary=${1:-build/brainfuck}
dir=$(mktemp -d)
trap 'rm -f "$dir/program.bf" "$dir/output" "$dir/expected" "$dir/error"; rmdir "$dir"' EXIT

printf '++++++++[>++++++++<-]>+.' > "$dir/program.bf"
"$binary" "$dir/program.bf" > "$dir/output"
printf 'A' > "$dir/expected"
cmp "$dir/expected" "$dir/output"

printf '+++++++++++#' > "$dir/program.bf"
"$binary" "$dir/program.bf" > "$dir/output" 0<&-
printf '11' > "$dir/expected"
cmp "$dir/expected" "$dir/output"

head -c 10000 /dev/zero | tr '\000' '+' > "$dir/program.bf"
printf '#' >> "$dir/program.bf"
"$binary" "$dir/program.bf" > "$dir/output"
printf '16' > "$dir/expected"
cmp "$dir/expected" "$dir/output"

: > "$dir/program.bf"
"$binary" "$dir/program.bf" > "$dir/output"
test ! -s "$dir/output"

if "$binary" "$dir/missing.bf" > "$dir/output" 2> "$dir/error"; then
    echo "Missing file unexpectedly succeeded" >&2
    exit 1
fi
grep -q 'Error: Could not open file' "$dir/error"

if "$binary" "$dir" > "$dir/output" 2> "$dir/error"; then
    echo "Reading a directory unexpectedly succeeded" >&2
    exit 1
fi
grep -q 'Error: Could not read file' "$dir/error"

if "$binary" > "$dir/output" 2> "$dir/error"; then
    echo "Missing argument unexpectedly succeeded" >&2
    exit 1
fi
grep -q 'Usage:' "$dir/error"
