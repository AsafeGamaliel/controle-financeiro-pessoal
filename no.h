// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef NO_H
#define NO_H

#include "registro.h"

// cria um nó com o registro e a informação para o próximo nó
typedef struct No {
    Registro info;
    struct No *prox;
} No;

#endif