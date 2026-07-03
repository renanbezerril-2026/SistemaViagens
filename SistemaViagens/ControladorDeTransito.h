#ifndef CONTROLADOR_H
#define CONTROLADOR_H
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <algorithm>
#include "Cidade.h"
#include "Trajeto.h"
#include "Transporte.h"
#include "Passageiro.h"
#include "Viagem.h"

class ControladorDeTransito {
private:
    std::vector<Cidade*> cidades;
    std::vector<Trajeto*> trajetos;
    std::vector<Transporte*> transportes;
    std::vector<Passageiro*> passageiros;
    std::vector<Viagem*> viagens;

    std::vector<Trajeto*> calcularMelhorTrajeto(Cidade* origem, Cidade* destino, char tipoTransporte) {
        std::map<Cidade*, int> dist;
        std::map<Cidade*, Trajeto*> anterior;
        std::vector<Cidade*> q;

        for (auto c : cidades) {
            dist[c] = 999999;
            q.push_back(c);
        }
        dist[origem] = 0;

        while (!q.empty()) {
            Cidade* u = nullptr;
            int menor = 999999;
            for (auto c : q) {
                if (dist[c] <= menor) {
                    menor = dist[c];
                    u = c;
                }
            }

            if (u == nullptr || menor == 999999 || u == destino) break;

            q.erase(std::remove(q.begin(), q.end(), u), q.end());

            for (auto t : trajetos) {
                if (t->getTipo() == tipoTransporte) {
                    if (t->getOrigem() == u) {
                        Cidade* v = t->getDestino();
                        if (dist[u] + t->getDistancia() < dist[v]) {
                            dist[v] = dist[u] + t->getDistancia();
                            anterior[v] = t;
                        }
                    } else if (t->getDestino() == u) {
                        Cidade* v = t->getOrigem();
                        if (dist[u] + t->getDistancia() < dist[v]) {
                            dist[v] = dist[u] + t->getDistancia();
                            anterior[v] = t;
                        }
                    }
                }
            }
        }

        std::vector<Trajeto*> caminho;
        if (dist[destino] == 999999) return caminho;

        Cidade* atual = destino;
        while (atual != origem) {
            Trajeto* t = anterior[atual];
            caminho.push_back(t);
            atual = (t->getOrigem() == atual) ? t->getDestino() : t->getOrigem();
        }
        std::reverse(caminho.begin(), caminho.end());
        return caminho;
    }

public:
    Cidade* buscarCidade(std::string nome) {
        for (auto c : cidades) {
            if (c->getNome() == nome) return c;
        }
        return nullptr;
    }

    Transporte* buscarTransporte(std::string nome) {
        for (auto t : transportes) {
            if (t->getNome() == nome) return t;
        }
        return nullptr;
    }

    void cadastrarCidade(std::string nome) {
        if (!buscarCidade(nome)) {
            cidades.push_back(new Cidade(nome));
        }
    }

    void cadastrarTrajeto(std::string nomeOrigem, std::string nomeDestino, char tipo, int distancia) {
        Cidade* origem = buscarCidade(nomeOrigem);
        Cidade* destino = buscarCidade(nomeDestino);
        if (origem && destino) {
            trajetos.push_back(new Trajeto(origem, destino, tipo, distancia));
        }
    }

    void cadastrarTransporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, std::string localAtual) {
        Cidade* local = buscarCidade(localAtual);
        if (local && !buscarTransporte(nome)) {
            transportes.push_back(new Transporte(nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, local));
        }
    }

    void cadastrarPassageiro(std::string nome, std::string localAtual) {
        Cidade* local = buscarCidade(localAtual);
        if (local) {
            passageiros.push_back(new Passageiro(nome, local));
        }
    }

    void iniciarViagem(std::string nomeTransporte, std::vector<std::string> nomesPassageiros, std::string nomeOrigem, std::string nomeDestino) {
        Transporte* t = buscarTransporte(nomeTransporte);
        Cidade* orig = buscarCidade(nomeOrigem);
        Cidade* dest = buscarCidade(nomeDestino);

        if (!t || !orig || !dest) {
            std::cout << "\nErro: Transporte ou cidades invalidas.\n";
            return;
        }

        if (t->getLocalAtual() != orig) {
            std::cout << "\nErro: O transporte nao esta na cidade de origem.\n";
            return;
        }

        std::vector<Passageiro*> pass;
        for (auto np : nomesPassageiros) {
            for (auto p : passageiros) {
                if (p->getNome() == np && p->getLocalAtual() == orig) {
                    pass.push_back(p);
                }
            }
        }

        std::vector<Trajeto*> rota = calcularMelhorTrajeto(orig, dest, t->getTipo());

        if (rota.empty() && orig != dest) {
            std::cout << "\nErro: Viagem impossivel. Nao ha trajeto compativel para o destino.\n";
            return;
        }

        Viagem* primeira = nullptr;
        Viagem* anterior = nullptr;

        for (auto traj : rota) {
            Cidade* c_orig = (anterior == nullptr) ? orig : anterior->getDestino();
            Cidade* c_dest = (traj->getOrigem() == c_orig) ? traj->getDestino() : traj->getOrigem();

            Viagem* v = new Viagem(t, pass, c_orig, c_dest, traj->getDistancia());

            if (!primeira) primeira = v;
            else anterior->setProxima(v);

            anterior = v;
        }

        if (primeira) {
            primeira->iniciarViagem();
            viagens.push_back(primeira);
            std::cout << "\nViagem iniciada com sucesso. Rota conectada criada!\n";
        }
    }

    void avancarHoras(int horas) {
        std::cout << "\nAvancando " << horas << " horas...\n";
        for (auto v : viagens) {
            v->avancarHoras(horas);
        }
    }

    void relatarEstado() {
        std::cout << "\n=== RELATORIO DE ESTADO ===\n";
        std::cout << "Cidades cadastradas: " << cidades.size() << "\n";
        for (auto t : transportes) {
            std::cout << "Transporte: " << t->getNome() << " | Local: " << t->getLocalAtual()->getNome() << "\n";
        }
        for (auto p : passageiros) {
            std::cout << "Passageiro: " << p->getNome() << " | Local: " << p->getLocalAtual()->getNome() << "\n";
        }
        std::cout << "===========================\n";
    }

    void salvarDados() {
        std::ofstream fileCidades("cidades.txt");
        for (auto c : cidades) fileCidades << c->getNome() << "\n";
        fileCidades.close();

        std::ofstream fileTrajetos("trajetos.txt");
        for (auto t : trajetos) fileTrajetos << t->getOrigem()->getNome() << " " << t->getDestino()->getNome() << " " << t->getTipo() << " " << t->getDistancia() << "\n";
        fileTrajetos.close();

        std::ofstream fileTransportes("transportes.txt");
        for (auto tr : transportes) fileTransportes << tr->getNome() << " " << tr->getTipo() << " " << tr->getCapacidade() << " " << tr->getVelocidade() << " " << tr->getDistanciaEntreDescansos() << " " << tr->getTempoDescanso() << " " << tr->getLocalAtual()->getNome() << "\n";
        fileTransportes.close();

        std::ofstream filePassageiros("passageiros.txt");
        for (auto p : passageiros) filePassageiros << p->getNome() << " " << p->getLocalAtual()->getNome() << "\n";
        filePassageiros.close();
    }

    void carregarDados() {
        std::ifstream fileCidades("cidades.txt");
        std::string nome;
        while (fileCidades >> nome) cadastrarCidade(nome);
        fileCidades.close();

        std::ifstream fileTrajetos("trajetos.txt");
        std::string orig, dest;
        char tipo;
        int dist;
        while (fileTrajetos >> orig >> dest >> tipo >> dist) cadastrarTrajeto(orig, dest, tipo, dist);
        fileTrajetos.close();

        std::ifstream fileTransportes("transportes.txt");
        std::string local;
        int cap, vel, distDesc, tempDesc;
        while (fileTransportes >> nome >> tipo >> cap >> vel >> distDesc >> tempDesc >> local) {
            cadastrarTransporte(nome, tipo, cap, vel, distDesc, tempDesc, local);
        }
        fileTransportes.close();

        std::ifstream filePassageiros("passageiros.txt");
        while (filePassageiros >> nome >> local) cadastrarPassageiro(nome, local);
        filePassageiros.close();
    }
};
#endif