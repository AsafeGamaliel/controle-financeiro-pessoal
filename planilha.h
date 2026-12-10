// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef PLANILHA_H
#define PLANILHA_H

#include "lista.h"

// cria a estrutura para a planilha do ano
typedef struct 
{
    int ano;
    Lista meses[12];
} Planilha;

// cria uma planilha e inicializar os meses
Planilha criarPlanilha(int ano);

// escolhe os filtros, chama o filtrar registro e retorna o vetor dinamico
Registro *filtrarPlanilhaMensal(Planilha *p, int *mes, int *filtroTipoTransacao, int *filtroCategoria, int *filtroMetodoPagamento, float *filtroValorMinimo, Registro *resultados, int *qtdTotal);

#endif
