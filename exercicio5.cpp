
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

struct Tarefa {
    string nome;
    int C;  // Tempo de computação
    int T;  // Período
    int D;  // Deadline
    int restante;
    int proxima_chegada;
};

int main() {
    //Exemplo usando Tabela 1 - pode ser alterado para Tabela 2 ou 6 
    vector<Tarefa> tarefas = {
        {"A", 3, 7, 7, 0, 0},
        {"B", 2, 12, 12, 0, 0},
        {"C", 2, 20, 20, 0, 0}
    };

    //Ordena por período - prioridade fixa RM 
    sort(tarefas.begin(), tarefas.end(), [](Tarefa a, Tarefa b) {
        return a.T < b.T;
    });

    int hiperperiodo = 420; //MMC dos períodos (7, 12, 20)
    cout << "Escalonamento RM (Gantt simplificado):\n";

    for (int tempo = 0; tempo < hiperperiodo; tempo++) {
        // Chegada de novas instâncias
        for (auto &t : tarefas) {
            if (tempo % t.T == 0) {
                t.restante = t.C;
                t.proxima_chegada = tempo;
            }
        }

        // Seleciona a tarefa pronta com maior prioridade
        for (auto &t : tarefas) {
            if (t.restante > 0) {
                cout << "t=" << tempo << " -> executando " << t.nome << "\n";
                t.restante--;
                break;
            }
        }
    }

    return 0;
}
