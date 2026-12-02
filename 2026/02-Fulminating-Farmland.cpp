// Copyright (C) 2026 Joe Baker (JoeBlakeB)
// Advent of Code 2026 - Day 2: Fulminating Farmland
// Usage:
//     scripts/cppRun.sh 2026/02-Fulminating-Farmland.cpp < 2026/inputs/02.txt

#include <iostream>
#include <string>
#include <set>

using namespace std;

string getPuzzleInput() {
    string line;
    while (getline(std::cin, line) && line != "") {
        return line;
    }
    return "";
}

int moveRobot(const string& waypoints, char instruction, int robotPosition) {
    do {
        robotPosition++;
    } while (waypoints[robotPosition % waypoints.size()] != instruction);
    return robotPosition;
}

int main() {
    string waypoints = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
    string instructions = getPuzzleInput();

    int robotPosition = 0;
    for (char instruction : instructions) {
        robotPosition = moveRobot(waypoints, instruction, robotPosition);
    }
    std::cout << "Distance Travelled: " << robotPosition << std::endl;

    robotPosition = 0;
    while (!instructions.empty()) {
        set<char> colors(instructions.begin(), instructions.end());
        char bestColor = ' ';
        int bestPosition = 0;

        for (char color : colors) {
            int newPosition =  moveRobot(waypoints, color, robotPosition);
            if (newPosition > bestPosition) {
                bestColor = color;
                bestPosition = newPosition;
            }
        }

        auto pos = instructions.find(bestColor);
        if (pos != std::string::npos)    
            instructions.erase(pos, 1);

        robotPosition = bestPosition;
    }
    std::cout << "Best Possible Distance: " << robotPosition << std::endl;

    return 0;
}
