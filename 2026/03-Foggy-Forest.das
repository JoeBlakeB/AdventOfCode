// Copyright (C) 2026 Joe Baker (JoeBlakeB)
// Advent of Code 2026 - Day 3: Foggy Forest
// Usage:
//     daslang 2026/03-Foggy-Forest.das < 2026/inputs/03.txt

options gen2
require daslib/fio
require strings

def isTree(GRID : array<string>, y : int, x : int) : bool {
    return character_at(GRID[y], x) == character_at("#", 0)
}

def formsSquare(GRID : array<string>, tree1Y : int, tree1X : int, tree2Y : int, tree2X : int) : bool {
    if (tree1X - tree1Y != tree2X - tree2Y) { return false; }
    return isTree(GRID, tree1Y, tree2X) && isTree(GRID, tree2Y, tree1X)
}

def formsRotatedSquare(GRID : array<string>, tree1Y : int, tree1X : int, tree2Y : int, tree2X : int) : bool {
    let deltaY = tree2Y - tree1Y
    let deltaX = tree2X - tree1X

    if (deltaY % 2 != deltaX % 2) { return false; }

    let other1Y = tree1Y + (deltaY + deltaX) / 2
    let other1X = tree1X + (deltaX - deltaY) / 2
    let other2Y = tree1Y + (deltaY - deltaX) / 2
    let other2X = tree1X + (deltaX + deltaY) / 2

    if (other1Y < 0 || other1Y >= length(GRID) ||
        other1X < 0 || other1X >= length(GRID[0]) ||
        other2Y < 0 || other2Y >= length(GRID) ||
        other2X < 0 || other2X >= length(GRID[0])) {
        return false
    }

    return isTree(GRID, other1Y, other1X) && isTree(GRID, other2Y, other2X)
}

[export]
def main() {
    var GRID : array<string>
    let input = fstdin()

    while (!feof(input)) {
        let line = fgets(input)
        if (line == "") {
            break
        }
        push(GRID, line)
    }

    var countSquares = 0;
    var countRotated = 0;

    for (tree1Y in range(length(GRID))) {
        for (tree1X in range(length(GRID[0]))) {
            if (!isTree(GRID, tree1Y, tree1X)) { continue; }

            for (tree2Y in range(tree1Y+1, length(GRID))) {
                for (tree2X in range(tree1X, length(GRID[0]))) {
                    if (!isTree(GRID, tree2Y, tree2X)) { continue; }

                    if (tree1Y < tree2Y && tree1X <= tree2X) {
                        if (formsSquare(GRID, tree1Y, tree1X, tree2Y, tree2X)) {
                            countSquares += 1
                        }

                        if (formsRotatedSquare(GRID, tree1Y, tree1X, tree2Y, tree2X)) {
                            countRotated += 1
                        }
                    }
                }
            }
        }
    }

    print("Squares: {countSquares}\n");
    print("Rotated Squares: {countRotated}\n");
}
