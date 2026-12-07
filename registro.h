// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef REGISTRO_H
#define REGISTRO_H

#include "data.h"

// estrutura pra registrar a entrada/saida do dinheiro
typedef struct {
    int posicao;
    Data data;
    char nome[TAM_NOME]; 
    char resumo[TAM_RESUMO]; 
    int categoria; 
    int tipoPagamento;
    float valor;
} Registro;

// Cria, valida e retorna um registro
Registro criarRegistro();

// Imprimir registro 
void imprimirRegistro(const Registro r);

#endif