#include <array>
#include <format>
#include <iostream>
#include <random>
#include <stdexcept>
#include <thread>

#include <CLI/CLI.hpp>

#include <calc.h>

int main(int argc, char *argv[]) {
	CLI::App app;
	Param param;

	const unsigned int hardwareThreads = std::thread::hardware_concurrency();
	param.threadNum = static_cast<int>(hardwareThreads ? hardwareThreads : 1);

	std::random_device rd;
	param.seed = (static_cast<uint64_t>(rd()) << 32) | static_cast<uint64_t>(rd());

	app.add_option("-s", param.size)->default_val(5);
	app.add_option("-n", param.maxNum)->default_val(75);
	app.add_option("-t", param.threadNum)->default_val(param.threadNum);
	app.add_option("-l", param.loopNum)->default_val(100000);
	app.add_option("--mark", param.markPos)->default_val(std::pair{-1, -1});
	app.add_option("--seed", param.seed)->default_val(param.seed);
	// app.add_option("-o", param.saveFile);

	CLI11_PARSE(app, argc, argv)

	if (param.size < 1 || param.size > 15)
		throw std::runtime_error("Size must be between 1 and 15");
	if (param.maxNum < 1 || param.maxNum > 255)
		throw std::runtime_error("MaxNum must be between 1 and 255");
	if (param.size * param.size > param.maxNum)
		throw std::runtime_error("Size^2 > MaxNum");
	if (param.threadNum < 1)
		throw std::runtime_error("ThreadNum must be at least 1");
	if (param.loopNum < 1)
		throw std::runtime_error("LoopNum must be at least 1");

	const auto [markX, markY] = param.markPos;
	const bool noMark = markX == -1 && markY == -1;
	const bool validMark = markX >= 0 && markY >= 0 && markX < param.size && markY < param.size;
	if (!noMark && !validMark) {
		throw std::runtime_error("Mark position must be -1,-1 or inside the card");
	}

	Computer core(param);
	Result res = core.run();

	std::cerr << std::format(
		"seed: {}\nthreads: {}\n{}秒\n\t横: {}\n\t縦: {}\n\t斜: {}\n平均試行回数: {}\n",
		res.param.seed,
		res.param.threadNum,
		static_cast<double>(res.durationMs) / 1000,
		res.stat.row,
		res.stat.column,
		res.stat.diagonal,
		static_cast<double>(res.stat.count) / res.param.loopNum
	);

	// seed, size, maxNum, loopNum, markPos.x, markPos.y,   durationMs, 合計試行回数, bg-row, bg-col, bg-dia
	std::cout << std::format(
		"{},{},{},{},{},{},{},{},{},{}\n",
		res.param.seed,
		res.param.size,
		res.param.maxNum,
		res.param.loopNum,
		res.param.markPos.first,
		res.param.markPos.second,
		
		res.durationMs,
		res.stat.count,
		res.stat.row,
		res.stat.column,
		res.stat.diagonal
	);
}
