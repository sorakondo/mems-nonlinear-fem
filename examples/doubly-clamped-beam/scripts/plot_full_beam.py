"""Plot Sparselizard full-beam sweep output without rescaling or fitting."""
import argparse
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("csv", type=Path)
parser.add_argument("destination", type=Path)
args = parser.parse_args()
data = np.genfromtxt(args.csv, delimiter=",", names=True, dtype=None, encoding="utf8")
args.destination.mkdir(parents=True, exist_ok=True)

fig, axes = plt.subplots(1, 2, figsize=(12, 5), sharey=True, layout="constrained")
nonlinear_peaks = []
for ax, kind in zip(axes, ("linear", "nonlinear")):
    peaks = []
    for power in np.unique(data["Pin"]):
        rows = np.sort(data[(data["kind"] == kind) & (data["Pin"] == power)], order="freq")
        amplitude = np.where(rows["converged"], rows["Az"] * 1e9, np.nan)
        voltage = rows["Vin"][0] * 1000
        frequency = rows["freq"] / 1e6
        style = ".-" if kind == "linear" else "."
        line, = ax.plot(frequency, amplitude, style, label=f"{voltage:g} mV")
        if kind == "nonlinear" and "retry" in rows.dtype.names:
            retried = rows["retry"] == 1
            ax.scatter(frequency[retried], amplitude[retried], marker="D",
                       color=line.get_color(), edgecolor="white", zorder=3)
        if not np.isfinite(amplitude).all():
            continue
        peak = np.argmax(amplitude)
        if 0 < peak < len(rows) - 1:
            peaks.append((rows["freq"][peak], amplitude[peak], voltage, line.get_color()))
    ax.set(title=f"Sparselizard full beam | {kind.capitalize()}",
           xlabel="Drive frequency (MHz)", ylabel="Midpoint fundamental amplitude (nm)")
    ax.ticklabel_format(useOffset=False)
    ax.grid(alpha=0.2)
    ax.legend(frameon=False)
    if peaks:
        ax.plot([p[0] / 1e6 for p in peaks], [p[1] for p in peaks], "--", color="0.35")
        for frequency, amplitude, _, color in peaks:
            ax.scatter(frequency / 1e6, amplitude, color=color, edgecolor="white", zorder=3)
    if kind == "nonlinear":
        nonlinear_peaks = peaks

fig.savefig(args.destination / "response.png", dpi=200)
fig.canvas.draw()
fig.set_layout_engine("none")  # Keep panel positions while cropping.
for ax, name in zip(axes, ("linear", "nonlinear")):
    for other in axes:
        other.set_visible(other is ax)
    ax.tick_params(labelleft=True)  # Each cropped panel needs its own y values.
    fig.canvas.draw()
    box = ax.get_tightbbox(fig.canvas.get_renderer()).transformed(fig.dpi_scale_trans.inverted())
    fig.savefig(args.destination / f"{name}.png", dpi=200, bbox_inches=box.padded(0.05))
plt.close(fig)

if nonlinear_peaks:
    fig, ax = plt.subplots(figsize=(7, 4.5), layout="constrained")
    reference, _, voltage, _ = nonlinear_peaks[0]
    amplitudes = [p[1] for p in nonlinear_peaks]
    shifts = [p[0] - reference for p in nonlinear_peaks]
    ax.plot(amplitudes, shifts, "o-")
    for amplitude, shift, drive, _ in nonlinear_peaks:
        ax.annotate(f"{drive:g} mV", (amplitude, shift), xytext=(0, 8),
                    textcoords="offset points", ha="center")
    ax.margins(x=0.13, y=0.16)
    ax.set(title="Sparselizard full beam | Nonlinear sweep peaks",
           xlabel="Peak midpoint amplitude (nm)",
           ylabel=f"Peak frequency shift from {voltage:g} mV (Hz)")
    ax.grid(alpha=0.2)
    fig.savefig(args.destination / "shift.png", dpi=200)
