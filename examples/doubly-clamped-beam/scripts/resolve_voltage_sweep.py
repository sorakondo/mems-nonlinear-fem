"""Retry unconverged sweep points from their linear solutions."""
import csv
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory

directory, executable = map(Path, sys.argv[1:])
source = directory / "combined.csv"
with source.open() as stream:
    reader = csv.DictReader(stream)
    rows = list(reader)
    columns = reader.fieldnames.copy()
    if "retry" not in columns:
        columns.append("retry")

assert len(rows) == 396
for row in rows:
    row.setdefault("retry", 0)
    if row["converged"] == "1":
        continue
    voltage = round(float(row["Vin"]) * 1000)
    frequency = float(row["freq"])
    index = round(80000 * (frequency / float(row["f0"]) - 1))
    with TemporaryDirectory(dir=directory, prefix=f"retry-{voltage}-{index}-") as folder:
        work = Path(folder)
        (work / "output").mkdir()
        shutil.copyfile("beam.msh", work / "beam.msh")
        env = dict(os.environ, BEAM_MV=str(voltage), BEAM_K=str(index),
                   OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1")
        with (directory / f"retry-{voltage}-{index}.log").open("w") as log:
            subprocess.run([executable.resolve(), "sweep", "25", "0"], cwd=work,
                           env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
        with (work / "output/sweep.csv").open() as stream:
            _, result = csv.DictReader(stream)
        assert result["converged"] == "1" and abs(float(result["freq"]) - frequency) < 1e-5
        row.update(result, retry=1)

with (directory / "resolved.csv").open("w") as stream:
    writer = csv.DictWriter(stream, columns)
    writer.writeheader()
    writer.writerows(rows)
