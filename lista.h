// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef LISTA_H
#define LISTA_H

#include "no.h"

// cria uma lista que guarda o endereço do primeiro no e o tamanho da lista
typedef struct {
    No *inicio;
    int tam;
    int mes;
    int ano;
} Lista;

// Insere um nó de registro ordenado por data
int inserirRegistroOrdenadoPorDia(Lista *lr, const Registro *r);

// adiciona entrada
void adicionarRegistro(Lista *l, Data data);

// filtra os registros em um vetor dinamico e retorna eles
Registro *filtrarRegistroMensal(Lista *l, int filtroTipoTransacao, int filtroCategoria, int filtroMetodoPagamento, float filtroValorMinimo, Registro *resultados, int *qtdTotal);

// Função recursiva que libera a memória de trás para frente 
void liberarNosRecursivo(No *atual);

// libera a lista, chamando uma funcao recursiva
void liberarLista(Lista *l);

#endif