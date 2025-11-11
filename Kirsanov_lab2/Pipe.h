#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <sstream>
using namespace std;

class Pipe {
    static int nextId;
    int id;
    string name;
    double length;
    int diameter;
    bool inRepair;
public:
    Pipe();
    Pipe(int id, string name, double length, int diameter, bool inRepair);

    int getId() const { return id; }
    string getName() const { return name; }
    double getLength() const { return length; }
    int getDiameter() const { return diameter; }
    bool isInRepair() const { return inRepair; }

    void setRepairStatus(bool status) { inRepair = status; }

    // Статический метод для управления ID
    static void updateNextId(int newId) { if (newId > nextId) nextId = newId; }

    friend ostream& operator<<(ostream& out, const Pipe& pipe);
    friend istream& operator>>(istream& in, Pipe& pipe);
    friend ofstream& operator<<(ofstream& out, const Pipe& pipe);
    friend ifstream& operator>>(ifstream& in, Pipe& pipe);
};

// Функции для работы с контейнером труб
void AddPipe(unordered_map<int, Pipe>& pipes);
vector<int> SearchPipeMenu(const unordered_map<int, Pipe>& pipes);
void EditFoundPipes(unordered_map<int, Pipe>& pipes, const vector<int>& foundIds);
vector<int> SelectPipeIds(const vector<int>& availableIds);

// Мелкие функции для конкретных действий
vector<int> SearchPipesByName(const unordered_map<int, Pipe>& pipes);
vector<int> SearchPipesByRepairStatus(const unordered_map<int, Pipe>& pipes);
void ChangePipeRepairStatus(unordered_map<int, Pipe>& pipes, const vector<int>& pipeIds);
void DeleteSelectedPipes(unordered_map<int, Pipe>& pipes, const vector<int>& pipeIds);
void ProcessPipeAction(unordered_map<int, Pipe>& pipes, const vector<int>& selectedIds);
void ProcessPipeSelection(unordered_map<int, Pipe>& pipes, const vector<int>& foundIds);
