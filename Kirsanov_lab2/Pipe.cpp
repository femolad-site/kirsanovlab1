#include "Pipe.h"
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <sstream>
#include "tools.h"
using namespace std;

int Pipe::nextId = 1;

Pipe::Pipe() : id(nextId++), length(0.0), diameter(0), inRepair(false) {}

Pipe::Pipe(int id, string name, double length, int diameter, bool inRepair)
    : id(id), name(name), length(length), diameter(diameter), inRepair(inRepair) {
    updateNextId(id + 1);
}

ostream& operator<<(ostream& out, const Pipe& pipe) {
    out << "\n--------------" << endl;
    out << "ID: " << pipe.id << endl;
    out << "Название: " << pipe.name << endl;
    out << "Длина: " << pipe.length << endl;
    out << "Диаметр: " << pipe.diameter << endl;
    out << "В ремонте: " << (pipe.inRepair ? "Да" : "Нет") << endl;
    return out;
}

ofstream& operator<<(ofstream& out, const Pipe& pipe) {
    out << pipe.id << endl
        << pipe.name << endl
        << pipe.length << endl
        << pipe.diameter << endl
        << pipe.inRepair << endl;
    return out;
}

istream& operator>>(istream& in, Pipe& pipe) {
    cout << "ID трубы: " << pipe.id << endl;
    cout << "Введите название трубы:" << endl;
    pipe.name = GetName();
    cout << "Введите длину трубы:" << endl;
    pipe.length = GetNumber(0.01);
    cout << "Введите диаметр трубы:" << endl;
    pipe.diameter = GetNumber(1);
    cout << "Труба в ремонте? (1 - да, 0 - нет):" << endl;
    pipe.inRepair = GetNumber(0, 1);
    return in;
}

ifstream& operator>>(ifstream& in, Pipe& pipe) {
    in >> pipe.id;
    in.ignore();
    getline(in, pipe.name);
    in >> pipe.length;
    in >> pipe.diameter;
    in >> pipe.inRepair;
    return in;
}

void AddPipe(unordered_map<int, Pipe>& pipes) {
    Pipe newPipe;
    cin >> newPipe;
    pipes.insert({ newPipe.getId(), newPipe });
    cout << "Труба успешно добавлена!" << endl;
}

vector<int> SearchPipesByName(const unordered_map<int, Pipe>& pipes) {
    vector<int> foundIds;
    cout << "Введите название трубы для поиска: ";
    string searchName = GetName();

    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        string pipeNameLower = pipe.getName();
        string searchNameLower = searchName;
        transform(pipeNameLower.begin(), pipeNameLower.end(), pipeNameLower.begin(), ::tolower);
        transform(searchNameLower.begin(), searchNameLower.end(), searchNameLower.begin(), ::tolower);

        if (pipeNameLower.find(searchNameLower) != string::npos) {
            foundIds.push_back(pipe.getId());
        }
    }
    return foundIds;
}

vector<int> SearchPipesByRepairStatus(const unordered_map<int, Pipe>& pipes) {
    vector<int> foundIds;
    cout << "Искать трубы в ремонте? (1 - да, 0 - нет): ";
    bool searchInRepair = GetNumber(0, 1);

    for (const auto& pair : pipes) {
        const Pipe& pipe = pair.second;
        if (pipe.isInRepair() == searchInRepair) {
            foundIds.push_back(pipe.getId());
        }
    }
    return foundIds;
}

vector<int> SearchPipeMenu(const unordered_map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет доступных труб для поиска!" << endl;
        return {};
    }

    int searchChoice;
    vector<int> foundIds;

    do {
        cout << "\n=== МЕНЮ ПОИСКА ТРУБ ===" << endl;
        cout << "1. Поиск по названию" << endl;
        cout << "2. Поиск по статусу ремонта" << endl;
        cout << "3. Вернуться в главное меню" << endl;
        cout << "Введите выбор: ";

        searchChoice = GetNumber(1, 3);

        switch (searchChoice) {
        case 1:
            foundIds = SearchPipesByName(pipes);
            break;
        case 2:
            foundIds = SearchPipesByRepairStatus(pipes);
            break;
        case 3:
            return {};
        }

        if (!foundIds.empty()) {
            cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===" << endl;
            for (int id : foundIds) {
                auto it = pipes.find(id);
                if (it != pipes.end()) {
                    cout << it->second;
                }
            }
            cout << "Найдено труб: " << foundIds.size() << endl;

            cout << "\nВыберите действие:" << endl;
            cout << "1. Редактировать найденные трубы" << endl;
            cout << "2. Вернуться в меню поиска" << endl;
            cout << "3. Вернуться в главное меню" << endl;

            int actionChoice = GetNumber(1, 3);
            if (actionChoice == 1) return foundIds;
            if (actionChoice == 3) return {};
        }
        else {
            cout << "Трубы по заданным критериям не найдены!" << endl;
        }
    } while (searchChoice != 3);

    return {};
}

vector<int> SelectPipeIds(const vector<int>& availableIds) {
    vector<int> selectedIds;
    cout << "\nДоступные ID труб: ";
    for (int id : availableIds) cout << id << " ";
    cout << endl;

    cout << "Вводите ID труб по одному (0 - завершить выбор):" << endl;
    while (true) {
        cout << "Введите ID: ";
        int id = GetNumber(0);
        if (id == 0) break;

        if (find(availableIds.begin(), availableIds.end(), id) == availableIds.end()) {
            cout << "Труба с ID " << id << " не найдена!" << endl;
            continue;
        }

        if (find(selectedIds.begin(), selectedIds.end(), id) != selectedIds.end()) {
            cout << "Труба с ID " << id << " уже выбрана!" << endl;
            continue;
        }

        selectedIds.push_back(id);
        cout << "Труба " << id << " добавлена к выбору." << endl;
    }

    if (!selectedIds.empty()) {
        cout << "\nВыбранные ID труб: ";
        for (int id : selectedIds) cout << id << " ";
        cout << endl << "Всего выбрано труб: " << selectedIds.size() << endl;
    }
    else {
        cout << "Не выбрано ни одной трубы!" << endl;
    }
    return selectedIds;
}

void ChangePipeRepairStatus(unordered_map<int, Pipe>& pipes, const vector<int>& pipeIds) {
    if (pipeIds.empty()) return;

    cout << "Установить статус 'в ремонте'? (1 - да, 0 - нет): ";
    bool newStatus = GetNumber(0, 1);

    int changedCount = 0;
    for (int id : pipeIds) {
        auto it = pipes.find(id);
        if (it != pipes.end()) {
            it->second.setRepairStatus(newStatus);
            changedCount++;
        }
    }
    cout << "Статус ремонта изменен для " << changedCount << " труб." << endl;
}

void DeleteSelectedPipes(unordered_map<int, Pipe>& pipes, const vector<int>& pipeIds) {
    if (pipeIds.empty()) return;

    cout << "Вы уверены, что хотите удалить выбранные трубы? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);

    if (confirm == 1) {
        int deletedCount = 0;
        for (int id : pipeIds) {
            auto it = pipes.find(id);
            if (it != pipes.end()) {
                pipes.erase(it);
                deletedCount++;
            }
        }
        cout << "Удалено труб: " << deletedCount << endl;
    }
}

void ProcessPipeAction(unordered_map<int, Pipe>& pipes, const vector<int>& selectedIds) {
    if (selectedIds.empty()) {
        cout << "Не выбрано ни одной трубы!" << endl;
        return;
    }

    cout << "\nВыбрано труб: " << selectedIds.size() << endl;
    cout << "Выберите действие:" << endl;
    cout << "1. Изменить статус ремонта" << endl;
    cout << "2. Удалить выбранные трубы" << endl;
    cout << "3. Отмена" << endl;
    cout << "Введите выбор: ";

    int action = GetNumber(1, 3);

    switch (action) {
    case 1:
        ChangePipeRepairStatus(pipes, selectedIds);
        break;
    case 2:
        DeleteSelectedPipes(pipes, selectedIds);
        break;
    case 3:
        cout << "Отмена действия..." << endl;
        break;
    }
}

void ProcessPipeSelection(unordered_map<int, Pipe>& pipes, const vector<int>& foundIds) {
    if (foundIds.empty()) return;

    cout << "\nНайдено труб: " << foundIds.size() << endl;
    cout << "Выберите способ редактирования:" << endl;
    cout << "1. Редактировать все найденные трубы" << endl;
    cout << "2. Выбрать конкретные трубы" << endl;
    cout << "3. Вернуться в меню поиска" << endl;
    cout << "Введите выбор: ";

    int choice = GetNumber(1, 3);

    vector<int> selectedIds;

    switch (choice) {
    case 1:
        selectedIds = foundIds;
        ProcessPipeAction(pipes, selectedIds);
        break;
    case 2:
        selectedIds = SelectPipeIds(foundIds);
        ProcessPipeAction(pipes, selectedIds);
        break;
    case 3:
        cout << "Возврат в меню поиска..." << endl;
        break;
    }
}

void EditFoundPipes(unordered_map<int, Pipe>& pipes, const vector<int>& foundIds) {
    if (foundIds.empty()) {
        cout << "Нет труб для редактирования!" << endl;
        return;
    }

    cout << "\n=== НАЙДЕННЫЕ ТРУБЫ ===" << endl;
    for (int id : foundIds) {
        auto it = pipes.find(id);
        if (it != pipes.end()) {
            cout << it->second;
        }
    }

    ProcessPipeSelection(pipes, foundIds);
}
