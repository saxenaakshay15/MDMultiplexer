# MDMultiplexer

A multithreaded **k-way external merge** that combines many per-symbol market-data
files into a single, timestamp-ordered *multiplexed* feed.

Each input file holds the tick data for one instrument (e.g. `CSCO`, `MSFT`) sorted
by timestamp. MDMultiplexer interleaves them into one global stream sorted by
`(timestamp, symbol)`, stamping each row with its source symbol — the same way a
market-data multiplexer combines multiple exchange feeds into one consolidated tape.

## How it works

The merge runs as a **parallel, hierarchical tournament**:

1. The input files are split into batches of `batchSize` files.
2. Each batch is merged concurrently by a worker from a [`ThreadPool`](include/ThreadPool.hpp)
   using a min-heap (`std::priority_queue`) k-way merge in
   [`BatchMerger::mergeBatch`](src/BatchMerger.cpp). Output goes to `./tmp/levelN_batchM.txt`.
3. The batch outputs become the inputs for the next level. Steps 1–2 repeat until a
   single file remains, which is renamed to the final output.
4. [`Unittest.hpp`](Unittest.hpp) verifies the result exists, is sorted by timestamp,
   and has a row count equal to the sum of all inputs.

Because the merge is streaming (one [`FileParser`](include/FileParser.hpp) reads a line
at a time per file), memory use stays bounded regardless of total data size.

## Data format

**Input** — one file per symbol; the symbol is taken from the filename. Header row
followed by comma-separated ticks:

```
Timestamp, Price, Size, Exchange, Type
2021-03-05 10:00:00.123, 46.14, 120, NYSE_ARCA, Ask
2021-03-05 10:00:00.123, 46.13, 110, NSX, Bid
```

**Output** — a `Symbol` column is prepended and all symbols are interleaved by timestamp:

```
Symbol, Timestamp, Price, Size, Exchange, Type
CSCO, 2021-03-05 10:00:00.123, 46.14, 120, NYSE_ARCA, Ask
MSFT, 2021-03-05 10:00:00.123, 228.5, 120, NYSE, Ask
```

See [`MultiplexedFile.txt`](MultiplexedFile.txt) for a fuller example.

## Build

Requires a C++17 compiler with pthreads (`g++` or `clang++`).

```sh
make
```

This produces the `bestex_merge` executable.

## Run

```sh
./bestex_merge [inputDir] [batchSize] [outputFile]
```

| Argument     | Default            | Description                                    |
|--------------|--------------------|------------------------------------------------|
| `inputDir`   | `./data`           | Directory of per-symbol input files            |
| `batchSize`  | `5`                | Files merged per batch / tournament fan-in     |
| `outputFile` | `merged_output.txt`| Final multiplexed output path                  |

Example:

```sh
./bestex_merge ./data 5 merged_output.txt
```

Intermediate batch files are written to `./tmp/`.

## Generating sample data

[`file_generation_script.sh`](file_generation_script.sh) fans out a seed file into
several numbered copies under `data/`, handy for exercising the multi-level merge:

```sh
sh file_generation_script.sh
```

## Project layout

```
main.cpp                 Orchestrates the level-by-level parallel merge
include/Entry.hpp        Tick record: parse, compare, serialize
include/FileParser.hpp   Streaming line-by-line reader for one input file
include/BatchMerger.hpp  Batch (k-way) merge interface
include/ThreadPool.hpp   Fixed-size worker pool interface
src/BatchMerger.cpp      Heap-based k-way merge of a batch
src/ThreadPool.cpp       Thread pool with enqueue/wait
Unittest.hpp             Post-merge correctness checks
makefile                 Build configuration
data/                    Sample per-symbol input files
```
