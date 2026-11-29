#include <algorithm>
#include <stdexcept>

#include <card.h>


Card::Card(uint8_t size): size(size) {
	if (size == 0 || size > maxSide) {
		throw std::invalid_argument("Card size must be between 1 and 15");
	}
	reset();
}

void Card::reset() {
	pos.fill(invalidIndex);
	marked.fill(0);
	rowCount.fill(0);
	columnCount.fill(0);
	diagonalCount.fill(0);
	type = 0;
}

void Card::setNumber(std::size_t index, uint8_t number) {
	if (index >= static_cast<std::size_t>(size) * size) {
		throw std::out_of_range("Card cell index is out of range");
	}
	pos[number] = static_cast<uint8_t>(index);
}

void Card::markIndex(uint8_t index) {
	if (marked[index]) return;
	marked[index] = 1;

	const uint8_t rowIndex = index / size;
	const uint8_t columnIndex = index % size;

	if (++rowCount[rowIndex] == size) {
		type |= Type::row;
	}
	if (++columnCount[columnIndex] == size) {
		type |= Type::column;
	}
	if (rowIndex == columnIndex && ++diagonalCount[0] == size) {
		type |= Type::diagonal;
	}
	if (rowIndex + columnIndex == size - 1 && ++diagonalCount[1] == size) {
		type |= Type::diagonal;
	}
}

bool Card::mark(uint8_t n) {
	const uint8_t index = pos[n];
	if (index == invalidIndex) return false;
	markIndex(index);
	return true;
}

void Card::markPos(int x, int y) {
	if (x < 0 || y < 0 || x >= size || y >= size) return;
	markIndex(static_cast<uint8_t>(x * size + y));
}

bool Card::isBingo() const {
	return type != 0;
}
