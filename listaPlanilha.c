#include "listaPlanilha.h"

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

            while(pp->prox != NULL && pp->prox->info.ano <= novaPlanilha->info.ano) {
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

// retorna a planilha anual
NoPlanilha *buscarPlanilhaPorAno(ListaPlanilhas *lp, int ano) {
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

// inicializa a planilha com variaveis pré criadas
void inicializarPlanilha(ListaPlanilhas *lp, Registro r) {
    NoPlanilha *planilha = buscarPlanilhaPorAno(lp, r.data.ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, r.data.ano);
        planilha = buscarPlanilhaPorAno(lp, r.data.ano);
    }

    Lista mensal = planilha->info.meses[r.data.mes];

    int ok = inserirRegistroOrdenadoPorDia(&mensal, &r);
    if(ok) {
        printf("\nRegistrada com sucesso.\n");
    } else {
        printf("\nNão foi possivel registrar.\n");
    }
}

// adicionar registro na planilha
void adicionarRegistroNaPlanilha(ListaPlanilhas *lp) {
    int ano;
    do {
        ano = repetirAteDigitarNumeroInteiro("Digite o ano: ");

        if(ano < 1) {
            printf("\nAno não pode ser 0 ou negativo! Digite novamente o ano!\n");
        }
    } while(ano < 1);

    NoPlanilha *planilha = buscarPlanilhaPorAno(lp, ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, ano);
        planilha = buscarPlanilhaPorAno(lp, ano);
    }

    int mes;
    do {
        mes = repetirAteDigitarNumeroInteiro("Digite o mês: ");
        if(mes < 1 || mes > 12) {
            printf("Não existe mês: %d. Digite novamente o mês!\n", mes);
        }
    } while(mes < 1 || mes > 12);

    Lista mensal = planilha->info.meses[mes - 1];

    int dia;
    do {
        dia = repetirAteDigitarNumeroInteiro("Digite o dia: ");
        dia = validarDia(dia, mes, ano);

        if(dia == -1) {
            printf("\nDia fora dos dias possiveis do %d mês. Digite um dia que exista no mês.\n", mes);
        }
    } while(dia == -1);

    Data data = {dia, mes, ano};
    adicionarRegistro(&mensal, data);
}


// libera a memória da planilha
void liberarPlanilha(ListaPlanilhas *lp) {
    if(lp == NULL) {
        return;
    }

    NoPlanilha *pp = lp->inicio;

    while(pp != NULL) {    
        for(int i = 0; i < 12; i++) {
            liberarLista(&pp->info.meses[i]);
        }

        NoPlanilha *prox = pp->prox;
        free(pp);
        pp = prox;
    }

    lp->inicio = NULL;
    lp->tam = 0;
}
