#include <bitset>

#include <calc.h>


void Computer::runner(std::stop_token st, size_t threadId, size_t loopNum) {
	Stat stat;
	for (int i = 1; i <= loopNum; ++i) {
		
		std::vector<std::vector<uint8_t>> grid;
		grid.resize(param.size);
		std::bitset<256> exists;
		for (int h = 0; h < param.size; ++h) {
			grid[h].resize(param.size);
			// fill
			for (int w = 0; w < param.size; ++w) {
				uint8_t randNum;
				while (true) {
					randNum = randomNum(1,param.maxNum);
					if (exists[randNum]) continue;
					exists.set(randNum);
					break;
				}
				grid[h][w] = randNum;
			}
		}
		
		// ビンゴ試行
		Card card(grid);

		if (param.markPos != std::pair{-1,-1}) {
			card.markPos(param.markPos.first,param.markPos.second);
		}
		
		exists.reset();
		while (!card.isBingo() && !st.stop_requested()) {
			uint8_t randNum = randomNum(1,param.maxNum);
			if (exists[randNum]) continue;
			++stat.count;
			exists.set(randNum);
			card.mark(randNum);
		}
		
		if (card.type & Card::Type::row) stat.row++;
		if (card.type & Card::Type::column) stat.column++;
		if (card.type & Card::Type::diagonal) stat.diagonal++;
	}
	
	std::lock_guard lock(mtx);
	mergedStats.row += stat.row;
	mergedStats.column += stat.column;
	mergedStats.diagonal += stat.diagonal;
	mergedStats.count += stat.count;

	completed.fetch_add(1, std::memory_order_relaxed);
	completed.notify_one();
}
