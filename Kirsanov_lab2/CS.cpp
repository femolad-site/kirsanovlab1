#include "CS.h"
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include "tools.h"
using namespace std;

int CS::nextId = 1;

CS::CS() : id(nextId++), count(0), inwork(0) {}

CS::CS(int id, string name, int count, int inwork, string category)
    : id(id), name(name), count(count), inwork(inwork), category(category) {
    updateNextId(id + 1);
}

ostream& operator<<(ostream& out, const CS& cs) {
    cout << endl;
    cout << "--------------" << endl;
    cout << "Id: " << cs.id << endl;
    cout << "Название КС: " << cs.name << endl;
    cout << "Количество цехов: " << cs.count << endl;
    cout << "Цехов в работе: " << cs.inwork << endl;
    cout << "Незадействовано цехов: " << (cs.count - cs.inwork) << endl;
    cout << "Процент незадействованных: " << cs.getUnusedPercentage() << "%" << endl;
    cout << "Категория: " << cs.category << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const CS& cs) {
    out << cs.id << endl
        << cs.name << endl
        << cs.count << endl
        << cs.inwork << endl
        << cs.category << endl;
    return out;
}

istream& operator>>(istream& in, CS& cs) {
    cout << "ID компрессорной станции: " << cs.id << endl;
    cout << "Введите название КС:" << endl;
    cs.name = GetName();
    cout << "Введите количество цехов:" << endl;
    cs.count = GetNumber(1);
    cout << "Введите количество цехов в работе:" << endl;
    cs.inwork = GetNumber(0, cs.count);
    cout << "Введите категорию КС:" << endl;
    cs.category = GetName();
    return in;
}

ifstream& operator>>(ifstream& in, CS& cs) {
    in >> cs.id;
    in.ignore();
    getline(in, cs.name);
    in >> cs.count;
    in >> cs.inwork;
    in.ignore();
    getline(in, cs.category);
    return in;
}

void AddCS(unordered_map<int, CS>& css) {
    CS newCS;
    cin >> newCS;
    css.insert({ newCS.getId(), newCS });
    cout << "КС успешно добавлена!" << endl;
}

vector<int> SearchCSByName(const unordered_map<int, CS>& css) {
    vector<int> foundIds;
    cout << "Введите название КС для поиска: ";
    string searchName = GetName();

    for (const auto& pair : css) {
        const CS& cs = pair.second;
        string csNameLower = cs.getName();
        string searchNameLower = searchName;
        transform(csNameLower.begin(), csNameLower.end(), csNameLower.begin(), ::tolower);
        transform(searchNameLower.begin(), searchNameLower.end(), searchNameLower.begin(), ::tolower);

        if (csNameLower.find(searchNameLower) != string::npos) {
            foundIds.push_back(cs.getId());
        }
    }
    return foundIds;
}

vector<int> SearchCSByUnusedPercentage(const unordered_map<int, CS>& css) {
    vector<int> foundIds;
    cout << "Введите минимальный процент незадействованных цехов: ";
    double minPercent = GetNumber(0.0, 100.0);
    cout << "Введите максимальный процент незадействованных цехов: ";
    double maxPercent = GetNumber(minPercent, 100.0);

    for (const auto& pair : css) {
        const CS& cs = pair.second;
        double unusedPercent = cs.getUnusedPercentage();
        if (unusedPercent >= minPercent && unusedPercent <= maxPercent) {
            foundIds.push_back(cs.getId());
        }
    }
    return foundIds;
}

vector<int> SearchCSMenu(const unordered_map<int, CS>& css) {
    if (css.empty()) {
        cout << "Нет доступных КС для поиска!" << endl;
        return {};
    }

    int searchChoice;
    vector<int> foundIds;

    do {
        cout << "\n=== МЕНЮ ПОИСКА КС ===" << endl;
        cout << "1. Поиск по названию" << endl;
        cout << "2. Поиск по проценту незадействованных цехов" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Введите выбор: ";

        searchChoice = GetNumber(1, 3);

        switch (searchChoice) {
        case 1:
            foundIds = SearchCSByName(css);
            break;
        case 2:
            foundIds = SearchCSByUnusedPercentage(css);
            break;
        case 3:
            return {};
        }

        if (!foundIds.empty()) {
            cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
            for (int id : foundIds) {
                auto it = css.find(id);
                if (it != css.end()) {
                    cout << it->second;
                }
            }
            cout << "Найдено КС: " << foundIds.size() << endl;

            cout << "\nВыберите действие:" << endl;
            cout << "1. Редактировать найденные КС" << endl;
            cout << "2. Вернуться в меню поиска" << endl;
            cout << "3. Вернуться в главное меню" << endl;

            int actionChoice = GetNumber(1, 3);
            if (actionChoice == 1) return foundIds;
            if (actionChoice == 3) return {};
        }
        else {
            cout << "КС по заданным критериям не найдены!" << endl;
        }
    } while (searchChoice != 3);

    return {};
}

void ChangeCSInWork(unordered_map<int, CS>& css, int csId) {
    auto it = css.find(csId);
    if (it == css.end()) {
        cout << "КС с ID " << csId << " не существует!" << endl;
        return;
    }

    CS& cs = it->second;
    cout << "Текущее количество рабочих цехов: " << cs.getInwork() << endl;
    cout << "Максимально возможное: " << cs.getCount() << endl;
    cout << "Введите новое количество рабочих цехов: ";
    int newInwork = GetNumber(0, cs.getCount());
    cs.setInwork(newInwork);
    cout << "Количество рабочих цехов обновлено!" << endl;
}

void DeleteCS(unordered_map<int, CS>& css, int csId) {
    auto it = css.find(csId);
    if (it == css.end()) {
        cout << "КС с ID " << csId << " не существует!" << endl;
        return;
    }

    cout << "Вы уверены, что хотите удалить КС '" << it->second.getName() << "'? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);
    if (confirm == 1) {
        css.erase(it);
        cout << "КС удалена!" << endl;
    }
}

// РЕАЛИЗАЦИИ НОВЫХ ФУНКЦИЙ ДЛЯ ПАКЕТНОГО РЕДАКТИРОВАНИЯ

vector<int> SelectCSIds(const vector<int>& availableIds) {
    vector<int> selectedIds;
    cout << "\nДоступные ID КС: ";
    for (int id : availableIds) cout << id << " ";
    cout << endl;

    cout << "Вводите ID КС по одному (0 - завершить выбор):" << endl;
    while (true) {
        cout << "Введите ID: ";
        int id = GetNumber(0);
        if (id == 0) break;

        if (find(availableIds.begin(), availableIds.end(), id) == availableIds.end()) {
            cout << "КС с ID " << id << " не найдена!" << endl;
            continue;
        }

        if (find(selectedIds.begin(), selectedIds.end(), id) != selectedIds.end()) {
            cout << "КС с ID " << id << " уже выбрана!" << endl;
            continue;
        }

        selectedIds.push_back(id);
        cout << "КС " << id << " добавлена к выбору." << endl;
    }

    if (!selectedIds.empty()) {
        cout << "\nВыбранные ID КС: ";
        for (int id : selectedIds) cout << id << " ";
        cout << endl << "Всего выбрано КС: " << selectedIds.size() << endl;
    }
    else {
        cout << "Не выбрано ни одной КС!" << endl;
    }
    return selectedIds;
}

void ChangeCSInWorkBatch(unordered_map<int, CS>& css, const vector<int>& csIds) {
    if (csIds.empty()) return;

    int changedCount = 0;
    for (int id : csIds) {
        auto it = css.find(id);
        if (it != css.end()) {
            CS& cs = it->second;
            cout << "\n--- Редактирование КС ID " << id << " ---" << endl;
            cout << "Текущее количество рабочих цехов: " << cs.getInwork() << endl;
            cout << "Максимально возможное: " << cs.getCount() << endl;
            cout << "Введите новое количество рабочих цехов: ";
            int newInwork = GetNumber(0, cs.getCount());
            cs.setInwork(newInwork);
            changedCount++;
        }
    }
    cout << "Количество рабочих цехов изменено для " << changedCount << " КС." << endl;
}

void DeleteSelectedCS(unordered_map<int, CS>& css, const vector<int>& csIds) {
    if (csIds.empty()) return;

    cout << "Вы уверены, что хотите удалить выбранные КС? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);

    if (confirm == 1) {
        int deletedCount = 0;
        for (int id : csIds) {
            auto it = css.find(id);
            if (it != css.end()) {
                css.erase(it);
                deletedCount++;
            }
        }
        cout << "Удалено КС: " << deletedCount << endl;
    }
}

void ProcessCSAction(unordered_map<int, CS>& css, const vector<int>& selectedIds) {
    if (selectedIds.empty()) {
        cout << "Не выбрано ни одной КС!" << endl;
        return;
    }

    cout << "\nВыбрано КС: " << selectedIds.size() << endl;
    cout << "Выберите действие:" << endl;
    cout << "1. Изменить количество рабочих цехов" << endl;
    cout << "2. Удалить выбранные КС" << endl;
    cout << "3. Отмена" << endl;
    cout << "Введите выбор: ";

    int action = GetNumber(1, 3);

    switch (action) {
    case 1:
        ChangeCSInWorkBatch(css, selectedIds);
        break;
    case 2:
        DeleteSelectedCS(css, selectedIds);
        break;
    case 3:
        cout << "Отмена действия..." << endl;
        break;
    }
}

void ProcessCSSelection(unordered_map<int, CS>& css, const vector<int>& foundIds) {
    if (foundIds.empty()) return;

    cout << "\nНайдено КС: " << foundIds.size() << endl;
    cout << "Выберите способ редактирования:" << endl;
    cout << "1. Редактировать все найденные КС" << endl;
    cout << "2. Выбрать конкретные КС" << endl;
    cout << "3. Вернуться в меню поиска" << endl;
    cout << "Введите выбор: ";

    int choice = GetNumber(1, 3);

    vector<int> selectedIds;

    switch (choice) {
    case 1:
        selectedIds = foundIds;
        ProcessCSAction(css, selectedIds);
        break;
    case 2:
        selectedIds = SelectCSIds(foundIds);
        ProcessCSAction(css, selectedIds);
        break;
    case 3:
        cout << "Возврат в меню поиска..." << endl;
        break;
    }
}

void EditFoundCS(unordered_map<int, CS>& css, const vector<int>& foundIds) {
    if (foundIds.empty()) {
        cout << "Нет КС для редактирования!" << endl;
        return;
    }

    cout << "\n=== НАЙДЕННЫЕ КС ===" << endl;
    for (int id : foundIds) {
        auto it = css.find(id);
        if (it != css.end()) {
            cout << it->second;
        }
    }

    ProcessCSSelection(css, foundIds);
}