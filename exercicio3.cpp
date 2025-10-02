#include <iostream>
#include <thread>
#include <chrono>

//tempos de execução em ms (conforme enunciado)
constexpr int CA = 10;
constexpr int CB = 8;
constexpr int CC = 5;
constexpr int CD = 4;
constexpr int CE = 2;

//funções-tarefa (simulação)
void taskA() { /* trabalho real aqui */ std::this_thread::sleep_for(std::chrono::milliseconds(CA)); }
void taskB() { std::this_thread::sleep_for(std::chrono::milliseconds(CB)); }
void taskC() { std::this_thread::sleep_for(std::chrono::milliseconds(CC)); }
void taskD() { std::this_thread::sleep_for(std::chrono::milliseconds(CD)); }
void taskE() { std::this_thread::sleep_for(std::chrono::milliseconds(CE)); }

int main() {
    using clock = std::chrono::steady_clock;
    const int frame_ms = 25;
    const int major_cycle_ms = 100;

    std::cout << "Executivo cíclico: frame=" << frame_ms << "ms, major cycle=" << major_cycle_ms << "ms\n";

    //loop principal: repete indefinidamente
    auto next_cycle_start = clock::now();
    while (true) {
        //4 frames por major cycle
        for (int frame = 1; frame <= major_cycle_ms / frame_ms; ++frame) {
            auto frame_start = clock::now();

            //despacho conforme plano (Frame 1..4)
            if (frame == 1) {
                taskA(); taskB(); taskC();
                std::cout << "[Frame 1] A B C\n";
            } else if (frame == 2) {
                taskA(); taskB(); taskD();
                std::cout << "[Frame 2] A B D\n";
            } else if (frame == 3) {
                taskA(); taskB(); taskC();
                std::cout << "[Frame 3] A B C\n";
            } else if (frame == 4) {
                taskA(); taskB(); taskD(); taskE();
                std::cout << "[Frame 4] A B D E\n";
            }

            //aguarda até o fim do frame (sincroniza)
            auto frame_end_expected = frame_start + std::chrono::milliseconds(frame_ms);
            std::this_thread::sleep_until(frame_end_expected);

            //opcional: checar estouro de deadline
            auto actual = clock::now();
            if (actual > frame_end_expected + std::chrono::milliseconds(1)) {
                std::cerr << "Warning: frame " << frame << " overran its slot (lateness "
                          << std::chrono::duration_cast<std::chrono::milliseconds>(actual - frame_end_expected).count()
                          << " ms)\n";
            }
        }

        //repete (major cycle reinicia automaticamente)
    }

    return 0;
}

