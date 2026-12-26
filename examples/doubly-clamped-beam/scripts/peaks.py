"""Plot forced responses and extract resolved, interior peak samples."""
import csv
import sys
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np


def main(path):
    data = np.atleast_1d(np.genfromtxt(path, delimiter=",", names=True,
                                      dtype=None, encoding="utf8"))
    fig, (response, locus) = plt.subplots(1, 2, figsize=(11, 4.5))
    with path.with_suffix(".peaks.csv").open("w", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(["kind", "Pin_W", "Az_m", "freq_Hz", "shift_over_f0", "status"])
        for kind in np.unique(data["kind"]):
            group = data[data["kind"] == kind]
            peaks = []
            for power in np.unique(group["Pin"]):
                rows = np.sort(group[group["Pin"] == power], order="freq")
                amp = rows["Az"]
                shift = rows["freq"]/rows["f0"] - 1
                response.plot(shift*1e6, amp*1e9, ".-" if kind=="nonlinear" else "--",
                              label=f"{kind} {power*1e6:g} µW")
                if not np.all(rows["converged"]) or not np.isfinite(amp).all():
                    status = "incomplete"
                else:
                    i = np.argmax(amp)
                    status = "boundary" if i in (0, len(rows)-1) else "ok"
                if status != "ok":
                    writer.writerow([kind, power, "", "", "", status])
                    continue
                writer.writerow([kind, power, amp[i], rows["freq"][i], shift[i], status])
                peaks.append((amp[i]*1e9, shift[i]*1e6))
            if peaks:
                locus.plot(*zip(*peaks), "o-", label=kind)
    response.set(xlabel="Frequency shift (ppm)", ylabel="Center amplitude (nm)")
    response.legend(fontsize=7)
    locus.set(title="Forced-response peaks", xlabel="Center amplitude (nm)",
              ylabel="Frequency shift (ppm)")
    if locus.lines:
        locus.legend()
    fig.tight_layout()
    fig.savefig(path.with_suffix(".png"), dpi=180)


if __name__ == "__main__":
    main(Path(sys.argv[1] if len(sys.argv)>1 else "output/sweep.csv"))
