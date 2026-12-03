from pathlib import Path
import matplotlib.pyplot as plt
import pandas as pd

SCRIPT_DIR = Path(__file__).parent.resolve()
FILE_PATH = SCRIPT_DIR / "time_history.dat"

Tc = 0.723977
t_final = 5.0

data = pd.read_csv(FILE_PATH, sep=r"\s+", comment="#", names=["t", "T0", "q0"])
data["t_ms"] = data["t"] * t_final * 1000
steady_state = data[data["t_ms"] * 1000 > 20]
T_keV = steady_state["T0"] * Tc
fig, ax1 = plt.subplots(figsize=(10, 5))
ax1.set_xlabel("Time [ms]")
ax1.set_ylabel("Central Temperature T(0) [keV] (red)")
ax1.plot(steady_state["t_ms"], T_keV, linewidth=1.5, color = 'red')
ax1.tick_params(axis="y")
ax2 = ax1.twinx()
ax2.set_ylabel("Safety Factor q(0) (blue)")
ax2.plot(steady_state["t_ms"], steady_state["q0"], linestyle="--", alpha=0.7)
ax2.tick_params(axis="y")

plt.title("Kadomtsev sawtooth crash")
plt.grid(True, linestyle="--", alpha=0.5)
plt.tight_layout()
plt.show()
