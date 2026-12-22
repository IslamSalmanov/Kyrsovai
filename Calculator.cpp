// Подключение стандартных библиотек
#include <iostream>   // Ввод и вывод в консоль (cin, cout)
#include <sstream>    // Строковые потоки (istringstream, ostringstream) для парсинга и форматирования
#include <fstream>    // Работа с файлами (ifstream, ofstream)
#include <string>     // Работа со строками (std::string)
#include <vector>     // Динамический массив (std::vector) для хранения истории
#include <cmath>      // Математические функции (sin, cos, sqrt, log, pow, fmod, floor, abs, exp)
#include <algorithm>  // Алгоритмы (std::transform, std::replace)
#include <cctype>     // Функции для работы с символами (std::tolower)

using namespace std;

// Константа Пи для перевода углов из градусов в радианы
constexpr double PI = 3.14159265358979323846;

// Имя файла, в котором хранится история вычислений
const string HISTORY_FILE = "history.txt";

// Убираем пробелы, табуляцию и переносы строк в начале и конце строки
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return ""; // Если строка состоит только из пробельных символов
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// Перевод всей строки в нижний регистр (для регистронезависимого ввода команд и функций)
string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(),
              [](unsigned char c) { return tolower(c); }); // Приведение к unsigned char защищает от UB
    return str;
}

// Устранение погрешности вычислений с плавающей точкой около нуля (например, cos(90°) ~ 6e-17 -> 0)
double cleanZero(double val) {
    return (abs(val) < 1e-12) ? 0.0 : val;
}

// Загрузка истории вычислений из текстового файла в вектор
bool loadHistory(vector<string>& history, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false; // Файл не найден или недоступен для чтения
    }

    history.clear();
    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (!line.empty()) {
            history.push_back(line); // Сохраняем только непустые строки
        }
    }
    return true;
}

// Сохранение всей истории вычислений из вектора в текстовый файл
bool saveHistory(const vector<string>& history, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Предупреждение: не удалось сохранить историю в файл " << filename << ".\n";
        return false;
    }

    for (size_t i = 0; i < history.size(); ++i) {
        out << history[i] << "\n";
    }

    // Проверка, что запись прошла без ошибок (например, не закончилось место на диске)
    if (!out.good()) {
        cout << "Предупреждение: ошибка записи в файл " << filename << ".\n";
        return false;
    }
    return true;
}

// Добавление новой записи в историю с немедленным сохранением в файл
void addHistoryRecord(vector<string>& history, const string& record) {
    history.push_back(record);
    saveHistory(history, HISTORY_FILE);
}

// Безопасное вычисление факториала (n!)
// Возвращает true при успехе или false с описанием ошибки в errorMsg
bool calcFactorial(double n, unsigned long long& result, string& errorMsg) {
    // Проверка на отрицательное или дробное число
    if (n < 0 || floor(n) != n) {
        errorMsg = "Ошибка: факториал определён только для целых неотрицательных чисел.";
        return false;
    }
    // 20! — максимальный факториал, помещающийся в unsigned long long без переполнения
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

// Вывод справочной таблицы с доступными операциями и командами управления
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
    vector<string> history;   // История выполненных операций в оперативной памяти
    bool useDegrees = true;   // Режим углов: true — градусы (DEG), false — радианы (RAD)
    string line;              // Буфер для введённой пользователем строки

    // Загружаем сохранённую историю при запуске программы
    if (loadHistory(history, HISTORY_FILE)) {
        cout << "Загружено записей из " << HISTORY_FILE << ": " << history.size() << ".\n";
    } else {
        cout << "Файл " << HISTORY_FILE << " не найден. Он будет создан автоматически.\n";
    }

    // Показываем справку при старте
    printHelp();

    // Основной цикл обработки команд и вычислений
    while (true) {
        cout << "[" << (useDegrees ? "DEG" : "RAD") << "] Введите выражение: ";
        if (!getline(cin, line)) {
            break; // Выход при закрытии потока ввода (Ctrl+D / Ctrl+Z)
        }

        line = trim(line);
        if (line.empty()) {
            continue; // Игнорируем пустой ввод
        }

        string cmd = toLower(line);

        // --- Блок команд управления ---
        if (cmd == "q" || cmd == "quit" || cmd == "exit") {
            break; // Завершение работы программы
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
            saveHistory(history, HISTORY_FILE); // Перезаписываем файл пустым содержимым
            cout << "История вычислений очищена.\n";
            continue;
        }

        // --- Блок постфиксного факториала (например, "5!") ---
        if (line.back() == '!') {
            string numPart = trim(line.substr(0, line.size() - 1));
            istringstream iss(numPart);
            double n;
            char extra; // Для проверки, нет ли лишних символов после числа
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

        // Заменяем скобки на пробелы, чтобы поддерживались оба варианта записи: "sin 30" и "sin(30)"
        string normalized = line;
        replace(normalized.begin(), normalized.end(), '(', ' ');
        replace(normalized.begin(), normalized.end(), ')', ' ');

        // Извлекаем первое слово (токен) для проверки, не является ли оно именем функции
        istringstream iss(normalized);
        string firstToken;
        iss >> firstToken;
        string func = toLower(firstToken);

        // --- Блок унарных функций (принимают один аргумент) ---
        if (func == "sin" || func == "cos" || func == "tan" || func == "tg" ||
            func == "cot" || func == "ctg" || func == "sqrt" || func == "ln" ||
            func == "log" || func == "abs" || func == "exp" || func == "fact") {

            double arg;
            char extra;
            // Считываем ровно один числовой аргумент без лишнего текста в конце
            if (!(iss >> arg) || (iss >> extra)) {
                cout << "Ошибка ввода. Используйте формат: " << func << " число (например, " << func << " 5).\n";
                continue;
            }

            // Отдельная обработка префиксного факториала ("fact 5")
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

            // Переводим угол в радианы, если включён режим градусов
            double angleRad = useDegrees ? (arg * PI / 180.0) : arg;
            double res = 0.0;
            bool valid = true; // Флаг успешного вычисления (без математических ошибок)

            // Вычисление соответствующей функции с проверкой области определения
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

            // Если ошибок не было, записываем результат в историю и выводим на экран
            if (valid) {
                ostringstream record;
                bool isTrig = (func == "sin" || func == "cos" || func == "tan" ||
                               func == "tg" || func == "cot" || func == "ctg");
                // Для тригонометрических функций явно указываем единицы измерения в истории
                record << func << "(" << arg << (isTrig ? (useDegrees ? " deg" : " rad") : "") << ") = " << res;
                addHistoryRecord(history, record.str());
                cout << "Результат: " << res << "\n";
            }
            continue;
        }

        // --- Блок бинарных операций: число оператор число ---
        istringstream binIss(normalized);
        double num1, num2;
        char op;
        char extra;

        // Проверяем строгое соответствие формату "число оператор число" без лишних символов
        if (!(binIss >> num1 >> op >> num2) || (binIss >> extra)) {
            cout << "Ошибка ввода. Введите выражение (например, 12.5 * 4 или sin 30) или 'help' для справки.\n";
            continue;
        }

        double res = 0.0;
        bool valid = true;

        // Выбор операции по символу оператора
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
                    res = fmod(num1, num2); // Остаток от деления для вещественных чисел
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

        // Сохраняем и выводим результат при успешном вычислении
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