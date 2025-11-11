#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>

// Предварительные объявления
class Pipe;
class CS;

using namespace std;

// Функция логирования
void LogInput(const string& input);

// Шаблонная функция для получения числа
template <typename N>
N GetNumber(const N left_border = 0, const N right_border = 100000) {
    N value;
    while (true) {
        cin >> value;
        if (cin.fail() || (value < left_border) || (value > right_border) || (cin.peek() != '\n')) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Неверное значение! Попробуйте ещё раз:" << endl;
        }
        else {
            cin.ignore(10000, '\n');
            LogInput(to_string(value));
            return value;
        }
    }
}

// Функция для получения имени
string GetName();

// Функции для работы с объектами
void ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css);
void SaveAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css);
void LoadAllObjects(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& css);

// Функция паузы
void WaitForAnyKey();

