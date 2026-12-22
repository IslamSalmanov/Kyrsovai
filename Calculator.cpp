#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cctype>

using namespace std;

constexpr double PI = 3.14159265358979323846;
const string HISTORY_FILE = "history.txt";

// Убираем пробелы в начале и конце строки
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// Перевод строки в нижний регистр
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(),
              [](unsigned char c) { return tolower(c); });
    return str;
}

// Устранение погрешности вычислений с плавающей точкой около нуля (например, cos(90°))
double cleanZero(double val) {
    return (abs(val) < 1e-12) ? 0.0 : val;
}

// Загрузка истории из текстового файла
bool loadHistory(vector<string>& history, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    history.clear();
    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (!line.empty()) {
            history.push_back(line);
        }
    }
    return true;
}

// Сохранение истории в текстовый файл
bool saveHistory(const vector<string>& history, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Предупреждение: не удалось сохранить историю в файл " << filename << ".\n";
        return false;
    }

    for (size_t i = 0; i < history.size(); ++i) {
        out << history[i] << "\n";
    }
    if (!out.good()) {
        cout << "Предупреждение: ошибка записи в файл " << filename << ".\n";
        return false;
    }
    return true;
}

// Добавление записи в историю с немедленным сохранением в файл
void addHistoryRecord(vector<string>& history, const string& record) {
    history.push_back(record);
    saveHistory(history, HISTORY_FILE);
}

// Вычисление факториала
bool calcFactorial(double n, unsigned long long& result, string& errorMsg) {
    if (n < 0 || floor(n) != n) {
        errorMsg = "Ошибка: факториал определён только для целых неотрицательных чисел.";
        return false;
    }
    if (n > 20) {
        errorMsg = "Ошибка: слишком большое число для факториала (максимум 20).";
        return false;
    }
    result = 1;
    for (int i = 2; i <= static_cast<int>(n); ++i) {
        result *= i;
    }
    return true;
}

void printHelp() {
    cout << "\n"
         << "========================= Инженерный консольный калькулятор ==========================\n"
         << "\n"
         << "============================Доступные операции и функции=============================\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  Базовые:        |  +, -, *, /, % (остаток), ^ (степень) [пример: 2 ^ 8]\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  Тригонометрия:  | sin, cos, tan (tg), cot (ctg)         [пример: sin 30 или cos(60)]\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  Прочие функции: | sqrt (корень), ln, log (десятичный), abs, exp\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  Факториал:      | n! или fact n                         [пример: 5! или fact 5]\n"
         << "------------------|------------------------------------------------------------------\n"
         << "\n"
         << "====================================Команды управления===============================\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  history (h)     | показать историю вычислений\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  clear           | очистить историю (и файл " << HISTORY_FILE << ")\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  deg / rad       | переключить градусы и радианы (по умолчанию: градусы)\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  help            | показать эту справку\n"
         << "------------------|------------------------------------------------------------------\n"
         << "  q               | выход из программы\n";
}