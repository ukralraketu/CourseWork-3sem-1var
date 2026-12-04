#pragma once

#include "Tree.h"
#include <array>
#include <memory>

class Forest {
public:
    static constexpr int SIZE = 30;

private:
    std::array<std::array<std::unique_ptr<Cell>, SIZE>, SIZE> cells_;

public:
    Forest();

    // Создаёт лес заново для выбранного варианта.
    void reset(int situation);

    Cell* getCell(int row, int column);
    const Cell* getCell(int row, int column) const;
    Tree* getTree(int row, int column);
    const Tree* getTree(int row, int column) const;

    int countTrees() const;
};
