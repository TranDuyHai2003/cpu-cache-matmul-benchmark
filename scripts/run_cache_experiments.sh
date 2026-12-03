#!/usr/bin/env bash
# Run the cache experiments (stride_bench, latency_bench) several times
# and write long-format CSVs (one "run" column + the program's own columns) to results/.
#
# Usage: ./scripts/run_cache_experiments.sh [RUNS]   (default: 5)
set -euo pipefail
cd "$(dirname "$0")/.."   # project root

BUILD_DIR="build/release"
RUNS="${1:-5}"

cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release > /dev/null
cmake --build "$BUILD_DIR" > /dev/null

# run_bench NAME OUT: keep the header of run 1 only, prefix every data row with the run number.
# Writes to OUT.tmp first and renames at the end, so a failed run never overwrites a good CSV.
run_bench() {
    local bin="$BUILD_DIR/$1" out="$2"
    local tmp="$out.tmp"
    for r in $(seq 1 "$RUNS"); do
        echo "  $1 run $r/$RUNS" >&2
        if [ "$r" -eq 1 ]; then
            "$bin" 2>/dev/null | sed "1s/^/run,/; 1!s/^/$r,/" > "$tmp"
        else
            "$bin" 2>/dev/null | tail -n +2 | sed "s/^/$r,/" >> "$tmp"
        fi
    done
    mv "$tmp" "$out"
}

run_bench stride_bench  results/stride_results.csv
run_bench latency_bench results/latency_results.csv

echo "Wrote results/stride_results.csv and results/latency_results.csv ($RUNS runs each)"
