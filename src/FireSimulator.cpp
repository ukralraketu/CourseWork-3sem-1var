#include "FireSimulator.h"

#include <iostream>
#include <queue>
#include <utility>

// Выводит карту леса в консоль.
void printForest(const Forest& forest) {
    // Вывод номеров столбцов.
    std::cout << "    ";
    for (int column = 1; column <= FOREST_SIZE; ++column) {
        std::cout <<  " " << column % 10;
    }
    std::cout << '\n';
    // Вывод строк леса.
    for (int row = 0; row < FOREST_SIZE; ++row) {
        if (row + 1 < 10) {
            std::cout << ' ';
        }
        std::cout << row + 1 << "  ";
        for (int column = 0; column < FOREST_SIZE; ++column) {
            switch (forest[row][column]) {
                case CellStatus::empty:
                    std::cout << "🟫";
                    break;
                case CellStatus::normal_tree:
                    std::cout << "🟩";
                    break;
                case CellStatus::burning_tree:
                    std::cout << "🟨";
                    break;
                case CellStatus::dead_tree:
                    std::cout << "⬜";
                    break;
            }
        }
        std::cout << '\n';
    }
}


// Моделирование одного пожара.
FireResult simulateFire(
    Forest& forest,
    std::mt19937& generator,
    bool demo,
    bool control
) {

    FireResult result;

    // Подсчитываем количество деревьев до начала пожара.
    for (const auto& row : forest) {

        for (CellStatus cell : row) {

            if (cell != CellStatus::empty) {
                ++result.initialTrees;
            }
        }
    }

    // Очередь хранит координаты горящих деревьев.
    std::queue<std::pair<int, int>> fireQueue;

    // Начальное возгорание: строка 15, столбец 3.
    // В программе индексация начинается с нуля.
    if (control) {
        forest[0][0] = CellStatus::burning_tree;
        fireQueue.push({0, 0});
    } else {
        forest[14][2] = CellStatus::burning_tree;
        fireQueue.push({14, 2});
    }
    

    // Смещения для проверки четырёх соседей:
    // сверху, снизу, слева и справа.
    const int rowOffset[] = { -1, 1, 0, 0 };
    const int colOffset[] = { 0, 0, -1, 1 };

    // Вероятность распространения огня составляет 65%.
    std::bernoulli_distribution ignition(0.65);

    // Начальное состояние леса для демонстрационного режима.
    if (demo || control) {
        std::cout << "\nНачальное состояние леса:\n";
        printForest(forest);
    }
    
    // Пожар продолжается, пока очередь не опустеет.
    while (!fireQueue.empty()) {

        if (control) {
            std::cout << "\nРабота рандомайзера на этом этапе:";
        }
        // Запоминаем количество горящих деревьев
        // в начале текущей условной минуты.
        const std::size_t burningAtStart = fireQueue.size();

        // Обрабатываем только деревья, которые уже горели
        // в начале текущей минуты.
        for (std::size_t i = 0; i < burningAtStart; ++i) {

            // Получаем координаты первого дерева из очереди.
            const auto [row, column] = fireQueue.front();

            fireQueue.pop();

            // Проверяем всех четырёх соседей.
            for (int direction = 0; direction < 4; ++direction) {

                const int nextRow = row + rowOffset[direction];
                const int nextColumn = column + colOffset[direction];

                // Проверяем выход за границы леса.
                if (nextRow < 0 || nextRow >= FOREST_SIZE ||
                    nextColumn < 0 || nextColumn >= FOREST_SIZE) {

                    continue;
                }

                // Поджечь можно только обычное дерево.
                if (forest[nextRow][nextColumn] != CellStatus::normal_tree) {

                    continue;
                }
                // Проверяем вероятность распространения огня.
                if (ignition(generator)) {
                    if(control) std::cout << " true";
                    // Переводим дерево в состояние горящего.
                    forest[nextRow][nextColumn] = CellStatus::burning_tree;

                    // Добавляем его координаты в конец очереди.
                    fireQueue.push({ nextRow, nextColumn });
                }
                else {
                    if (control) std::cout << " false";
                }
            }

            // После обработки соседей дерево становится сгоревшим.
            forest[row][column] = CellStatus::dead_tree;

            ++result.burnedTrees;

            // Столбцы правее десятого — с 11-го по 30-й.
            if (column >= 10) {

                ++result.burnedRightOfColumn10;
            }
        }

        // Одна условная минута завершена.
        ++result.durationMinutes;

        // Выводим карту после каждой условной минуты.
        if (demo || control) {

            std::cout << "\nПосле условной минуты "
                      << result.durationMinutes << ":\n";

            std::cout << "Сгорело деревьев: "
                      << result.burnedTrees << '\n';

            std::cout << "Осталось горящих деревьев: "
                      << fireQueue.size() << '\n';

            printForest(forest);
        }
    }

    return result;
}