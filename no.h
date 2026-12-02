#ifndef NO_H
#define NO_H

#include "registro.h"

// cria um nó com o registro e a informação para o próximo nó
typedef struct No{
    Registro info;
    struct No *prox;
} No;

#endif