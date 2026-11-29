#pragma once
#include <array>
#include <cstddef>
#include <cstdint>



struct Card {
	static constexpr uint8_t invalidIndex = 0xFF;
	static constexpr std::size_t maxCells = 255;
	static constexpr std::size_t maxSide = 15;

	std::array<uint8_t, 256> pos{}; // 数字→一次元位置。0xFFは未登録
	std::array<uint8_t, maxCells> marked{}; // マーク済み状態
	std::array<uint8_t, maxSide> rowCount{};
	std::array<uint8_t, maxSide> columnCount{};
	std::array<uint8_t, 2> diagonalCount{};
	uint8_t size;
	uint8_t type = 0;

	enum Type: uint8_t {
		row			= 1 << 0,
		column		= 1 << 1,
		diagonal	= 1 << 2,
	};

	explicit Card(uint8_t size);
	void reset();
	void setNumber(std::size_t index, uint8_t number);
	bool mark(uint8_t n);
	void markPos(int x, int y);
	bool isBingo() const;

private:
	void markIndex(uint8_t index);
};
