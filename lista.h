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

// Listar os registros por ordem de tipos de transação
void listarRegistroPorTipoTransacao(Lista *l);

// Buscar registro por nome
No *buscarPorNome(const Lista *l);

// Alterar registro por nome ou posicao
void alterarRegistro(Lista *l);

// Remover registro por nome
void removerRegistroPorNome(Lista *l);

// relatorio por categoria
void relatorioPorCategoria(const Lista *l, const char categorias[][TAM_NOME], int qtdCategorias);

// relatorio das categoria por mes
void relatorioCategoriaPorMes(const Lista *l, const char categorias[][TAM_NOME], int qtdCategorias);

// vai pegar os valores na main: maior, menor, media, calcula e modificar eles direto da função
int calcularEstatisticas(const Lista *l, float *maior, float *menor, float *media);

// Retorna um vetor dinâmico alocado com malloc e salva o tamanho encontrado em *qtdEncontrados
Registro *filtrarPorValorMinimo(const Lista *l, float valorMinimo, int *qtdEncontrados);

// chama a funcao de criar uma lista dinamica, e imprime ela.
void listarPorValorMinimo (const Lista *l);

// libera a lista, chamando uma funcao recursiva
void liberarLista(Lista *l);

#endif