#ifndef LISTA_PLANILHA_H
#define LISTA_PLANILHA_H

#include "noPlanilha.h"

// Guarda o endereço de memória da primeira planilha
typedef struct {
    NoPlanilha *inicio;
    int tam;
} ListaPlanilhas;

// cria uma planilha e inicializar os meses
Planilha criarPlanilha(int ano);

// insere planilha em ordenado por ano
int inserirPlanilhaOrdenadaPorAno(ListaPlanilhas *lp, const Planilha *anual);

// adiciona planilha
void adicionarPlanilha(ListaPlanilhas *lp, int ano);

// retorna a planilha anual
NoPlanilha *buscarPlanilha(ListaPlanilhas *lp, int ano);

// inicializa a planilha com variaveis pré criadas
void inicializarPlanilha(ListaPlanilhas *lp, Registro r);

// adicionar registro na planilha
void adicionarRegistroNaPlanilha(ListaPlanilhas *lp);

// libera a memória da planilha
void liberarPlanilha(ListaPlanilhas *lp);

#endif