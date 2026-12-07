#ifndef PLANILHA_H
#define PLANILHA_H

#include "lista.h"

// cria a estrutura para a planilha do ano
typedef struct 
{
    int ano;
    Lista planilhasAnuais[12];
} Planilha;


#endif
