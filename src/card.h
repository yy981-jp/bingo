#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>



struct Card {
	std::unordered_map<uint8_t, std::pair<int, int>> pos; // 数字→位置
	std::vector<std::vector<bool>> marked; // マーク済み状態
	uint8_t h, w;

	uint8_t type = 0;
	
	enum Type: uint8_t {
		row			= 1 << 0,
		column		= 1 << 1,
		diagonal	= 1 << 2,
	};

	Card(const std::vector<std::vector<uint8_t>>& grid);
	bool mark(uint8_t n);
	void markPos(int x, int y);
	bool isBingo();
};
