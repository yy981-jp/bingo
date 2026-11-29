#include <chrono>
#include <vector>
#include <mutex>
#include <thread>
#include <stop_token>
#include <filesystem>
namespace fs = std::filesystem;

#include <y9inc/random.h>

#include <card.h>


struct Param {
	int size, maxNum;
	int threadNum, loopNum;
	std::pair<int,int> markPos;
	fs::path saveFile;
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
	size_t threadNum;
	std::vector<std::jthread> threads;
	std::mutex mtx;
	std::atomic<size_t> completed = 0;
	Stat mergedStats;

	void runner(std::stop_token st, size_t threadId, size_t loopNum);

	using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

	TimePoint startTime, endTime;


public:
	Computer(Param param): param(param) {
		threadNum = param.threadNum - 1;
		threads.reserve(threadNum + 1);
	}

	Result run() {
		// start
		int surplus = param.loopNum % threadNum;
		int npt = param.loopNum / threadNum;

		for (size_t i = 0; i < threadNum; ++i)
			threads.emplace_back(&Computer::runner, this, i, npt);
		threads.emplace_back(&Computer::runner, this, param.threadNum, surplus);

		startTime = Clock::now();


		// wait
		size_t current = 0;
		while (current < threads.size()) {
			completed.wait(current, std::memory_order_relaxed);
			current = completed.load(std::memory_order_relaxed);
		}


		// end
		Clock::duration duration = Clock::now() - startTime;
		for (auto& th: threads) {
			th.join();
		}
		
		Result res;
		res.param = param;
		res.stat = mergedStats;
		res.durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

		return res;
	}
};
