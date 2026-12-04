// Copyright (C) 2026 Joe Baker (JoeBlakeB)
// Advent of Code 2026 - Day 4: Perilous Pier
// Usage:
//     scripts/cppRun.sh 2026/04-Perilous-Pier.cpp < 2026/inputs/04.txt

#include <iostream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

vector<string> getInputLinesVector() {
    vector<string> inputLines;
    string line;
    while (getline(std::cin, line) && line != "") {
        inputLines.push_back(line);
    }
    return inputLines;
}

int barcodeSequenceLength(string barcode) {
    for (size_t sequenceLength = 1; sequenceLength < barcode.length(); sequenceLength++) {
        string sequence = barcode.substr(0, sequenceLength);
        bool valid = true;

        for (size_t i = sequenceLength; i < barcode.length(); i++) {
            char sequenceCharacter = sequence.at(i % sequenceLength);
            char barcodeCharacter = barcode.at(i);

            if (sequenceCharacter == '?' && barcodeCharacter != '?') {
                sequence[i % sequenceLength] = barcodeCharacter;
                continue;
            } else if (sequenceCharacter != '?' && barcodeCharacter == '?') {
                continue;
            }

            if (sequenceCharacter != barcodeCharacter) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return sequenceLength;
        }
    }

    return barcode.length();
}

int main() {
    vector<string> barcodes = getInputLinesVector();

    int total = 0;

    for (string barcode : barcodes) {
        total += barcodeSequenceLength(barcode);
    }

    std::cout << "Total Required Instructions: " << total << std::endl;

    std::cout << "As One Massive Barcode: " << barcodeSequenceLength(
        std::accumulate(
            barcodes.begin(),
            barcodes.end(),
            std::string{}
        )
    ) << std::endl;

    return 0;
}
