#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

// Conjectura de Collatz usando 64 bits (Requisito 7 do trabalho)
unsigned long long calcular_s(unsigned long long n) {
    unsigned long long passos = 0;
    while (n > 1) {
        if (n % 2 == 0) {
            n /= 2;
        } else {
            n = 3 * n + 1;
        }
        passos++;
    }
    return passos;
}

struct ThreadData {
    unsigned long long inicio_faixa;
    unsigned long long fim_faixa;
    int id;
    std::string particao;
    unsigned long long total_elementos_L;
    unsigned long long W;
    unsigned long long A_global;
    double tempo_execucao;
    unsigned long long checksum; // Para guardar o resultado e evitar otimização do -O3 pois estava "ignorando" o looping
};

// Função para cada Thread
void* funcao_thread(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    
    auto t_inicio = std::chrono::high_resolution_clock::now();

    unsigned long long checksum_local = 0; 
    if (data->particao == "bloco") {
        for (unsigned long long n = data->inicio_faixa; n <= data->fim_faixa; ++n) {
            checksum_local += calcular_s(n);
        }
    } else if (data->particao == "ciclico") {
        for (unsigned long long i = data->id; i < data->total_elementos_L; i += data->W) {
            unsigned long long n = data->A_global + i;
            checksum_local += calcular_s(n);
        }
    }

    data->checksum = checksum_local;

    auto t_fim = std::chrono::high_resolution_clock::now();
    data->tempo_execucao = std::chrono::duration<double>(t_fim - t_inicio).count();

    pthread_exit(NULL);
}

int main(int argc, char* argv[]) {

    if (argc != 7) {
        std::cerr << "Uso correto: ./varredor <A> <B> <W> <modo> <particao> <arquivo_saida>\n";
        return 1;
    }

    unsigned long long A = std::stoull(argv[1]);
    unsigned long long B = std::stoull(argv[2]);
    unsigned long long W = std::stoull(argv[3]);
    std::string modo = argv[4];
    std::string particao = argv[5];
    std::string arquivo_saida = argv[6];

    unsigned long long L = (B >= A) ? (B - A + 1) : 0;

    auto t_global_inicio = std::chrono::high_resolution_clock::now();

    std::vector<double> tempos_filhos;
    auto t_apos_filhos = t_global_inicio;
    unsigned long long checksum_total_global = 0;

    // Requisito 4 e Checkpoint)
    if (W == 1) {
        for (unsigned long long n = A; n <= B; ++n) {
            checksum_total_global += calcular_s(n);
        }

        auto t_global_fim = std::chrono::high_resolution_clock::now();
        double tempo_total = std::chrono::duration<double>(t_global_fim - t_global_inicio).count();

        std::ofstream out(arquivo_saida);
        out << std::scientific << std::setprecision(2)
            << modo << "," << particao << "," << W << "," << L << ","
            << tempo_total << ",-1.00e+00,-1.00e+00,-1.00e+00\n";
        out.close();
        
        // Efeito "observável" para impedir o -O3 de ignorar/deletar o loop, basicamente era como se deletasse ou algo do tipo, isso evita
        std::cerr << "[W=1] Checksum calculado: " << checksum_total_global << "\n";
        return 0;
    }

    // CASO 2 (W >= 2)
    if (modo == "thread") {
        std::vector<pthread_t> threads(W);
        std::vector<ThreadData> t_data(W);

        
        for (unsigned long long w = 0; w < W; ++w) {
            t_data[w].id = w;
            t_data[w].particao = particao;
            t_data[w].total_elementos_L = L;
            t_data[w].W = W;
            t_data[w].A_global = A;
            t_data[w].checksum = 0;

            if (particao == "bloco") {
                unsigned long long base_size = L / W;
                unsigned long long resto = L % W;
                t_data[w].inicio_faixa = A + w * base_size + (w < resto ? w : resto);
                t_data[w].fim_faixa = t_data[w].inicio_faixa + base_size - (w < resto ? 0 : 1);
                if (w < resto) t_data[w].fim_faixa++;
            } else {
                t_data[w].inicio_faixa = A;
                t_data[w].fim_faixa = B;
            }

            pthread_create(&threads[w], NULL, funcao_thread, (void*)&t_data[w]);
        }

        for (unsigned long long w = 0; w < W; ++w) {
            pthread_join(threads[w], NULL);
            tempos_filhos.push_back(t_data[w].tempo_execucao);
            checksum_total_global += t_data[w].checksum;
        }

        t_apos_filhos = std::chrono::high_resolution_clock::now();

    } else if (modo == "processo") {
        std::vector<pid_t> filhos(W);

        for (unsigned long long w = 0; w < W; ++w) {
            pid_t pid = fork();
            if (pid < 0) {
                std::cerr << "Erro ao criar processo filho.\n";
                return 1;
            } else if (pid == 0) {
                // Código executado pelo Processo Filho
                auto t_inicio_filho = std::chrono::high_resolution_clock::now();

                unsigned long long checksum_local = 0;
                unsigned long long inicio_f = A, fim_f = B;
                if (particao == "bloco") {
                    unsigned long long base_size = L / W;
                    unsigned long long resto = L % W;
                    inicio_f = A + w * base_size + (w < resto ? w : resto);
                    fim_f = inicio_f + base_size - (w < resto ? 0 : 1);
                    if (w < resto) fim_f++;
                    
                    for (unsigned long long n = inicio_f; n <= fim_f; ++n) {
                        checksum_local += calcular_s(n);
                    }
                } else {
                    for (unsigned long long i = w; i < L; i += W) {
                        unsigned long long n = A + i;
                        checksum_local += calcular_s(n);
                    }
                }

                auto t_fim_filho = std::chrono::high_resolution_clock::now();
                double tempo_filho = std::chrono::duration<double>(t_fim_filho - t_inicio_filho).count();

                // Gravação no arquivo parcial do filho (Requisito 6) - Salvando o tempo e checksum juntos
                std::string nome_parcial = "parcial_" + std::to_string(w) + ".txt";
                std::ofstream f_parcial(nome_parcial);
                f_parcial << std::scientific << std::setprecision(9) << tempo_filho << " " << checksum_local;
                f_parcial.close();

                exit(0);
            } else {
                filhos[w] = pid;
            }
        }

        for (unsigned long long w = 0; w < W; ++w) {
            waitpid(filhos[w], NULL, 0);
            
            std::string nome_parcial = "parcial_" + std::to_string(w) + ".txt";
            std::ifstream f_parcial(nome_parcial);
            double tempo_filho;
            unsigned long long checksum_filho;
            if (f_parcial >> tempo_filho >> checksum_filho) {
                tempos_filhos.push_back(tempo_filho);
                checksum_total_global += checksum_filho;
            }
            f_parcial.close();
            remove(nome_parcial.c_str());
        }

        t_apos_filhos = std::chrono::high_resolution_clock::now();
    }

    double tempo_max = 0.0, tempo_min = 0.0;
    if (!tempos_filhos.empty()) {
        tempo_max = *std::max_element(tempos_filhos.begin(), tempos_filhos.end());
        tempo_min = *std::min_element(tempos_filhos.begin(), tempos_filhos.end());
    }

    auto t_global_fim = std::chrono::high_resolution_clock::now();

    double tempo_total = std::chrono::duration<double>(t_global_fim - t_global_inicio).count();
    double tempo_agregacao = std::chrono::duration<double>(t_global_fim - t_apos_filhos).count();

    // Gravação da linha única final no formato CSV (Requisito 8 e 9 do trabalho)
    std::ofstream out(arquivo_saida);
    if (out.is_open()) {
        out << std::scientific << std::setprecision(2)
            << modo << "," << particao << "," << W << "," << L << ","
            << tempo_total << "," << tempo_max << "," << tempo_min << "," << tempo_agregacao << "\n";
        out.close();
    }
    // (soma de verificação da quantidade de passos da Conjectura de Collatz, para que o looping não seja apagado/eliminado)
    std::cerr << "Checksum total: " << checksum_total_global << "\n";

    return 0;
}
