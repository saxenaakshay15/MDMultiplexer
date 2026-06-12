#pragma once
#include "Entry.hpp"
#include <fstream>
#include <optional>

class FileParser {
    std::ifstream inFile;
    std::string symbol;
    bool hasSymbol;

public:
    FileParser(const std::string& path, const std::string& sym = "")
        : inFile(path), symbol(sym), hasSymbol(sym.empty()) {
        std::string header;
        std::getline(inFile, header); // skip hdr
    }

    std::optional<Entry> nextEntry() {
        std::string line;
        if (!std::getline(inFile, line)) return std::nullopt;
        
        bool isInitialInput = symbol.find("level") == std::string::npos;

        Entry entry = (!isInitialInput) ? Entry::fromString(line)
                                : Entry::fromPartialString(line, symbol);
        return entry;
    }
};
