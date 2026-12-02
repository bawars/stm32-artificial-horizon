"""plot IMU measurements"""

import csv
import sys
from pathlib import Path

import matplotlib.pyplot as plt

def read_csv(path):
    times=[]
    values = [[] for _ in range(6)]

    with path.open(newline="") as file:
        reader = csv.reader(file)
        next(reader, None)  # skip channel headers

        # some error handling
        for row in reader:
            if not row:
                continue

            if len(row) != 7:
                raise ValueError(f"Expected 7 columns in {path}, got {len(row)}")

            times.append(float(row[0]))
            for i in range(6):
                values[i].append(float(row[i + 1]))

    if not times:
        raise ValueError(f"No readings found in {path}")

    # timestamps come in milliseconds. Start each plot at zero seconds seconds
    time_s = [(t - times[0]) / 1000 for t in times]
    return time_s, values

    
########### CLI handling ############
files = [Path(name) for name in sys.argv[1:]]

if not files:
    print(f"Usage: python3 {Path(sys.argv[0]).name} <csv-file> [csv-file ...]")
    sys.exit(1)


missing = [str(path) for path in files if not path.exists()]
if missing:
    print("Couldn't find:", missing)
    sys.exit(1)


### Plotting ###

fig, axes = plt.subplots(2, len(files), figsize = (5 * len(files), 7), squeeze=False)
labels = ("x", "y", "z")

for col, path in enumerate(files):
    time_s, values = read_csv(path)

    for axis in range(3):
        axes[0, col].plot(time_s, values[axis], label=labels[axis])
        axes[1, col].plot(time_s, values[axis + 3], label=labels[axis])

    axes[0, col].set_title(path.stem)
    axes[0, col].set_xlabel("Time (s)")
    axes[1, col].set_xlabel("Time (s)")
    axes[0, col].legend()
    axes[1, col].legend()
    axes[0, col].grid(True, alpha=0.3)
    axes[1, col].grid(True, alpha=0.3)

axes[0, 0].set_ylabel("Acceleration")
axes[1, 0].set_ylabel("Gyroscope")
fig.tight_layout()
plt.show()