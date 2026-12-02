// Copyright (C) 2026 Joe Baker (JoeBlakeB)
// Advent of Code 2026 - Day 2: Fulminating Farmland
// Usage:
//     scripts/cppRun.sh 2026/02-Fulminating-Farmland.cpp < 2026/inputs/02.txt

#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

string getPuzzleInput() {
    string line;
    while (getline(std::cin, line) && line != "") {
        return line;
    }
    return "";
}

int main() {
    string waypoints = "roygbv";
    string instructions = getPuzzleInput();

    int robotPosition = 0;
    for (char instruction : instructions) {
        do {
            robotPosition++;
        } while (waypoints[robotPosition % waypoints.size()] != instruction);
    }
    std::cout << "Distance Travelled: " << robotPosition << std::endl;

    std::unordered_map<char, int> counts;
    for (char w : waypoints) { counts[w] = 0; }
    for (char c : instructions) { counts[c]++; }
    int total = counts['r'] * 6;
    int stepsBack = 1;
    for (char waypoint : "vbgyo") {
        if (counts[waypoint]) {
            total += (counts[waypoint] * 6) - stepsBack;
            stepsBack = 1;
        } else { stepsBack += 1; }
    }
    std::cout << "Best Possible Distance: " << total << std::endl;

    return 0;
}
