CXX = g++
CXXFLAGS = -std=c++17 -O2 -pthread -Iinclude

SRCS = main.cpp src/BatchMerger.cpp src/ThreadPool.cpp
TARGET = bestex_merge

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) *.o
