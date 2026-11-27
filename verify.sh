#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${CXX:-c++}" -std=c++20 -O3 verify_census.cpp -o "$tmp/verify"
for k in 7 9 11; do
  python3 forest_gen.py "$k" > "$tmp/shapes-$k.txt"
  gzip -dc "witness$k.gz" | "$tmp/verify" "$k" "$tmp/shapes-$k.txt"
done
python3 verify_shapes.py
