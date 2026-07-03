#ifndef TRANSPORTE_H
#define TRANSPORTE_H
#include <string>
#include "Cidade.h"

class Transporte {
private:
    std::string nome;
    char tipo;
    int capacidade;
    int velocidade;
    int distancia_entre_descansos;
    int tempo_de_descanso;
    int tempo_de_descanso_atual;
    Cidade* localAtual;
public:
    Transporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, Cidade* localAtual)
        : nome(nome), tipo(tipo), capacidade(capacidade), velocidade(velocidade), distancia_entre_descansos(distancia_entre_descansos), tempo_de_descanso(tempo_de_descanso), tempo_de_descanso_atual(0), localAtual(localAtual) {}

    std::string getNome() { return nome; }
    char getTipo() { return tipo; }
    int getCapacidade() { return capacidade; }
    int getVelocidade() { return velocidade; }
    int getDistanciaEntreDescansos() { return distancia_entre_descansos; }
    int getTempoDescanso() { return tempo_de_descanso; }
    int getTempoDescansoAtual() { return tempo_de_descanso_atual; }
    void setTempoDescansoAtual(int tempo) { tempo_de_descanso_atual = tempo; }
    Cidade* getLocalAtual() { return localAtual; }
    void setLocalAtual(Cidade* local) { localAtual = local; }
};
#endif