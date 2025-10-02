//least_laxity.cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

struct Tarefa {
    string nome;
    int C, T, D;
    int restante, proxima_chegada, deadline;
};

int main() {
    vector<Tarefa> tarefas = {
        {"A", 3, 7, 7, 0, 0, 0},
        {"B", 2, 12, 12, 0, 0, 0},
        {"C", 2, 20, 20, 0, 0, 0}
    };

    int hiperperiodo = 420;
    for (int t = 0; t < hiperperiodo; t++) {
        for (auto &task : tarefas) {
            if (t % task.T == 0) {
                task.restante = task.C;
                task.deadline = t + task.D;
            }
        }

        int idx = -1, minLax = INT_MAX;
        for (int i = 0; i < tarefas.size(); i++) {
            if (tarefas[i].restante > 0) {
                int lax = tarefas[i].deadline - (t + tarefas[i].restante);
                if (lax < minLax) { minLax = lax; idx = i; }
            }
        }

        if (idx != -1) {
            cout << "t=" << t << " -> " << tarefas[idx].nome << "\n";
            tarefas[idx].restante--;
        }
    }
}
