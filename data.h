// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef DATA_H
#define DATA_H

#include "geral.h"

// estrutura para criar datas
typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

// Valida os dados, cria uma data e a retorna
Data criarData();

// Validar ano bissexto
int isAnoBissexto(int ano);

// Validar dia e retornar ele (dias no mês e ano bissexto para fevereiro)
int validarDia(int dia, int mes, int ano);

// Compara se a data nova veio antes que a anterior
int isDataNovaMenor(Data dataAnterior, Data dataNova);

#endif