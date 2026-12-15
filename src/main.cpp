#include "CSVWriter.h"
#include "func.h"
#include "FireSimulator.h"

#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <limits>
#define NOMINMAX
#include <Windows.h>

 int FOREST_SIZE = 30;

int main() {

    SetConsoleCP(CP_UTF8);       // Ввод в UTF-8 (65001)
    SetConsoleOutputCP(CP_UTF8); // Вывод в UTF-8 (65001)

    // Начальное значение генератора случайных чисел.
    // По умолчанию используется 42.
    unsigned int seed = std::random_device{}();
    std::mt19937 generator(seed);
    std::cout << "Моделирование распространения лесного пожара\n";
    std::cout << "Начальное значение генератора: " << seed << '\n';
    printHelp();

    std::string command;
    // Основной цикл обработки команд.
    while (true) {
        FOREST_SIZE = 30;
        std::cout << "> ";

        if (!(std::cin >> command)) {
            break;
        }

        // Завершение программы.
        if (command == "exit") {
            break;
        }

        // Вывод справки.
        if (command == "help") {
            printHelp();
            continue;
        }

        if (command == "control_case") {
            FOREST_SIZE = 3;
            Forest forest = createForest(FOREST_SIZE);
            initializeForest(forest, 1);
            // Запускаем моделирование с выводом карты.
            FireResult result = simulateFire(forest, generator, false, true);
            std::cout << "\nРезультаты демонстрации:\n";
            std::cout << "Количество сгоревших деревьев: "
                      << result.burnedTrees << '\n';
            std::cout << "Длительность пожара: "
                      << result.durationMinutes << " мин.\n";
            std::cout << "Сгоревших деревьев правее десятого столбца: "
                      << result.burnedRightOfColumn10 << '\n';
            FOREST_SIZE = 30;
            continue;
        }

        // Установка seed.
        if (command == "set_seed") {
            unsigned int newSeed;
            if (std::cin >> newSeed) {
                seed = newSeed;
                generator.seed(seed);
                std::cout << "Начальное значение генератора установлено: "
                          << seed << '\n';
            }
            else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка: некорректное значение seed.\n";
            }
            continue;
        }

        // Демонстрация одного пожара.
        if (command == "demo") {
            int situation;
            if (!(std::cin >> situation) ||
                situation < 1 || situation > 3) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Используйте demo 1, demo 2 или demo 3.\n";
                continue;
            }

            Forest forest = createForest(FOREST_SIZE);
            initializeForest(forest, situation);
            // Запускаем моделирование с выводом карты.
            FireResult result = simulateFire(forest, generator, true, false);
            std::cout << "\nРезультаты демонстрации:\n";
            std::cout << "Количество сгоревших деревьев: "
                      << result.burnedTrees << '\n';
            std::cout << "Длительность пожара: "
                      << result.durationMinutes << " мин.\n";
            std::cout << "Сгоревших деревьев правее десятого столбца: "
                      << result.burnedRightOfColumn10 << '\n';
            continue;
        }

        // Определяем вариант леса по названию команды.
        const int situation = getSituation(command);

        if (situation == 0) {
            std::cout << "Неизвестная команда. Введите help.\n";
            std::string remainingInput;
            std::getline(std::cin, remainingInput);
            continue;
        }

        int experiments;

        std::string outputPath;

        // Получаем количество экспериментов и путь к CSV.
        if (!(std::cin >> experiments >> outputPath) || experiments <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Формат команды: " << command 
                      << " X Y, где X > 0, Y - имя файла таблицы\n";
            continue;
        }

        std::vector<FireResult> results;

        results.reserve(static_cast<std::size_t>(experiments));

        std::cout << "\nНачинается моделирование "
                  << experiments << " пожаров...\n";

        // Матрица создаётся один раз.
        Forest forest = createForest(FOREST_SIZE);

        // Проводим серию экспериментов.
        for (int i = 0; i < experiments; ++i) {

            // Возвращаем лес в исходное состояние.
            // Память повторно не выделяется, изменяются только значения
            // существующих элементов матрицы.
            initializeForest(forest, situation);

            // Проводим один пожар.
            FireResult result =
                simulateFire(forest, generator, false, false);

            results.push_back(result);
        }

        // Рассчитываем общую статистику.
        AggregateStatistics statistics =
            calculateStatistics(results);

        // Сохраняем результаты в CSV.
        if (!writeCsv(outputPath, results, statistics)) {

            std::cout << "Не удалось создать файл: "
                      << outputPath << '\n';

            continue;
        }

        // Выводим итоговую статистику.
        std::cout << "\nМоделирование завершено.\n";
        std::cout << "Количество экспериментов: "
                  << experiments << '\n';
        std::cout << "Средняя доля сгоревших деревьев: "
                  << statistics.averageBurnedFraction * 100.0
                  << "%\n";
        std::cout << "Средняя длительность пожара: "
                  << statistics.averageDuration
                  << " мин.\n";
        std::cout << "Процент пожаров, прошедших за полосу: "
                  << statistics.crossingPercentage
                  << "%\n";
        std::cout << "Результаты сохранены в файл: "
                  << outputPath << '\n';
    }

    return 0;
}