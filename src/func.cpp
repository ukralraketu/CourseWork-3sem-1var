#include <iostream>
#include "func.h"
#include <Windows.h>
// Выводит список доступных команд.
void printHelp() {
    
    std::cout
        << "\nДоступные команды:\n"

        << "control_case\n"
        << "    Демонстрация контрольного примера (размер леса = 3).\n\n"

        << "demo S\n"
        << "    Демонстрация одного пожара (S = 1, 2 или 3).\n\n"

        << "run_full_forest X Y\n"
        << "    X экспериментов для леса без противопожарной полосы.\n\n"

        << "run_safeline X Y\n"
        << "    X экспериментов для леса с пустым десятым столбцом.\n\n"

        << "run_broken_safeline X Y\n"
        << "    X экспериментов для полосы с тремя деревьями.\n\n"

        << "set_seed N\n"
        << "    Установить начальное значение генератора случайных чисел.\n\n"

        << "help\n"
        << "    Показать список команд.\n\n"

        << "exit\n"
        << "    Завершить программу.\n\n";
}

// Определяет вариант леса по названию команды.
int getSituation(const std::string& command) {

    if (command == "run_full_forest") {
        return 1;
    }

    if (command == "run_safeline") {
        return 2;
    }

    if (command == "run_broken_safeline") {
        return 3;
    }

    return 0;
}

void initializeForest(Forest& forest, int situation) {

    if (situation < 1 || situation > 3) {
        throw std::invalid_argument("Некорректный номер ситуации");
    }

    // Изначально все клетки заполнены обычными деревьями.
    for (auto& row : forest) {
        std::fill(row.begin(), row.end(), CellStatus::normal_tree);
    }

    // Во втором и третьем вариантах освобождаем десятый столбец.
    if (situation == 2 || situation == 3) {

        for (int row = 0; row < FOREST_SIZE; ++row) {
            forest[row][9] = CellStatus::empty;
        }
    }

    // В третьем варианте оставляем три дерева
    // в строках 14, 15 и 16 десятого столбца.
    if (situation == 3) {

        forest[13][9] = CellStatus::normal_tree;
        forest[14][9] = CellStatus::normal_tree;
        forest[15][9] = CellStatus::normal_tree;
    }
}

Forest createForest(int size) {
    return Forest(size, std::vector<CellStatus>(
        size, CellStatus::empty
    ));
}