#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <iomanip>
#include <getopt.h>
#include <sstream>
#include <stdexcept>

// Функция для вычисления среднего арифметического
double calculateMean(const std::vector<double>& numbers) {
    if (numbers.empty()) {
        throw std::invalid_argument("Недостаточно операндов для вычисления среднего");
    }

    double sum = 0.0;
    for (double num : numbers) {
        sum += num;
    }
    return sum / numbers.size();
}

// Функция для вычисления медианы
double calculateMedian(std::vector<double> numbers) {
    if (numbers.empty()) {
        throw std::invalid_argument("Недостаточно операндов для вычисления медианы");
    }

    // Сортируем копию массива
    std::sort(numbers.begin(), numbers.end());

    size_t size = numbers.size();
    if (size % 2 == 0) {
        // Четное количество элементов - среднее двух центральных
        return (numbers[size/2 - 1] + numbers[size/2]) / 2.0;
    } else {
        // Нечетное количество элементов - центральный элемент
        return numbers[size/2];
    }
}

// Функция для вывода справки
void printHelp(const char* programName) {
    std::cout << "Статистический калькулятор\n";
    std::cout << "Использование: " << programName << " [ОПЦИИ] ОПЕРАНДЫ...\n\n";
    std::cout << "ОПЦИИ:\n";
    std::cout << "  -m, --mean      Вычислить среднее арифметическое\n";
    std::cout << "  -d, --median    Вычислить медиану\n";
    std::cout << "  -h, --help      Показать эту справку\n\n";
    std::cout << "ОПЕРАНДЫ:\n";
    std::cout << "  От 7 до 9 числовых значений (например: 1.5 -2.3 4.7 -8.1 3.2 6.4 5.9)\n";
    std::cout << "  Отрицательные числа поддерживаются\n\n";
    std::cout << "Примеры:\n";
    std::cout << "  " << programName << " --mean 1 2 3 -4 5 -6 7\n";
    std::cout << "  " << programName << " -d 1.5 -2.3 4.7 8.1 -3.2 6.4 5.9 2.8 -1.1\n";
}

// Функция для проверки количества операндов
bool validateOperandCount(size_t count) {
    return count >= 7 && count <= 9;
}

// Функция для преобразования строки в число
double parseNumber(const std::string& str) {
    try {
        return std::stod(str);
    } catch (const std::exception& e) {
        throw std::invalid_argument("Неверный формат числа: " + str);
    }
}

int main(int argc, char *argv[]) {
    // Если нет аргументов, выводим справку
    if (argc == 1) {
        printHelp(argv[0]);
        return 0;
    }

    // Опции для getopt - ВАЖНО: начинаем с '+' чтобы остановиться на первом не-опции
    const char* short_options = "+mdh";  // Плюс в начале для остановки на первом не-опции
    struct option long_options[] = {
        {"mean", no_argument, 0, 'm'},
        {"median", no_argument, 0, 'd'},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };

    // Переменные для хранения выбранной операции
    bool calculate_mean = false;
    bool calculate_median = false;

    // Разбор опций с помощью getopt
    int opt;
    int option_index = 0;

    // Используем short_options в вызове getopt_long
    while ((opt = getopt_long(argc, argv, short_options, long_options, &option_index)) != -1) {
        switch (opt) {
            case 'm':
                calculate_mean = true;
                break;
            case 'd':
                calculate_median = true;
                break;
            case 'h':
                printHelp(argv[0]);
                return 0;
            case '?':
                std::cerr << "Неизвестная опция. Используйте -h для справки.\n";
                return 1;
            default:
                return 1;
        }
    }

    // Проверка, что выбрана ровно одна операция
    if (!calculate_mean && !calculate_median) {
        std::cerr << "Ошибка: необходимо указать операцию.\n\n";
        printHelp(argv[0]);
        return 1;
    }

    if (calculate_mean && calculate_median) {
        std::cerr << "Ошибка: нельзя указать обе операции одновременно.\n\n";
        printHelp(argv[0]);
        return 1;
    }

    // Сбор операндов (все что осталось после optind)
    std::vector<double> operands;
    for (int i = optind; i < argc; i++) {
        try {
            double num = parseNumber(argv[i]);
            operands.push_back(num);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
            return 1;
        }
    }

    // Проверка количества операндов
    if (!validateOperandCount(operands.size())) {
        std::cerr << "Ошибка: количество операндов должно быть от 7 до 9. Получено: "
                  << operands.size() << "\n";
        return 1;
    }

    // Выполнение вычислений
    try {
        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Операнды: ";
        for (size_t i = 0; i < operands.size(); i++) {
            std::cout << operands[i];
            if (i < operands.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";

        if (calculate_mean) {
            double result = calculateMean(operands);
            std::cout << "Среднее арифметическое: " << result << "\n";
        } else if (calculate_median) {
            double result = calculateMedian(operands);
            std::cout << "Медиана: " << result << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Ошибка вычисления: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
