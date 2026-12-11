#pragma once
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <latch>
#include <stop_token>
#include <thread>
#include <utility>
#include <vector>

#include <card.h>

namespace fs = std::filesystem;


struct Param {
	int size = 3, maxNum = 75;
	int threadNum = 1, loopNum = 100000;
	std::pair<int, int> markPos{-1, -1};
	// fs::path saveFile;
	uint64_t seed = 0;
};

// ビンゴカード結果
struct Stat {
	uint64_t row = 0, column = 0, diagonal = 0, count = 0;

	Stat& operator+=(const Stat& other) {
		row += other.row;
		column += other.column;
		diagonal += other.diagonal;
		count += other.count;
		return *this;
	}
};

struct Result {
	Param param;
	Stat stat;
	size_t durationMs;
};


class Computer {
	Param param;
	std::vector<std::jthread> threads;
	std::atomic<size_t> completed = 0;

	void runner(std::stop_token st, std::latch& readyGate, std::latch& startGate, size_t threadId, size_t loopNum, Stat& outputStat);

	using Clock = std::chrono::steady_clock;

public:
	explicit Computer(Param param): param(std::move(param)) {}
	Result run();
};
