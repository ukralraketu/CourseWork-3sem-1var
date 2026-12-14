#pragma once

#include <array>
#include <string>

// Размер леса согласно заданию.
constexpr int FOREST_SIZE = 30;

// Возможные состояния клеток леса.
enum class CellStatus {
    empty,          // Пустая клетка
    normal_tree,    // Обычное дерево
    burning_tree,   // Горящее дерево
    dead_tree       // Сгоревшее дерево
};

// Матрица леса размером 30 на 30.
using Forest = std::array<
    std::array<CellStatus,FOREST_SIZE>,
    FOREST_SIZE
>;

// Создание леса и настройка выбранной ситуации.
// 1 — лес без противопожарной полосы.
// 2 — лес с полностью пустым десятым столбцом.
// 3 — лес с тремя деревьями в десятом столбце.
void initializeForest(Forest& forest, int situation);

int getSituation(const std::string& command);
void printHelp();
