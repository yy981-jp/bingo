#include <algorithm>

#include <card.h>


Card::Card(const std::vector<std::vector<uint8_t>>& grid) {
	h = grid.size();
	w = grid[0].size();
	marked.assign(static_cast<std::size_t>(h) * w, 0);
	for (std::size_t i = 0; i < h; ++i)
		for (std::size_t j = 0; j < w; ++j) {
			const uint8_t n = grid[i][j];
			posRow[n] = i;
			posColumn[n] = j;
			exists.set(n);
		}
}

bool Card::mark(uint8_t n) {
	if (!exists.test(n)) return false;
	const std::size_t index = static_cast<std::size_t>(posRow[n]) * w + posColumn[n];
	marked[index] = 1;
	return true;
}

void Card::markPos(int x, int y) {
	marked[static_cast<std::size_t>(x) * w + y] = 1;
}

bool Card::isBingo() {
	// 行
	for (std::size_t i = 0; i < h; ++i) {
		const auto begin = marked.begin() + i * w;
		const auto end = begin + w;
		if (std::all_of(begin, end, [](uint8_t b){return b != 0;})) {
			type |= Type::row;
		}
	}
	// 列
	for (std::size_t j = 0; j < w; ++j) {
		bool ok = true;
		for (std::size_t i = 0; i < h; ++i)
			if (!marked[i * w + j]) ok = false;
		if (ok) {
			type |= Type::column;
		}
	}
	// 斜め
	bool diag1 = true, diag2 = true;
	for (std::size_t i = 0; i < h; ++i) {
		if (!marked[i * w + i]) diag1 = false;
		if (!marked[i * w + (w - 1 - i)]) diag2 = false;
	}
	if (diag1 || diag2) {
		type |= Type::diagonal;
	}

	return type != 0;
}
