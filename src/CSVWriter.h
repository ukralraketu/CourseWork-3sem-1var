#pragma once

#include "FireSimulator.h"
#include <vector>
#include <string>

// Итоговая статистика серии экспериментов.
struct AggregateStatistics {

    // Средняя доля сгоревших деревьев.
    double averageBurnedFraction = 0.0;

    // Средняя продолжительность пожара.
    double averageDuration = 0.0;

    // Процент пожаров, прошедших за противопожарную полосу.
    double crossingPercentage = 0.0;
};

// Расчёт общей статистики.
AggregateStatistics calculateStatistics(
    const std::vector<FireResult>& results
);

// Записывает результаты экспериментов в CSV.
bool writeCsv(
    const std::string& path,
    const std::vector<FireResult>& results,
    const AggregateStatistics& statistics
);