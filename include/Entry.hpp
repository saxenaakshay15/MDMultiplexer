#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>

inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

struct Entry {
    std::string symbol;
    std::string timestamp;
    double price;
    int size;
    std::string exchange;
    std::string type;

    bool operator<(const Entry& other) const {
        if (timestamp != other.timestamp)
            return timestamp < other.timestamp;
        return symbol < other.symbol;
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << symbol << ", "
            << timestamp << ", "
            << price << ", "
            << size << ", "
            << exchange << ", "
            << type;
        return oss.str();
    }

    static Entry fromString(const std::string& line) {
        Entry entry;
        std::stringstream ss(line);
        std::string token;

        std::getline(ss, token, ',');
        entry.symbol = trim(token);

        std::getline(ss, token, ',');
        entry.timestamp = trim(token);

        std::getline(ss, token, ',');
        entry.price = std::stod(trim(token));

        std::getline(ss, token, ',');
        entry.size = std::stoi(trim(token));

        std::getline(ss, token, ',');
        entry.exchange = trim(token);

        std::getline(ss, token, ',');
        entry.type = trim(token);

        return entry;
    }

    static Entry fromPartialString(const std::string& line, const std::string& symbol) {
        Entry entry;
        std::stringstream ss(line);
        std::string token;

        entry.symbol = symbol;

        std::getline(ss, token, ',');
        entry.timestamp = trim(token);

        std::getline(ss, token, ',');
        entry.price = std::stod(trim(token));

        std::getline(ss, token, ',');
        entry.size = std::stoi(trim(token));

        std::getline(ss, token, ',');
        entry.exchange = trim(token);

        std::getline(ss, token, ',');
        entry.type = trim(token);

        return entry;
    }
};
