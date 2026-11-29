#include <algorithm>
#include <bitset>
#include <functional>
#include <random>
#include <stdexcept>

#include <calc.h>


void Computer::runner(std::stop_token st, std::latch& readyGate, std::latch& startGate, size_t threadId, size_t loopNum, Stat& outputStat) {
	std::seed_seq seedSeq{
		static_cast<uint32_t>(param.seed),
		static_cast<uint32_t>(param.seed >> 32),
		static_cast<uint32_t>(threadId),
		static_cast<uint32_t>(threadId >> 32)
	};
	std::mt19937 rng(seedSeq);
	std::uniform_int_distribution<int> numberDist(1, param.maxNum);

	Card card(static_cast<uint8_t>(param.size));
	Stat stat;
	std::bitset<256> usedNumbers;
	const std::size_t cellCount = static_cast<std::size_t>(param.size) * param.size;

	// 準備完了を通知し、全ワーカーが揃うまで待機する。
	readyGate.count_down();
	startGate.wait();

	for (size_t trial = 0; trial < loopNum && !st.stop_requested(); ++trial) {
		card.reset();
		usedNumbers.reset();

		// カード生成。2次元vectorを作らず、Cardへ直接格納する。
		for (std::size_t cell = 0; cell < cellCount; ++cell) {
			uint8_t randNum;
			do {
				randNum = static_cast<uint8_t>(numberDist(rng));
			} while (usedNumbers.test(randNum));

			usedNumbers.set(randNum);
			card.setNumber(cell, randNum);
		}

		if (param.markPos != std::pair{-1, -1}) {
			card.markPos(param.markPos.first, param.markPos.second);
		}

		// 抽選はカード生成とは独立した重複なしの系列。
		usedNumbers.reset();
		while (!card.isBingo() && !st.stop_requested()) {
			const uint8_t randNum = static_cast<uint8_t>(numberDist(rng));
			if (usedNumbers.test(randNum)) continue;

			++stat.count;
			usedNumbers.set(randNum);
			card.mark(randNum);
		}

		if (st.stop_requested()) break;
		if (card.type & Card::Type::row) stat.row++;
		if (card.type & Card::Type::column) stat.column++;
		if (card.type & Card::Type::diagonal) stat.diagonal++;
	}

	// ホットループ中はローカルに集計し、終了時に一度だけ共有領域へ格納する。
	outputStat = stat;
	completed.fetch_add(1, std::memory_order_relaxed);
	completed.notify_one();
}

Result Computer::run() {
	if (param.threadNum < 1 || param.loopNum < 1) {
		throw std::invalid_argument("ThreadNum and LoopNum must be at least 1");
	}

	const std::size_t workerCount = std::min(
		static_cast<std::size_t>(param.threadNum),
		static_cast<std::size_t>(param.loopNum)
	);
	const std::size_t baseLoopNum = static_cast<std::size_t>(param.loopNum) / workerCount;
	const std::size_t remainder = static_cast<std::size_t>(param.loopNum) % workerCount;

	threads.clear();
	threads.reserve(workerCount);
	completed.store(0, std::memory_order_relaxed);

	std::vector<Stat> workerStats(workerCount);
	std::latch readyGate(workerCount);
	std::latch startGate(1);

	try {
		for (std::size_t i = 0; i < workerCount; ++i) {
			const std::size_t assignedLoopNum = baseLoopNum + (i < remainder);
			threads.emplace_back([this, &readyGate, &startGate, i, assignedLoopNum, &stat = workerStats[i]](std::stop_token st) {
				runner(st, readyGate, startGate, i, assignedLoopNum, stat);
			});
		}
	} catch (...) {
		for (auto& thread : threads) thread.request_stop();
		const auto missingWorkers = workerCount - threads.size();
		readyGate.count_down(static_cast<std::ptrdiff_t>(missingWorkers));
		readyGate.wait();
		startGate.count_down();
		for (auto& thread : threads) {
			if (thread.joinable()) thread.join();
		}
		throw;
	}

	readyGate.wait();
	const auto startTime = Clock::now();
	startGate.count_down();

	std::size_t current = completed.load(std::memory_order_relaxed);
	while (current < workerCount) {
		completed.wait(current, std::memory_order_relaxed);
		current = completed.load(std::memory_order_relaxed);
	}
	const auto endTime = Clock::now();

	for (auto& thread : threads) {
		if (thread.joinable()) thread.join();
	}

	Stat mergedStats;
	for (const auto& stat : workerStats) {
		mergedStats += stat;
	}

	Result res;
	res.param = param;
	res.param.threadNum = static_cast<int>(workerCount);
	res.stat = mergedStats;
	res.durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
	return res;
}
