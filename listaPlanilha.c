#include "listaPlanilha.h"

// inicializa a planilha com variaveis pré criadas
void inicializarPlanilha(ListaPlanilhas *lp, Registro r) {
    NoPlanilha *planilha = buscarPlanilha(lp, r.data.ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, r.data.ano);
        planilha = buscarPlanilha(lp, r.data.ano);
    }

    Lista mensal = planilha->info.planilhasAnuais[r.data.mes];

    int ok = inserirOrdenadoPorData(&mensal, &r);

    if(ok) {
        printf("\nRegistrada com sucesso.\n");
    } else {
        printf("\nNão foi possivel registrar.\n");
    }
}

// retorna a planilha anual
NoPlanilha *buscarPlanilha(ListaPlanilhas *lp, int ano) {
    NoPlanilha *pp = lp->inicio;
    NoPlanilha *achou = NULL;

    while(pp != NULL && achou == NULL) {
        if(pp->info.ano == ano) {
            achou = pp;
        }
        pp = pp->prox;
    }

    return achou;
}

// adiciona planilha
void adicionarPlanilha(ListaPlanilhas *lp, int ano) {
    Planilha anual = criarPlanilha(ano);
    int ok = inserirPlanilhaOrdenadaPorAno(lp, &anual);

    if(ok) {
        printf("\nPlanilha anual adicionada com sucesso!\n");
    } else {
        printf("\nNão foi possível adicionar a planilha anual!\n");
    }
}

// insere planilha em ordenado por ano
int inserirPlanilhaOrdenadaPorAno(ListaPlanilhas *lp, const Planilha *anual) {
    NoPlanilha *novaPlanilha = (NoPlanilha *) malloc(sizeof(NoPlanilha));
    int ok = 0;

    if(novaPlanilha != NULL) {
        novaPlanilha->info = *anual;
        novaPlanilha->prox = NULL;

        if(lp->inicio == NULL || lp->inicio->info.ano > novaPlanilha->info.ano) {
            novaPlanilha->prox = lp->inicio;
            lp->inicio = novaPlanilha;
        } else {
            NoPlanilha *pp = lp->inicio;

            while(pp->prox != NULL && pp->prox->info.ano < novaPlanilha->info.ano) {
                pp = pp->prox;
            }

            novaPlanilha->prox = pp->prox;
            pp->prox = novaPlanilha;
        }
        ok = 1;
        lp->tam = lp->tam + 1;
    }

    return ok;
}

// cria uma planilha e inicializar os meses
Planilha criarPlanilha(int ano) {
    Planilha anual; 

    anual.ano = ano;

    for(int i = 0; i < 12; i++) {
        anual.planilhasAnuais[i].inicio = NULL;
        anual.planilhasAnuais[i].tam = 0;
    }

    return anual;
}
