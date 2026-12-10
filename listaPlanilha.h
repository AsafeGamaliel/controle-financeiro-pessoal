// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef LISTA_PLANILHA_H
#define LISTA_PLANILHA_H

#include "noPlanilha.h"

// Guarda o endereço de memória da primeira planilha
typedef struct {
    NoPlanilha *inicio;
    int tam;
} ListaPlanilhas;

// carrega os dados do arquivo
void carregarDadosDoArquivo(ListaPlanilhas *lp, const char *nomeArquivo);

// Salva todas as planilhas, meses e registros no arquivo .txt
void salvarDadosNoArquivo(const ListaPlanilhas *lp, const char *nomeArquivo);

// insere planilha em ordenado por ano
int inserirPlanilhaOrdenadaPorAno(ListaPlanilhas *lp, const Planilha *anual);

// adiciona planilha
void adicionarPlanilha(ListaPlanilhas *lp, int ano);

// retorna a planilha anual
NoPlanilha *buscarPlanilhaPorAno(ListaPlanilhas *lp, int ano);

// inicializa a planilha com variaveis pré criadas
void inicializarPlanilha(ListaPlanilhas *lp, Registro r);

// adicionar registro na planilha
void adicionarRegistroNaPlanilha(ListaPlanilhas *lp);

// lista os anos que existem dentro da lista de planilha
void listarAnos(ListaPlanilhas *lp);

// listar todas planilhas
void listarTodasPlanilhas(ListaPlanilhas *lp);

// lista as planilhas por filtros
void listarPlanilhaAnualPorFiltro(ListaPlanilhas *lp);

// Busca por nome
void buscarRegistroPorNomeNaPlanilha(const ListaPlanilhas *lp);

// Remove registro
void removerRegistroDaPlanilha(ListaPlanilhas *lp);

// Altera um registro
void alterarRegistroNaPlanilha(ListaPlanilhas *lp);

// Soma total gasto/ganho por categoria
void relatorioPorCategoriaNaPlanilha(const ListaPlanilhas *lp);

// Matriz de Categorias: 12 meses para um ano específico
void relatorioCategoriaPorMesNaPlanilha(const ListaPlanilhas *lp);

// Opção 9: Maior valor, menor valor, média e saldo líquido (Entradas - Saídas)
void calcularEstatisticasNaPlanilha(const ListaPlanilhas *lp);

// libera a memória da planilha
void liberarPlanilha(ListaPlanilhas *lp);

#endif