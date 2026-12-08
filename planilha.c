#include "planilha.h"

// cria uma planilha e inicializar os meses
Planilha criarPlanilha(int ano) {
    Planilha anual; 

    anual.ano = ano;

    for(int i = 0; i < 12; i++) {
        anual.meses[i].inicio = NULL;
        anual.meses[i].tam = 0;
        anual.meses[i].mes = i + 1;
        anual.meses[i].ano = ano;
    }

    return anual;
}
