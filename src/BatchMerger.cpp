#include "BatchMerger.hpp"
#include "FileParser.hpp"
#include <vector>
#include <string>
#include <queue>
#include <memory>
#include <fstream>
#include <functional>

void BatchMerger::mergeBatch(const std::vector<std::string>& inputFiles, const std::string& outputFile) {
    using PQItem = std::pair<Entry, std::shared_ptr<FileParser>>;
    auto cmp = [](const PQItem& a, const PQItem& b) {
        return b.first < a.first;
    };

    std::priority_queue<PQItem, std::vector<PQItem>, decltype(cmp)> pq(cmp);

    for (const auto& file : inputFiles) {
        auto symbol = file.substr(file.find_last_of("/") + 1);
        symbol = symbol.substr(0, symbol.find("."));
        auto parser = std::make_shared<FileParser>(file, symbol);
        if (auto opt = parser->nextEntry()) {
            pq.emplace(*opt, parser);
        }
    }

    std::ofstream out(outputFile);
    out << "Symbol, Timestamp, Price, Size, Exchange, Type\n";

    while (!pq.empty()) {
        auto [entry, parser] = pq.top(); pq.pop();
        out << entry.toString() << "\n";
        if (auto next = parser->nextEntry()) {
            pq.emplace(*next, parser);
        }
    }
}
