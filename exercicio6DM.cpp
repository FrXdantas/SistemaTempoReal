//deadline_monotonic.cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Tarefa {
    string nome;
    int C, T, D;
    int restante, proxima_chegada;
};

int main() {
    vector<Tarefa> tarefas = {
        {"A", 3, 7, 7, 0, 0},
        {"B", 2, 12, 12, 0, 0},
        {"C", 2, 20, 20, 0, 0}
    };

    sort(tarefas.begin(), tarefas.end(), [](Tarefa a, Tarefa b) {
        return a.D < b.D; // Menor deadline = maior prioridade
    });

    int hiperperiodo = 420;
    for (int t = 0; t < hiperperiodo; t++) {
        for (auto &task : tarefas)
            if (t % task.T == 0) task.restante = task.C;

        for (auto &task : tarefas) {
            if (task.restante > 0) {
                cout << "t=" << t << " -> " << task.nome << "\n";
                task.restante--;
                break;
            }
        }
    }
}
