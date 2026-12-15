#pragma once
#include "func.h"
#include <random>

// Результаты одного моделирования пожара.
struct FireResult {

    int burnedTrees = 0;

    // Продолжительность пожара в условных минутах.
    int durationMinutes = 0;

    // Количество сгоревших деревьев правее десятого столбца.
    int burnedRightOfColumn10 = 0;

    // Количество деревьев в лесу до начала пожара.
    int initialTrees = 0;
};

// Моделирование одного пожара.
FireResult simulateFire(
    Forest& forest,
    std::mt19937& generator,
    bool demo,
    bool control
);

// Вывод текущего состояния леса.
void printForest(const Forest& forest);