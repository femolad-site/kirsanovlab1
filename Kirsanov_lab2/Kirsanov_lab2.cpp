#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
#include "Pipe.h"
#include "CS.h"
#include "tools.h"

using namespace std;

void menu() {
    cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
    cout << "1. Добавить трубу" << endl;
    cout << "2. Добавить КС" << endl;
    cout << "3. Просмотр всех объектов" << endl;
    cout << "4. Редактирование труб" << endl;
    cout << "5. Редактирование КС" << endl;
    cout << "6. Удаление труб" << endl;
    cout << "7. Удаление КС" << endl;
    cout << "8. Поиск труб" << endl;
    cout << "9. Поиск КС" << endl;
    cout << "10. Сохранить все" << endl;
    cout << "11. Загрузить все" << endl;
    cout << "12. Выход" << endl;
    cout << "Ваш выбор: ";
}

void EditPipeMenu(unordered_map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет доступных труб для редактирования!" << endl;
        return;
    }

    cout << "\n=== РЕДАКТИРОВАНИЕ ТРУБ ===" << endl;
    cout << "1. Редактировать все трубы" << endl;
    cout << "2. Редактировать трубы по ID" << endl;
    cout << "3. Вернуться в главное меню" << endl;
    cout << "Введите выбор: ";

    int choice = GetNumber(1, 3);

    vector<int> pipeIds;

    switch (choice) {
    case 1:
        for (const auto& pair : pipes) {
            pipeIds.push_back(pair.first);
        }
        break;
    case 2:
        cout << "\nДоступные ID труб: ";
        for (const auto& pair : pipes) {
            cout << pair.first << " ";
        }
        cout << endl;

        cout << "Вводите ID труб по одному (0 - завершить выбор):" << endl;
        while (true) {
            cout << "Введите ID: ";
            int id = GetNumber(0);
            if (id == 0) break;

            if (pipes.find(id) == pipes.end()) {
                cout << "Труба с ID " << id << " не существует!" << endl;
                continue;
            }

            if (find(pipeIds.begin(), pipeIds.end(), id) != pipeIds.end()) {
                cout << "Труба с ID " << id << " уже выбрана!" << endl;
                continue;
            }

            pipeIds.push_back(id);
            cout << "Труба " << id << " добавлена к выбору." << endl;
        }
        break;
    case 3:
        return;
    }

    if (pipeIds.empty()) {
        cout << "Не выбрано ни одной трубы!" << endl;
        return;
    }

    // Меню действий для выбранных труб
    cout << "\nВыбрано труб: " << pipeIds.size() << endl;
    cout << "Выберите действие:" << endl;
    cout << "1. Изменить статус ремонта" << endl;
    cout << "2. Удалить выбранные трубы" << endl;
    cout << "3. Отмена" << endl;
    cout << "Введите выбор: ";

    int action = GetNumber(1, 3);

    switch (action) {
    case 1: {
        cout << "Установить статус 'в ремонте'? (1 - да, 0 - нет): ";
        bool newStatus = GetNumber(0, 1);
        for (int id : pipeIds) {
            auto it = pipes.find(id);
            if (it != pipes.end()) {
                it->second.setRepairStatus(newStatus);
            }
        }
        cout << "Статус ремонта изменен для " << pipeIds.size() << " труб." << endl;
        break;
    }
    case 2: {
        cout << "Вы уверены, что хотите удалить выбранные трубы? (1 - да, 0 - нет): ";
        int confirm = GetNumber(0, 1);
        if (confirm == 1) {
            int deletedCount = 0;
            for (int id : pipeIds) {
                if (pipes.erase(id)) {
                    deletedCount++;
                }
            }
            cout << "Удалено труб: " << deletedCount << endl;
        }
        break;
    }
    case 3:
        cout << "Отмена действия..." << endl;
        break;
    }
}

void EditCSMenu(unordered_map<int, CS>& css) {
    if (css.empty()) {
        cout << "Нет доступных КС для редактирования!" << endl;
        return;
    }

    cout << "\n=== РЕДАКТИРОВАНИЕ КС ===" << endl;
    cout << "1. Редактировать все КС" << endl;
    cout << "2. Редактировать КС по ID" << endl;
    cout << "3. Вернуться в главное меню" << endl;
    cout << "Введите выбор: ";

    int choice = GetNumber(1, 3);

    vector<int> csIds;

    switch (choice) {
    case 1:
        for (const auto& pair : css) {
            csIds.push_back(pair.first);
        }
        break;
    case 2:
        cout << "\nДоступные ID КС: ";
        for (const auto& pair : css) {
            cout << pair.first << " ";
        }
        cout << endl;

        cout << "Вводите ID КС по одному (0 - завершить выбор):" << endl;
        while (true) {
            cout << "Введите ID: ";
            int id = GetNumber(0);
            if (id == 0) break;

            if (css.find(id) == css.end()) {
                cout << "КС с ID " << id << " не существует!" << endl;
                continue;
            }

            if (find(csIds.begin(), csIds.end(), id) != csIds.end()) {
                cout << "КС с ID " << id << " уже выбрана!" << endl;
                continue;
            }

            csIds.push_back(id);
            cout << "КС " << id << " добавлена к выбору." << endl;
        }
        break;
    case 3:
        return;
    }

    if (csIds.empty()) {
        cout << "Не выбрано ни одной КС!" << endl;
        return;
    }

    // Меню действий для выбранных КС
    cout << "\nВыбрано КС: " << csIds.size() << endl;
    cout << "Выберите действие:" << endl;
    cout << "1. Изменить количество рабочих цехов" << endl;
    cout << "2. Удалить выбранные КС" << endl;
    cout << "3. Отмена" << endl;
    cout << "Введите выбор: ";

    int action = GetNumber(1, 3);

    switch (action) {
    case 1:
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
            }
        }
        cout << "Количество рабочих цехов изменено для " << csIds.size() << " КС." << endl;
        break;
    case 2: {
        cout << "Вы уверены, что хотите удалить выбранные КС? (1 - да, 0 - нет): ";
        int confirm = GetNumber(0, 1);
        if (confirm == 1) {
            int deletedCount = 0;
            for (int id : csIds) {
                if (css.erase(id)) {
                    deletedCount++;
                }
            }
            cout << "Удалено КС: " << deletedCount << endl;
        }
        break;
    }
    case 3:
        cout << "Отмена действия..." << endl;
        break;
    }
}

void DeletePipeMenu(unordered_map<int, Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Нет доступных труб для удаления!" << endl;
        return;
    }

    cout << "\n=== УДАЛЕНИЕ ТРУБ ===" << endl;
    cout << "Доступные ID труб: ";
    for (const auto& pair : pipes) {
        cout << pair.first << " ";
    }
    cout << endl;

    cout << "Вводите ID труб для удаления по одному (0 - завершить выбор):" << endl;
    vector<int> pipeIds;

    while (true) {
        cout << "Введите ID: ";
        int id = GetNumber(0);
        if (id == 0) break;

        if (pipes.find(id) == pipes.end()) {
            cout << "Труба с ID " << id << " не существует!" << endl;
            continue;
        }

        if (find(pipeIds.begin(), pipeIds.end(), id) != pipeIds.end()) {
            cout << "Труба с ID " << id << " уже выбрана!" << endl;
            continue;
        }

        pipeIds.push_back(id);
        cout << "Труба " << id << " добавлена к удалению." << endl;
    }

    if (pipeIds.empty()) {
        cout << "Не выбрано ни одной трубы для удаления!" << endl;
        return;
    }

    cout << "Вы уверены, что хотите удалить выбранные трубы? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);
    if (confirm == 1) {
        int deletedCount = 0;
        for (int id : pipeIds) {
            if (pipes.erase(id)) {
                deletedCount++;
            }
        }
        cout << "Удалено труб: " << deletedCount << endl;
    }
}

void DeleteCSMenu(unordered_map<int, CS>& css) {
    if (css.empty()) {
        cout << "Нет доступных КС для удаления!" << endl;
        return;
    }

    cout << "\n=== УДАЛЕНИЕ КС ===" << endl;
    cout << "Доступные ID КС: ";
    for (const auto& pair : css) {
        cout << pair.first << " ";
    }
    cout << endl;

    cout << "Вводите ID КС для удаления по одному (0 - завершить выбор):" << endl;
    vector<int> csIds;

    while (true) {
        cout << "Введите ID: ";
        int id = GetNumber(0);
        if (id == 0) break;

        if (css.find(id) == css.end()) {
            cout << "КС с ID " << id << " не существует!" << endl;
            continue;
        }

        if (find(csIds.begin(), csIds.end(), id) != csIds.end()) {
            cout << "КС с ID " << id << " уже выбрана!" << endl;
            continue;
        }

        csIds.push_back(id);
        cout << "КС " << id << " добавлена к удалению." << endl;
    }

    if (csIds.empty()) {
        cout << "Не выбрано ни одной КС для удаления!" << endl;
        return;
    }

    cout << "Вы уверены, что хотите удалить выбранные КС? (1 - да, 0 - нет): ";
    int confirm = GetNumber(0, 1);
    if (confirm == 1) {
        int deletedCount = 0;
        for (int id : csIds) {
            if (css.erase(id)) {
                deletedCount++;
            }
        }
        cout << "Удалено КС: " << deletedCount << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    unordered_map<int, Pipe> pipes;
    unordered_map<int, CS> css;
    int option;

    cout << "Логирование активно. Все входные данные записываются в program_log.txt" << endl;

    while (true) {
        menu();
        option = GetNumber(1, 12);

        switch (option) {
        case 1:
            AddPipe(pipes);
            break;
        case 2:
            AddCS(css);
            break;
        case 3:
            ShowAllObjects(pipes, css);
            break;
        case 4:
            EditPipeMenu(pipes);
            break;
        case 5:
            EditCSMenu(css);
            break;
        case 6:
            DeletePipeMenu(pipes);
            break;
        case 7:
            DeleteCSMenu(css);
            break;
        case 8: {
            vector<int> foundPipeIds = SearchPipeMenu(pipes);
            if (!foundPipeIds.empty()) {
                EditFoundPipes(pipes, foundPipeIds);
            }
            break;
        }
        case 9: {
            vector<int> foundCSIds = SearchCSMenu(css);
            if (!foundCSIds.empty()) {
                EditFoundCS(css, foundCSIds);
            }
            break;
        }
        case 10:
            SaveAllObjects(pipes, css);
            break;
        case 11:
            LoadAllObjects(pipes, css);
            break;
        case 12:
            cout << "Выход из программы..." << endl;
            return 0;
        }
    }
}