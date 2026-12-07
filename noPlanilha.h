#ifndef NO_PLANILHA_H
#define NO_PLANILHA_H

#include "planilha.h"


typedef struct NoPlanilha {
    Planilha info;
    struct NoPlanilha *prox;
} NoPlanilha;


#endif