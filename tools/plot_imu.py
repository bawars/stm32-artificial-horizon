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
