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

// Listar os registros por filtro:
// (1) tipo de transação
// (2) categorias
// (3) método de pagamento
int listarRegistroMensalPorFiltro(Lista *l, int filtroTipoTransacao, int filtroCategoria, int filtroMetodoPagamento, int filtroValorMinimo);

// libera a lista, chamando uma funcao recursiva
void liberarLista(Lista *l);

#endif