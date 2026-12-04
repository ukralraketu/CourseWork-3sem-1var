#include "Forest.h"
#include <iostream>

Forest::Forest() {
    reset(1);
}

void Forest::reset(int situation) {
    // Все координаты внутри программы начинаются с нуля.
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            cells_[row][column] = std::make_unique<Tree>(row, column);
        }
    }

    // Во втором и третьем вариантах освобождаем десятый столбец.
    if (situation == 2 || situation == 3) {
        for (int row = 0; row < SIZE; ++row) {
            cells_[row][9] = std::make_unique<Cell>(CellType::Empty, row, 9);
        }
    }

    // В третьем варианте оставляем три дерева в полосе:
    // строки 14, 15 и 16 (нумерация в задании начинается с единицы).
    if (situation == 3) {
        for (int row = 13; row <= 15; ++row) {
            cells_[row][9] = std::make_unique<Tree>(row, 9);
        }
    }
}

Cell* Forest::getCell(int row, int column) {
    if (row < 0 || row >= SIZE || column < 0 || column >= SIZE) {
        return nullptr;
    }
    return cells_[row][column].get();
}

const Cell* Forest::getCell(int row, int column) const {
    if (row < 0 || row >= SIZE || column < 0 || column >= SIZE) {
        return nullptr;
    }
    return cells_[row][column].get();
}

Tree* Forest::getTree(int row, int column) {
    return dynamic_cast<Tree*>(getCell(row, column));
}

const Tree* Forest::getTree(int row, int column) const {
    return dynamic_cast<const Tree*>(getCell(row, column));
}

int Forest::countTrees() const {
    int result = 0;
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            if (getCell(row, column)->getType() == CellType::Tree) {
                ++result;
            }
        }
    }
    return result;
}