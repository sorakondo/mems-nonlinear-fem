#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
exe=$(realpath "${1:-build/beam}")
export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
mkdir -p output
dir=$(mktemp -d output/seminar-mV.XXXXXX)
voltages=(50 100 150 200 300 500)
pids=()
for mv in "${voltages[@]}"; do
    mkdir -p "$dir/$mv/output"
    cp beam.msh "$dir/$mv/"
    (cd "$dir/$mv"; BEAM_MV=$mv "$exe" sweep 25 0 > run.log 2>&1) &
    pids+=("$!")
done
for pid in "${pids[@]}"; do
    wait "$pid" || { status=$?; if ((status != 2)); then exit "$status"; fi; }
done
head -1 "$dir/50/output/sweep.csv" > "$dir/combined.csv"
for mv in "${voltages[@]}"; do
    csv="$dir/$mv/output/sweep.csv"
    test "$(wc -l < "$csv")" -eq 67
    tail -n +2 "$csv" >> "$dir/combined.csv"
done
python3 scripts/resolve_voltage_sweep.py "$dir" "$exe"
cp "$dir/resolved.csv" output/seminar-mV.csv
python3 scripts/peaks.py output/seminar-mV.csv
