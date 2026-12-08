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


#endif
