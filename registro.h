// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef REGISTRO_H
#define REGISTRO_H

#include "data.h"

// estrutura para cada registro:
// tipo de transação: entrada, parcelado, conta fixa e gasto variado
// categoria: salario, presente, saude
// metodo de pagamento: pix, debito, dinheiro
typedef struct {
    int tipoTransacao; 
    Data data; 
    char nome[TAM_NOME]; 
    char descricao[TAM_DESCRICAO]; 
    int categoria;  
    int metodoPagamento;
    float valor;
} Registro;

// Cria, valida e retorna um registro
Registro criarRegistro();

// Imprimir registro 
void imprimirRegistro(const Registro r);

#endif