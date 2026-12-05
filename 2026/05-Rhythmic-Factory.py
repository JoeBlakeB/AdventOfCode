#!/usr/bin/env python3
# Copyright (C) 2026 Joe Baker (JoeBlakeB)
# Advent of Code 2026 - Day 5: Rhythmic Factory
# Usage:
#     python 2026/05-Rhythmic-Factory.py < 2026/inputs/05.txt

import typing as t

def makeButton(code: str) -> t.Callable[[int], int]:
    if code[0] == "*":
        return lambda x: x * int(code[1:])
    elif code[0] == "/":
        return lambda x: x // int(code[1:])
    elif code == "oct":
        return lambda x: int(oct(x)[2:])
    elif code == "bksp":
        return lambda x: x // 10
    elif len(code.split("->")) == 2:
        a, b = code.split("->")
        return lambda x: int(str(x).replace(a, b))
    else:
        return lambda x: (x*10) + int(code)

BUTTONS = [makeButton(b[1:-1]) for b in input().split(" ")]

possibleButtons = set()

for a in BUTTONS:
    for b in BUTTONS:
        for c in BUTTONS:
            possibleButtons.add(a(b(c(0))))

print("Sum with only three buttons:", sum(possibleButtons))

checkedNumbers = set()
numbersToCheck = set([0])

while numbersToCheck:
    original = numbersToCheck.pop()
    checkedNumbers.add(original)
    for button in BUTTONS:
        new = button(original)
        if new > 9999: continue
        if new not in checkedNumbers and new not in numbersToCheck:
            numbersToCheck.add(new)

print("Sum of all possible numbers:", sum(checkedNumbers))
