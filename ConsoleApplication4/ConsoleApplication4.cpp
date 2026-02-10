#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <chrono>
#include <fstream>
#include <locale>
#ifdef _WIN32
#include <windows.h>
#endif

// Структура для хранения статистики сортировки
struct SortStats {
    long long comparisons = 0;
    long long swaps = 0;
    double time_ms = 0.0;
};

// Сброс статистики
void resetStats(SortStats& stats) {
    stats.comparisons = 0;
    stats.swaps = 0;
    stats.time_ms = 0.0;
}

// Сортировка пузырьком
void bubbleSort(std::vector<int>& arr, SortStats& stats) {
    resetStats(stats);
    auto start = std::chrono::high_resolution_clock::now();

    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            stats.comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                stats.swaps++;
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    stats.time_ms = duration.count() / 1000.0;
}

// Сортировка вставками
void insertionSort(std::vector<int>& arr, SortStats& stats) {
    resetStats(stats);
    auto start = std::chrono::high_resolution_clock::now();

    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        stats.comparisons++;
        while (j >= 0 && arr[j] > key) {
            stats.comparisons++;
            arr[j + 1] = arr[j];
            stats.swaps++;
            j--;
        }
        if (j >= 0 && arr[j] <= key) {
            stats.comparisons++;
        }
        arr[j + 1] = key;
        if (j + 1 != i) {
            stats.swaps++;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    stats.time_ms = duration.count() / 1000.0;
}

// Сортировка выбором
void selectionSort(std::vector<int>& arr, SortStats& stats) {
    resetStats(stats);
    auto start = std::chrono::high_resolution_clock::now();

    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            stats.comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            std::swap(arr[i], arr[min_idx]);
            stats.swaps++;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    stats.time_ms = duration.count() / 1000.0;
}

// Генерация случайного массива
std::vector<int> generateRandomArray(int size) {
    std::vector<int> arr(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 10000);

    for (int i = 0; i < size; i++) {
        arr[i] = dis(gen);
    }
    return arr;
}

// Копирование массива
std::vector<int> copyArray(const std::vector<int>& arr) {
    return std::vector<int>(arr.begin(), arr.end());
}

// Проверка отсортированности массива
bool isSorted(const std::vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

// Вывод статистики
void printStats(const std::string& algorithm, int size, const SortStats& stats) {
    std::cout << std::left << std::setw(20) << algorithm
        << std::setw(10) << size
        << std::setw(20) << stats.comparisons
        << std::setw(20) << stats.swaps
        << std::setw(15) << std::fixed << std::setprecision(3) << stats.time_ms << " ms"
        << std::endl;
}

int main() {
    // Настройка русского языка для Windows
#ifdef _WIN32
    SetConsoleOutputCP(65001); // UTF-8
    SetConsoleCP(65001); // UTF-8
    // Альтернативно можно использовать CP866 для русской консоли
    // SetConsoleOutputCP(866);
    // SetConsoleCP(866);
#endif

// Установка локали
    try {
        std::locale::global(std::locale(""));
    }
    catch (...) {
        // Если не удалось установить локаль, продолжаем работу
    }

    std::vector<int> sizes = { 10, 100, 1000 };

    std::cout << "================================================================================\n";
    std::cout << "                    АНАЛИЗ АЛГОРИТМОВ СОРТИРОВКИ\n";
    std::cout << "================================================================================\n";
    std::cout << std::left << std::setw(20) << "Алгоритм"
        << std::setw(10) << "Размер"
        << std::setw(20) << "Проверок"
        << std::setw(20) << "Перестановок"
        << std::setw(15) << "Время"
        << std::endl;
    std::cout << "--------------------------------------------------------------------------------\n";

    // Файл для записи результатов
    std::ofstream report("report.txt", std::ios::binary);
    // Добавляем BOM для UTF-8 для правильного отображения в редакторах
    unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
    report.write(reinterpret_cast<const char*>(bom), 3);
    report << "================================================================================\n";
    report << "                    АНАЛИЗ АЛГОРИТМОВ СОРТИРОВКИ\n";
    report << "================================================================================\n";
    report << std::left << std::setw(20) << "Алгоритм"
        << std::setw(10) << "Размер"
        << std::setw(20) << "Проверок"
        << std::setw(20) << "Перестановок"
        << std::setw(15) << "Время (мс)"
        << std::endl;
    report << "--------------------------------------------------------------------------------\n";

    for (int size : sizes) {
        // Генерируем случайный массив
        std::vector<int> original = generateRandomArray(size);

        // Тестируем каждый алгоритм
        std::vector<std::string> algorithms = { "Пузырьком", "Вставками", "Выбором" };
        std::vector<void(*)(std::vector<int>&, SortStats&)> sortFunctions = {
            bubbleSort, insertionSort, selectionSort
        };

        for (size_t i = 0; i < algorithms.size(); i++) {
            std::vector<int> arr = copyArray(original);
            SortStats stats;

            sortFunctions[i](arr, stats);

            // Проверяем корректность сортировки
            if (!isSorted(arr)) {
                std::cerr << "ОШИБКА: Массив не отсортирован! (" << algorithms[i] << ", размер " << size << ")\n";
            }

            printStats(algorithms[i], size, stats);
            report << std::left << std::setw(20) << algorithms[i]
                << std::setw(10) << size
                << std::setw(20) << stats.comparisons
                << std::setw(20) << stats.swaps
                << std::setw(15) << std::fixed << std::setprecision(3) << stats.time_ms
                << std::endl;
        }
        std::cout << "--------------------------------------------------------------------------------\n";
        report << "--------------------------------------------------------------------------------\n";
    }

    std::cout << "\nРезультаты сохранены в файл report.txt\n";

    // Анализ результатов
    report << "\n================================================================================\n";
    report << "                              АНАЛИЗ РЕЗУЛЬТАТОВ\n";
    report << "================================================================================\n\n";

    report << "1. СОРТИРОВКА ПУЗЫРЬКОМ:\n";
    report << "   - Сложность: O(n²) по времени и O(1) по памяти\n";
    report << "   - Характеристики:\n";
    report << "     * Максимальное количество проверок: n*(n-1)/2\n";
    report << "     * Количество перестановок зависит от исходного порядка элементов\n";
    report << "     * Стабильный алгоритм (сохраняет порядок равных элементов)\n";
    report << "     * Наименее эффективный из трех алгоритмов\n\n";

    report << "2. СОРТИРОВКА ВСТАВКАМИ:\n";
    report << "   - Сложность: O(n²) по времени в худшем случае, O(n) в лучшем, O(1) по памяти\n";
    report << "   - Характеристики:\n";
    report << "     * Эффективен для небольших массивов и почти отсортированных данных\n";
    report << "     * Количество проверок: от n-1 (лучший случай) до n*(n-1)/2 (худший случай)\n";
    report << "     * Количество перестановок равно количеству инверсий\n";
    report << "     * Стабильный алгоритм\n";
    report << "     * Часто используется как часть более сложных алгоритмов\n\n";

    report << "3. СОРТИРОВКА ВЫБОРОМ:\n";
    report << "   - Сложность: O(n²) по времени и O(1) по памяти\n";
    report << "   - Характеристики:\n";
    report << "     * Всегда выполняет одинаковое количество проверок: n*(n-1)/2\n";
    report << "     * Количество перестановок всегда равно n-1 (минимально возможное)\n";
    report << "     * Нестабильный алгоритм (может менять порядок равных элементов)\n";
    report << "     * Простой в реализации, но неэффективный для больших массивов\n\n";

    report << "ВЫВОДЫ:\n";
    report << "- Все три алгоритма имеют квадратичную сложность O(n²)\n";
    report << "- Для малых массивов (10-100 элементов) разница в производительности незначительна\n";
    report << "- Для больших массивов (1000+ элементов) рекомендуется использовать более эффективные\n";
    report << "  алгоритмы (быстрая сортировка, сортировка слиянием, пирамидальная сортировка)\n";
    report << "- Сортировка вставками показывает лучшие результаты на почти отсортированных данных\n";
    report << "- Сортировка выбором имеет предсказуемое количество операций, но неэффективна\n";

    report.close();

    return 0;
}

