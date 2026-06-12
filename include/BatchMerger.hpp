#pragma once
#include <string>
#include <vector>

class BatchMerger {
public:
    static void mergeBatch(const std::vector<std::string>& batch, const std::string& outPath);
};
