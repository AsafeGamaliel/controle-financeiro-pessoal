// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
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

// escolhe os filtros, chama o filtrar registro e retorna o vetor dinamico
Registro *filtrarPlanilhaMensal(Planilha *p, int *mes, int *filtroTipoTransacao, int *filtroCategoria, int *filtroMetodoPagamento, float *filtroValorMinimo, Registro *resultados, int *qtdTotal) {
    if (*mes == -1) {
        do {
            *mes = repetirAteDigitarNumeroInteiro("\n=== FILTRAR MÊS ===\n\n[0 - SEM FILTRO] Digite o filtro do mês: ");
            if (*mes < 0 || *mes > 12) {
                printf("Não existe mês: %d. Digite novamente o mês!\n", *mes);
            }
        } while (*mes < 0 || *mes > 12);
    }

    if (*filtroTipoTransacao == -1) {
        escolherFiltros(filtroTipoTransacao, filtroCategoria, filtroMetodoPagamento, filtroValorMinimo);
    }

    if (*mes != 0) {
        if (p->meses[*mes - 1].inicio != NULL) {
            resultados = filtrarRegistroMensal(&p->meses[*mes - 1], *filtroTipoTransacao, *filtroCategoria, *filtroMetodoPagamento, *filtroValorMinimo, resultados, qtdTotal);
        } else {
            printf("\nNão existe nenhum registro no %d mês de %d.\n", *mes, p->ano);
        }
    } else {
        int qtdAntes = *qtdTotal;
        for (int i = 0; i < 12; i++) {
            if (p->meses[i].inicio != NULL) {
                resultados = filtrarRegistroMensal(&p->meses[i], *filtroTipoTransacao, *filtroCategoria, *filtroMetodoPagamento, *filtroValorMinimo, resultados, qtdTotal);
            }
        }

        if (*qtdTotal == qtdAntes) {
            printf("\nNão existe nenhum mês com registro em %d.\n", p->ano);
        }
    }

    return resultados;
}
