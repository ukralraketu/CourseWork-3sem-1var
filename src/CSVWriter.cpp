#include "CSVWriter.h"
#include <fstream>
#include <iomanip>

AggregateStatistics calculateStatistics(
    const std::vector<FireResult>& results
) {

    AggregateStatistics statistics;

    // Проверяем, что результаты экспериментов существуют.
    if (results.empty()) {
        return statistics;
    }

    int crossedFires = 0;

    double burnedFractionSum = 0.0;
    double durationSum = 0.0;

    // Проходим по результатам всех экспериментов.
    for (const FireResult& result : results) {

        // Рассчитываем долю сгоревших деревьев
        // относительно исходного количества деревьев.
        if (result.initialTrees > 0) {

            burnedFractionSum +=
                static_cast<double>(result.burnedTrees) /
                result.initialTrees;
        }

        // Суммируем продолжительность пожаров.
        durationSum += result.durationMinutes;

        // Проверяем, загорелось ли хотя бы одно дерево
        // правее десятого столбца.
        if (result.burnedRightOfColumn10 > 0) {

            ++crossedFires;
        }
    }

    const double experimentsCount =
        static_cast<double>(results.size());

    // Средняя доля сгоревших деревьев.
    statistics.averageBurnedFraction =
        burnedFractionSum / experimentsCount;

    // Средняя продолжительность пожара.
    statistics.averageDuration =
        durationSum / experimentsCount;

    // Процент пожаров, прошедших за полосу.
    statistics.crossingPercentage =
        100.0 * crossedFires / experimentsCount;

    return statistics;
}

bool writeCsv(
    const std::string& path,
    const std::vector<FireResult>& results,
    const AggregateStatistics& statistics
) {

    std::ofstream file(path);

    // Проверяем возможность создания файла.
    if (!file.is_open()) {
        return false;
    }

    file << "\xEF\xBB\xBF";


    // Заголовки CSV-таблицы.
    // Используем точку с запятой для совместимости
    // с русской версией Microsoft Excel.
    file << "Тип записи;Номер опыта;Сгоревшие деревья;"
            "Длительность пожара, мин;"
            "Сгоревшие правее 10-го столбца;"
            "Доля сгоревших;"
            "Пожар прошёл за полосу\n";

    // Записываем результаты каждого отдельного пожара.
    for (std::size_t i = 0; i < results.size(); ++i) {

        const FireResult& result = results[i];

        double burnedFraction = 0.0;

        if (result.initialTrees > 0) {

            burnedFraction =
                static_cast<double>(result.burnedTrees) /
                result.initialTrees;
        }

        file << "Опыт;"
             << i + 1 << ';'
             << result.burnedTrees << ';'
             << result.durationMinutes << ';'
             << result.burnedRightOfColumn10 << ';'
             << std::fixed << std::setprecision(6)
             << burnedFraction << ';'
             << (result.burnedRightOfColumn10 > 0 ? "Да" : "Нет")
             << '\n';
    }

    // Записываем итоговую статистику.
    file << "Средняя доля сгоревших деревьев;;;;;"
         << std::fixed << std::setprecision(6)
         << statistics.averageBurnedFraction << ";\n";

    file << "Средняя продолжительность пожара;;;"
         << statistics.averageDuration << ";;;\n";

    file << "Процент пожаров, прошедших за полосу;;;;;;"
         << statistics.crossingPercentage << "%\n";

    return true;
}