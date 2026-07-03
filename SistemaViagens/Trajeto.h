#ifndef TRAJETO_H
#define TRAJETO_H
#include "Cidade.h"

class Trajeto {
private:
    Cidade* origem;
    Cidade* destino;
    char tipo;
    int distancia;
public:
    Trajeto(Cidade* origem, Cidade* destino, char tipo, int distancia)
        : origem(origem), destino(destino), tipo(tipo), distancia(distancia) {}
    
    Cidade* getOrigem() { return origem; }
    Cidade* getDestino() { return destino; }
    char getTipo() { return tipo; }
    int getDistancia() { return distancia; }
};
#endif