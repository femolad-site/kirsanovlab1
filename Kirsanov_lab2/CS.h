#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
using namespace std;

class CS {
    static int nextId;
    int id;
    string name;
    int count;
    int inwork;
    string category;

public:
    CS();
    CS(int id, string name, int count, int inwork, string category);

    // Геттеры
    int getId() const { return id; }
    string getName() const { return name; }
    int getCount() const { return count; }
    int getInwork() const { return inwork; }
    string getCategory() const { return category; }

    // Сеттеры
    void setInwork(int newInwork) {
        if (newInwork >= 0 && newInwork <= count)
            inwork = newInwork;
    }

    // Расчет процента незадействованных цехов
    double getUnusedPercentage() const {
        if (count == 0) return 0.0;
        return ((count - inwork) * 100.0) / count;
    }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }

    friend ostream& operator<<(ostream& out, const CS& cs);
    friend istream& operator>>(istream& in, CS& cs);
    friend ofstream& operator<<(ofstream& out, const CS& cs);
    friend ifstream& operator>>(ifstream& in, CS& cs);
};

// Функции для работы с контейнером КС
void AddCS(unordered_map<int, CS>& css);
vector<int> SearchCSMenu(const unordered_map<int, CS>& css);
void EditFoundCS(unordered_map<int, CS>& css, const vector<int>& foundIds);

vector<int> SearchCSByName(const unordered_map<int, CS>& css);
vector<int> SearchCSByUnusedPercentage(const unordered_map<int, CS>& css);
void ChangeCSInWork(unordered_map<int, CS>& css, int csId);
void DeleteCS(unordered_map<int, CS>& css, int csId);

vector<int> SelectCSIds(const vector<int>& availableIds);
void ChangeCSInWorkBatch(unordered_map<int, CS>& css, const vector<int>& csIds);
void DeleteSelectedCS(unordered_map<int, CS>& css, const vector<int>& csIds);
void ProcessCSAction(unordered_map<int, CS>& css, const vector<int>& selectedIds);
void ProcessCSSelection(unordered_map<int, CS>& css, const vector<int>& foundIds);