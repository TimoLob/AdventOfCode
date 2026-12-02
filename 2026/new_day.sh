#!/usr/bin/env bash
# Usage: ./new_day.sh <day number>   -> creates dayNN/ from template/
set -euo pipefail
cd "$(dirname "$0")"

if [[ $# -ne 1 || ! $1 =~ ^[0-9]+$ ]]; then
  echo "usage: $0 <day number>" >&2
  exit 1
fi

dir=$(printf "day%02d" "$((10#$1))")
if [[ -e $dir ]]; then
  echo "error: $dir already exists" >&2
  exit 1
fi

cp -r template "$dir"
echo "created $dir — paste the example into $dir/example.txt and your input into $dir/input.txt"
