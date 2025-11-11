#include "tools.h"
#include "Pipe.h"
#include "CS.h"

using namespace std;

// Функция логирования - ДОБАВЛЯЕТ в файл, а не перезаписывает
void LogInput(const string& input) {
    static ofstream logFile("program_log.txt", ios::app);
    if (logFile.is_open()) {
        logFile << input << endl;
    }
}

string GetName() {
    string name;
    while (true) {
        getline(cin, name);
        if (!name.empty()) {
            LogInput(name);
            return name;
        }
        else {
            cout << "Неверный ввод. Пожалуйста, введите непустое название: ";
        }
    }
}

void WaitForAnyKey() {
    cout << "Нажмите Enter для продолжения..." << endl;
    cin.ignore();
    cin.get();
}

void ShowAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
    cout << "\n=== ВСЕ ОБЪЕКТЫ ===" << endl;

    if (pipes.empty()) {
        cout << "Нет доступных труб!" << endl;
    }
    else {
        cout << "\n--- ТРУБЫ ---" << endl;
        for (const auto& pair : pipes) {
            cout << pair.second;
        }
        cout << "Всего труб: " << pipes.size() << endl;
    }

    if (css.empty()) {
        cout << "Нет доступных КС!" << endl;
    }
    else {
        cout << "\n--- КОМПРЕССОРНЫЕ СТАНЦИИ ---" << endl;
        for (const auto& pair : css) {
            cout << pair.second;
        }
        cout << "Всего КС: " << css.size() << endl;
    }
}

void SaveAllObjects(const unordered_map<int, Pipe>& pipes, const unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для сохранения: ";
    filename = GetName();

    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    // Сохраняем трубы
    file << "PIPES " << pipes.size() << endl;
    for (const auto& pair : pipes) {
        file << pair.second;
    }

    // Сохраняем КС
    file << "CS " << css.size() << endl;
    for (const auto& pair : css) {
        file << pair.second;
    }

    file.close();
    cout << "Все объекты успешно сохранены в файл: " << filename << endl;
}

void LoadAllObjects(unordered_map<int, Pipe>& pipes, unordered_map<int, CS>& css) {
    string filename;

    cout << "Введите имя файла для загрузки: ";
    filename = GetName();

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    unordered_map<int, Pipe> tempPipes;
    unordered_map<int, CS> tempCSS;

    string section;
    int count;

    // Загружаем трубы
    if (!(file >> section) || section != "PIPES") {
        cout << "Файл поврежден: отсутствует секция PIPES!" << endl;
        return;
    }

    if (!(file >> count) || count < 0) {
        cout << "Файл поврежден: неверное количество труб!" << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        Pipe pipe;
        if (!(file >> pipe)) {
            cout << "Ошибка чтения данных трубы!" << endl;
            return;
        }
        Pipe::updateNextId(pipe.getId() + 1);
        tempPipes.insert({ pipe.getId(), pipe });
    }

    // Загружаем КС
    if (!(file >> section) || section != "CS") {
        cout << "Файл поврежден: отсутствует секция CS!" << endl;
        return;
    }

    if (!(file >> count) || count < 0) {
        cout << "Файл поврежден: неверное количество КС!" << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        CS cs;
        if (!(file >> cs)) {
            cout << "Ошибка чтения данных КС!" << endl;
            return;
        }
        CS::updateNextId(cs.getId() + 1);
        tempCSS.insert({ cs.getId(), cs });
    }

    pipes = tempPipes;
    css = tempCSS;
    file.close();
    cout << "Все объекты успешно загружены из файла: " << filename << endl;
}