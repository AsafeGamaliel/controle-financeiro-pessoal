// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef NO_PLANILHA_H
#define NO_PLANILHA_H

#include "planilha.h"


typedef struct NoPlanilha {
    Planilha info;
    struct NoPlanilha *prox;
} NoPlanilha;


#endif