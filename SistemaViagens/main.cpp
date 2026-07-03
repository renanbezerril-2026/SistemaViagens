#include <iostream>
#include <string>
#include <vector>
#include "ControladorDeTransito.h"

int main() {
    ControladorDeTransito ctrl;
    ctrl.carregarDados();

    int opcao = -1;

    while (opcao != 0) {
        std::cout << "\n--- SISTEMA CONTROLADOR DE VIAGENS ---\n";
        std::cout << "1. Cadastrar Cidade\n";
        std::cout << "2. Cadastrar Trajeto\n";
        std::cout << "3. Cadastrar Transporte\n";
        std::cout << "4. Cadastrar Passageiro\n";
        std::cout << "5. Iniciar Viagem\n";
        std::cout << "6. Avancar Horas\n";
        std::cout << "7. Relatorio de Estado\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha uma opcao: ";
        std::cin >> opcao;

        if (opcao == 1) {
            std::string nome;
            std::cout << "Nome da cidade (sem espacos): ";
            std::cin >> nome;
            ctrl.cadastrarCidade(nome);
            ctrl.salvarDados();
        } 
        else if (opcao == 2) {
            std::string orig, dest;
            char tipo;
            int dist;
            std::cout << "Origem: "; std::cin >> orig;
            std::cout << "Destino: "; std::cin >> dest;
            std::cout << "Tipo (A/T): "; std::cin >> tipo;
            std::cout << "Distancia (km): "; std::cin >> dist;
            ctrl.cadastrarTrajeto(orig, dest, tipo, dist);
            ctrl.salvarDados();
        }
        else if (opcao == 3) {
            std::string nome, local;
            char tipo;
            int cap, vel, distDesc, tempDesc;
            std::cout << "Nome: "; std::cin >> nome;
            std::cout << "Tipo (A/T): "; std::cin >> tipo;
            std::cout << "Capacidade: "; std::cin >> cap;
            std::cout << "Velocidade: "; std::cin >> vel;
            std::cout << "Distancia descanso: "; std::cin >> distDesc;
            std::cout << "Tempo descanso: "; std::cin >> tempDesc;
            std::cout << "Local atual: "; std::cin >> local;
            ctrl.cadastrarTransporte(nome, tipo, cap, vel, distDesc, tempDesc, local);
            ctrl.salvarDados();
        }
        else if (opcao == 4) {
            std::string nome, local;
            std::cout << "Nome do passageiro: "; std::cin >> nome;
            std::cout << "Local atual: "; std::cin >> local;
            ctrl.cadastrarPassageiro(nome, local);
            ctrl.salvarDados();
        }
        else if (opcao == 5) {
            std::string transp, orig, dest, passag;
            std::vector<std::string> passags;
            int qtd;
            std::cout << "Transporte: "; std::cin >> transp;
            std::cout << "Origem: "; std::cin >> orig;
            std::cout << "Destino: "; std::cin >> dest;
            std::cout << "Quantos passageiros? "; std::cin >> qtd;
            for (int i = 0; i < qtd; ++i) {
                std::cout << "Nome do passageiro " << i+1 << ": ";
                std::cin >> passag;
                passags.push_back(passag);
            }
            ctrl.iniciarViagem(transp, passags, orig, dest);
        }
        else if (opcao == 6) {
            int horas;
            std::cout << "Horas para avancar: "; std::cin >> horas;
            ctrl.avancarHoras(horas);
            ctrl.salvarDados();
        }
        else if (opcao == 7) {
            ctrl.relatarEstado();
        }
    }

    ctrl.salvarDados();
    return 0;
}