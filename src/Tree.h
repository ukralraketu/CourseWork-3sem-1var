#pragma once

#include "Cell.h"
#include <random>

// Возможные состояния дерева во время пожара.
enum class TreeStatus {
    Normal,
    Burning,
    Ash
};

// Дерево является специализированной клеткой леса.
class Tree : public Cell {
private:
    TreeStatus status_;

public:
    Tree(int x, int y);

    TreeStatus getStatus() const;
    void setStatus(TreeStatus status);
    bool spreadFire(double probability, std::mt19937& generator);
};
