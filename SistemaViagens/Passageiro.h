#ifndef PASSAGEIRO_H
#define PASSAGEIRO_H
#include <string>
#include "Cidade.h"

class Passageiro {
private:
    std::string nome;
    Cidade* localAtual;
public:
    Passageiro(std::string nome, Cidade* localAtual) : nome(nome), localAtual(localAtual) {}
    
    std::string getNome() { return nome; }
    Cidade* getLocalAtual() { return localAtual; }
    void setLocalAtual(Cidade* local) { localAtual = local; }
};
#endif