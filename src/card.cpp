#include <algorithm>

#include <card.h>


Card::Card(const std::vector<std::vector<uint8_t>>& grid) {
	h = grid.size();
	w = grid[0].size();
	marked.assign(h, std::vector<bool>(w, false));
	for (int i = 0; i < h; ++i)
		for (int j = 0; j < w; ++j)
			pos[grid[i][j]] = {i, j};
}

bool Card::mark(uint8_t n) {
	auto it = pos.find(n);
	if (it == pos.end()) return false;
	auto [i, j] = it->second;
	marked[i][j] = true;
	return true;
}

void Card::markPos(int x, int y) {
	marked[x][y] = true;
}

bool Card::isBingo() {
	// 行
	for (int i = 0; i < h; ++i)
		if (std::all_of(marked[i].begin(), marked[i].end(), [](bool b){return b;})) {
			type |= Type::row;
		}
	// 列
	for (int j = 0; j < w; ++j) {
		bool ok = true;
		for (int i = 0; i < h; ++i)
			if (!marked[i][j]) ok = false;
		if (ok) {
			type |= Type::column;
		}
	}
	// 斜め
	bool diag1 = true, diag2 = true;
	for (int i = 0; i < h; ++i) {
		if (!marked[i][i]) diag1 = false;
		if (!marked[i][w - 1 - i]) diag2 = false;
	}
	if (diag1 || diag2) {
		type |= Type::diagonal;
	}

	return type;
}
