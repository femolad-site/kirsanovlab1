#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>
#include <cctype>
#include <algorithm>

using namespace std;

struct Pipe {
    string name;
    double length;
    int diameter;
    bool under_repair;
    bool created = false; // флаг - труба создана
};

struct CS {
    string name;
    int workshop_count;
    int working_workshop_count;
    string station_class;
    bool created = false; // флаг - КС создана
};

// удаление лишних пробелов
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == string::npos) return "";

    size_t end = str.find_last_not_of(" \t\n\r\f\v");
    return str.substr(start, end - start + 1);
}

// содержит ли строка только буквы и цифры
bool isAlphanumeric(const string& str) {
    for (char c : str) {
        if (!isalnum(c) && c != ' ' && c != '-' && c != '_') {
            return false;
        }
    }
    return true;
}

// безопасное чтение целого числа
int getIntegerInput(const string& prompt, int min_val = 1, int max_val = numeric_limits<int>::max()) {
    int value;
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trim(input);

        if (input.empty()) {
            cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова.\n";
            continue;
        }

        // наличие нечисловых символов
        bool has_non_digit = false;
        for (size_t i = 0; i < input.size(); i++) {
            if (!isdigit(input[i])) {
                has_non_digit = true;
                break;
            }
        }

        if (has_non_digit) {
            cout << "Ошибка! Введите целое число. Попробуйте снова: ";
            continue;
        }

        stringstream ss(input);
        if (ss >> value) {
            if (value < min_val) {
                cout << "Ошибка! Значение должно быть не меньше " << min_val << ". Попробуйте снова: ";
            }
            else if (value > max_val) {
                cout << "Ошибка! Значение должно быть не больше " << max_val << ". Попробуйте снова: ";
            }
            else {
                return value;
            }
        }
        else {
            cout << "Ошибка! Введите корректное целое число. Попробуйте снова: ";
        }
    }
}

// безопасное чтение дробного числа
double getDoubleInput(const string& prompt, double min_val = 0.001, double max_val = 1e9) {
    double value;
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trim(input);

        if (input.empty()) {
            cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова.\n";
            continue;
        }

        // Пналичие нечисловых символов (кроме точки)
        bool has_invalid_char = false;
        bool has_dot = false;
        for (size_t i = 0; i < input.size(); i++) {
            if (input[i] == '.') {
                if (has_dot) {
                    has_invalid_char = true; // больше одной точки
                    break;
                }
                has_dot = true;
                continue;
            }
            if (!isdigit(input[i])) {
                has_invalid_char = true;
                break;
            }
        }

        if (has_invalid_char) {
            cout << "Ошибка! Введите число. Попробуйте снова: ";
            continue;
        }

        stringstream ss(input);
        if (ss >> value) {
            if (value < min_val) {
                cout << "Ошибка! Значение должно быть не меньше " << min_val << ". Попробуйте снова: ";
            }
            else if (value > max_val) {
                cout << "Ошибка! Значение должно быть не больше " << max_val << ". Попробуйте снова: ";
            }
            else {
                return value;
            }
        }
        else {
            cout << "Ошибка! Введите корректное число. Попробуйте снова: ";
        }
    }
}

// безопасное чтения строки
string getStringInput(const string& prompt, bool allow_empty = false, bool alphanumeric_only = false) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        value = trim(value);

        if (value.empty() && !allow_empty) {
            cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова: ";
            continue;
        }

        if (alphanumeric_only && !value.empty() && !isAlphanumeric(value)) {
            cout << "Ошибка! Название может содержать только буквы, цифры, пробелы, дефисы и подчеркивания. Попробуйте снова: ";
            continue;
        }

        return value;
    }
}
