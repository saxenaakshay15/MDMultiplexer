#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <thread>
#include <algorithm>
#include <mutex>

#include "Unittest.hpp"
#include "ThreadPool.hpp"
#include "BatchMerger.hpp"
namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    std::string inputDir = (argc > 1) ? argv[1] : "./data";
    int batchSize = (argc > 2) ? std::stoi(argv[2]) : 5;
    std::string tempDir = "./tmp";
    std::string finalOutput = (argc > 3) ? argv[3] : "merged_output.txt";

    std::vector<std::string> inputFiles;
    for (const auto& entry : std::filesystem::directory_iterator(inputDir)) {
        inputFiles.push_back(entry.path());
    }

    std::filesystem::create_directory(tempDir);

    ThreadPool pool(std::thread::hardware_concurrency());

    int level = 0;
    std::vector<std::string> files = inputFiles;

    while (files.size() > 1) {
        std::vector<std::string> nextLevelFiles;
        std::mutex nextLevelMutex;

        for (size_t i = 0; i < files.size(); i += batchSize) {
            std::vector<std::string> batch(
                files.begin() + i,
                files.begin() + std::min(i + batchSize, files.size())
            );

            std::string outFile = tempDir + "/level" + std::to_string(level) + "_batch" + std::to_string(i / batchSize) + ".txt";

            pool.enqueue([batch, outFile, &nextLevelFiles, &nextLevelMutex]() {
                BatchMerger::mergeBatch(batch, outFile);  //merge batch
                {
                    std::lock_guard<std::mutex> lock(nextLevelMutex);
                    nextLevelFiles.push_back(outFile);
                }
            });
        }

        pool.wait();  //waiting for merges end
        files = std::move(nextLevelFiles);
        ++level;
    }

    std::rename(files[0].c_str(), finalOutput.c_str());


    std::cout << "Merge complete. Output written to " << finalOutput << "\n";

    // Unittest.hpp
    testMergedOutput(finalOutput, inputFiles);

    return 0;
}
