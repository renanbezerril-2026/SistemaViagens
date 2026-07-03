#ifndef VIAGEM_H
#define VIAGEM_H
#include <vector>
#include "Transporte.h"
#include "Passageiro.h"
#include "Cidade.h"

class Viagem {
private:
    Transporte* transporte;
    std::vector<Passageiro*> passageiros;
    Cidade* origem;
    Cidade* destino;
    Viagem* proxima;
    int horasEmTransito;
    bool emAndamento;
    int distanciaTotal;
    int distanciaPercorrida;
public:
    Viagem(Transporte* transporte, std::vector<Passageiro*> passageiros, Cidade* origem, Cidade* destino, int distanciaTotal)
        : transporte(transporte), passageiros(passageiros), origem(origem), destino(destino), proxima(nullptr), horasEmTransito(0), emAndamento(false), distanciaTotal(distanciaTotal), distanciaPercorrida(0) {}

    void setProxima(Viagem* prox) { proxima = prox; }
    void iniciarViagem() { emAndamento = true; }
    bool isEmAndamento() { return emAndamento; }
    Cidade* getOrigem() { return origem; }
    Cidade* getDestino() { return destino; }
    Transporte* getTransporte() { return transporte; }
    std::vector<Passageiro*> getPassageiros() { return passageiros; }

    void avancarHoras(int horas) {
        if (!emAndamento) {
            if (proxima != nullptr) {
                proxima->avancarHoras(horas);
            }
            return;
        }

        int horasRestantes = horas;
        while (horasRestantes > 0 && emAndamento) {
            horasEmTransito++;
            distanciaPercorrida += transporte->getVelocidade();
            horasRestantes--;

            if (distanciaPercorrida >= distanciaTotal) {
                emAndamento = false;
                
                if (proxima != nullptr) {
                    proxima->iniciarViagem();
                    if (horasRestantes > 0) {
                        proxima->avancarHoras(horasRestantes);
                    }
                } else {
                    transporte->setLocalAtual(destino);
                    for (auto p : passageiros) {
                        p->setLocalAtual(destino);
                    }
                }
            }
        }
    }
};
#endif