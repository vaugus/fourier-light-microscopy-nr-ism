#!/usr/bin/env python3

import math
import sys

EXPECTED = [
    0.000300829,
    0.000287003,
    0.000307544,
    0.000321292,
    0.000365278,
    0.000385244,
    0.000343229,
    0.000334755,
    0.000302585,
    0.000287855,
]

RELATIVE_TOLERANCE = 1e-6


def main():
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <log-file>", file=sys.stderr)
        return 2

    with open(sys.argv[1], "r") as file:
        actual = [
            float(line.split(":")[1].strip())
            for line in file
            if line.strip()
        ]

    if len(actual) != len(EXPECTED):
        print(f"FAIL: Expected {len(EXPECTED)} values, got {len(actual)}")
        return 1

    for index, (expected, actual_value) in enumerate(zip(EXPECTED, actual)):
        if not math.isclose(
            actual_value,
            expected,
            rel_tol=RELATIVE_TOLERANCE,
            abs_tol=0.0,
        ):
            print(
                f"FAIL: Image {index}: expected {expected}, "
                f"got {actual_value}"
            )
            return 1

    print("PASS: All IQR values match.")
    return 0


if __name__ == "__main__":
    sys.exit(main())