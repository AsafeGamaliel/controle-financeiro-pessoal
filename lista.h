// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef LISTA_H
#define LISTA_H

#include "no.h"

// cria uma lista que guarda o endereço do primeiro no e o tamanho da lista
typedef struct {
    No *inicio;
    int tam;
} Lista;

// adiciona entrada
void adicionarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos);

// Insere um nó ordenado por data
int inserirOrdenadoPorData(Lista *l, const Registro *r);

// Lista os registros na tela 
void listarRegistro(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

// Buscar registro por nome
No *buscarPorNome(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

// Buscar registro por posição
No *buscarPorPosicao(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

// Alterar registro por nome ou posicao
void alterarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos);

// decide se remove por nome ou posicao
void removerRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

// Remover registro por nome
void removerRegistroPorNome(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

// remove registros por posicao
void removerRegistroPorPosicao(Lista *l, int posicao);

// relatorio por categoria
void relatorioPorCategoria(const Lista *l, const char categorias[][TAM_NOME], int qtdCategorias);

// relatorio das categoria por mes
void relatorioCategoriaPorMes(const Lista *l, const char categorias[][TAM_NOME], int qtdCategorias);

// vai pegar os valores na main: maior, menor, media, calcula e modificar eles direto da função
int calcularEstatisticas(const Lista *l, float *maior, float *menor, float *media);

// Retorna um vetor dinâmico alocado com malloc e salva o tamanho encontrado em *qtdEncontrados
Registro *filtrarPorValorMinimo(const Lista *l, float valorMinimo, int *qtdEncontrados);

// chama a funcao de criar uma lista dinamica, e imprime ela.
void listarPorValorMinimo (const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

// função recursiva para liberar a memoria
void liberarNosRecursivo(No *p);

// libera a lista, chamando uma funcao recursiva
void destruirLista(Lista *l);

#endif