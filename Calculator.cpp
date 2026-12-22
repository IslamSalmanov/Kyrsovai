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
int main() {
    vector<string> history;
    bool useDegrees = true;
    string line;

    if (loadHistory(history, HISTORY_FILE)) {
        cout << "Загружено записей из " << HISTORY_FILE << ": " << history.size() << ".\n";
    } else {
        cout << "Файл " << HISTORY_FILE << " не найден. Он будет создан автоматически.\n";
    }
    printHelp();

    while (true) {
        cout << "[" << (useDegrees ? "DEG" : "RAD") << "] Введите выражение: ";
        if (!getline(cin, line)) {
            break;
        }

        line = trim(line);
        if (line.empty()) {
            continue;
        }

        string cmd = toLower(line);

        // Команды управления
        if (cmd == "q" || cmd == "quit" || cmd == "exit") {
            break;
        }
        if (cmd == "help") {
            printHelp();
            continue;
        }
        if (cmd == "deg") {
            useDegrees = true;
            cout << "Режим углов: градусы (DEG).\n";
            continue;
        }
        if (cmd == "rad") {
            useDegrees = false;
            cout << "Режим углов: радианы (RAD).\n";
            continue;
        }
        if (cmd == "history" || cmd == "h") {
            if (history.empty()) {
                cout << "История вычислений пуста.\n";
            } else {
                cout << "--- История вычислений ---\n";
                for (size_t i = 0; i < history.size(); ++i) {
                    cout << i + 1 << ". " << history[i] << "\n";
                }
                cout << "--------------------------\n";
            }
            continue;
        }
        if (cmd == "clear") {
            history.clear();
            saveHistory(history, HISTORY_FILE);
            cout << "История вычислений очищена.\n";
            continue;
        }

        // Проверка постфиксного факториала (например, "5!")
        if (line.back() == '!') {
            string numPart = trim(line.substr(0, line.size() - 1));
            istringstream iss(numPart);
            double n;
            char extra;
            if (!(iss >> n) || (iss >> extra)) {
                cout << "Ошибка ввода. Для факториала введите число перед '!', например: 5!\n";
                continue;
            }

            unsigned long long factRes = 0;
            string err;
            if (!calcFactorial(n, factRes, err)) {
                cout << err << "\n";
            } else {
                ostringstream record;
                record << n << "! = " << factRes;
                addHistoryRecord(history, record.str());
                cout << "Результат: " << factRes << "\n";
            }
            continue;
        }

        // Заменяем скобки на пробелы, чтобы поддерживались оба варианта: "sin 30" и "sin(30)"
        string normalized = line;
        replace(normalized.begin(), normalized.end(), '(', ' ');
        replace(normalized.begin(), normalized.end(), ')', ' ');

        istringstream iss(normalized);
        string firstToken;
        iss >> firstToken;
        string func = toLower(firstToken);

        // Проверка унарных функций
        if (func == "sin" || func == "cos" || func == "tan" || func == "tg" ||
            func == "cot" || func == "ctg" || func == "sqrt" || func == "ln" ||
            func == "log" || func == "abs" || func == "exp" || func == "fact") {

            double arg;
            char extra;
            if (!(iss >> arg) || (iss >> extra)) {
                cout << "Ошибка ввода. Используйте формат: " << func << " число (например, " << func << " 5).\n";
                continue;
            }

            if (func == "fact") {
                unsigned long long factRes = 0;
                string err;
                if (!calcFactorial(arg, factRes, err)) {
                    cout << err << "\n";
                } else {
                    ostringstream record;
                    record << "fact(" << arg << ") = " << factRes;
                    addHistoryRecord(history, record.str());
                    cout << "Результат: " << factRes << "\n";
                }
                continue;
            }

            double angleRad = useDegrees ? (arg * PI / 180.0) : arg;
            double res = 0.0;
            bool valid = true;

            if (func == "sin") {
                res = cleanZero(sin(angleRad));
            } else if (func == "cos") {
                res = cleanZero(cos(angleRad));
            } else if (func == "tan" || func == "tg") {
                double c = cleanZero(cos(angleRad));
                if (c == 0.0) {
                    cout << "Ошибка: тангенс не определён для этого угла.\n";
                    valid = false;
                } else {
                    res = cleanZero(sin(angleRad) / c);
                }
            } else if (func == "cot" || func == "ctg") {
                double s = cleanZero(sin(angleRad));
                if (s == 0.0) {
                    cout << "Ошибка: котангенс не определён для этого угла.\n";
                    valid = false;
                } else {
                    res = cleanZero(cos(angleRad) / s);
                }
            } else if (func == "sqrt") {
                if (arg < 0) {
                    cout << "Ошибка: нельзя извлечь квадратный корень из отрицательного числа.\n";
                    valid = false;
                } else {
                    res = sqrt(arg);
                }
            } else if (func == "ln") {
                if (arg <= 0) {
                    cout << "Ошибка: логарифм определён только для положительных чисел.\n";
                    valid = false;
                } else {
                    res = log(arg);
                }
            } else if (func == "log") {
                if (arg <= 0) {
                    cout << "Ошибка: логарифм определён только для положительных чисел.\n";
                    valid = false;
                } else {
                    res = log10(arg);
                }
            } else if (func == "abs") {
                res = abs(arg);
            } else if (func == "exp") {
                res = exp(arg);
            }

            if (valid) {
                ostringstream record;
                bool isTrig = (func == "sin" || func == "cos" || func == "tan" ||
                               func == "tg" || func == "cot" || func == "ctg");
                record << func << "(" << arg << (isTrig ? (useDegrees ? " deg" : " rad") : "") << ") = " << res;
                addHistoryRecord(history, record.str());
                cout << "Результат: " << res << "\n";
            }
            continue;
        }

        // Бинарные операции: число оператор число
        istringstream binIss(normalized);
        double num1, num2;
        char op;
        char extra;

        if (!(binIss >> num1 >> op >> num2) || (binIss >> extra)) {
            cout << "Ошибка ввода. Введите выражение (например, 12.5 * 4 или sin 30) или 'help' для справки.\n";
            continue;
        }

        double res = 0.0;
        bool valid = true;

        switch (op) {
            case '+':
                res = num1 + num2;
                break;
            case '-':
                res = num1 - num2;
                break;
            case '*':
                res = num1 * num2;
                break;
            case '/':
                if (num2 == 0) {
                    cout << "Ошибка: деление на ноль невозможно.\n";
                    valid = false;
                } else {
                    res = num1 / num2;
                }
                break;
            case '%':
                if (num2 == 0) {
                    cout << "Ошибка: деление на ноль невозможно.\n";
                    valid = false;
                } else {
                    res = fmod(num1, num2);
                }
                break;
            case '^':
                res = pow(num1, num2);
                break;
            default:
                cout << "Неизвестный оператор '" << op << "'. Введите 'help' для списка операций.\n";
                valid = false;
                break;
        }

        if (valid) {
            ostringstream record;
            record << num1 << " " << op << " " << num2 << " = " << res;
            addHistoryRecord(history, record.str());
            cout << "Результат: " << res << "\n";
        }
    }

    cout << "Выход из программы.\n";
    return 0;
}