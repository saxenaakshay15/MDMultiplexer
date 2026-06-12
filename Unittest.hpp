#include <fstream>
#include <iostream>
#include <set>
#include <vector>
#include <cassert>
#include <sstream>
#include <algorithm>

bool isSortedByTimestamp(const std::string& filePath) {
    std::ifstream in(filePath);
    std::string line;
    std::getline(in, line); // skip header

    std::string prevTimestamp;
    while (std::getline(in, line)) {
        std::istringstream ss(line);
        std::string symbol, timestamp;
        std::getline(ss, symbol, ',');
        std::getline(ss, timestamp, ',');

        if (!prevTimestamp.empty() && timestamp < prevTimestamp) {
            std::cerr << "Unsorted at: " << line << "\n";
            return false;
        }
        prevTimestamp = timestamp;
    }
    return true;
}

bool fileExists(const std::string& filePath) {
    std::ifstream file(filePath);
    return file.good();
}

int countLines(const std::string& filePath) {
    std::ifstream in(filePath);
    return std::count(std::istreambuf_iterator<char>(in), {}, '\n');
}

int countLinesInFiles(const std::vector<std::string>& files) {
    int total = 0;
    for (const auto& f : files) {
        total += countLines(f);
    }
    return total;
}

void testMergedOutput(const std::string& outputFile, const std::vector<std::string>& inputFiles) {
    assert(fileExists(outputFile));
    std::cout << "Output file exists\n";

    assert(isSortedByTimestamp(outputFile));
    std::cout << "Output is sorted by timestamp\n";

    int expectedLines = countLinesInFiles(inputFiles);
    int actualLines = countLines(outputFile) - 1; // header
    std::cout << "Expected lines: " << expectedLines << ", Actual lines: " << actualLines << "\n";
    assert(expectedLines == actualLines);
    std::cout << "Line count matches input (" << actualLines << " rows)\n";
}
