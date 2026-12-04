#include "Tree.h"

Tree::Tree(int x, int y)
    : Cell(CellType::Tree, x, y), status_(TreeStatus::Normal) {
}

TreeStatus Tree::getStatus() const {
    return status_;
}

void Tree::setStatus(TreeStatus status) {
    status_ = status;
}

bool Tree::spreadFire(double probability, std::mt19937& generator) {
    // Только горящее дерево может распространять огонь.
    if (status_ != TreeStatus::Burning) {
        return false;
    }

    // Для каждого соседа вызывается отдельная проверка вероятности.
    std::bernoulli_distribution distribution(probability);
    return distribution(generator);
}
