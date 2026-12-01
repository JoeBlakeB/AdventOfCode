#!/usr/bin/env python3
# Copyright (C) 2026 Joe Baker (JoeBlakeB)
# Advent of Code 2026 - Day 1: Dusty Shed
# Usage:
#     python 2026/01-Dusty-Shed.py < 2026/inputs/01.txt

import sys
from math import prod


INPUT_LINES_SECTION = list(iter(lambda: next(sys.stdin).rstrip("\n"), ""))

counts = {}

for item in INPUT_LINES_SECTION:
    counts[item] = counts.get(item, 0) + 1

## one line way of doing the above but slower due to looping through the entire list for each option (O(n) vs O(n^2))
# counts = {key: INPUT_LINES_SECTION.count(key) for key in set(INPUT_LINES_SECTION)}

ordered = sorted(counts.items(), key=lambda item: int(item[1]))

three = lambda items : prod([int(i[0]) for i in items])

print("most common:", three(ordered[-3:]))
print("most rare:", three(ordered[:3]))
