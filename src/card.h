#pragma once
#include <array>
#include <bitset>
#include <cstdint>
#include <vector>



struct Card {
	std::array<uint8_t, 256> posRow{};
	std::array<uint8_t, 256> posColumn{};
	std::bitset<256> exists;
	std::vector<uint8_t> marked; // マーク済み状態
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
