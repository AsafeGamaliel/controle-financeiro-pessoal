#include "listaPlanilha.h"

// cria uma planilha e inicializar os meses
Planilha criarPlanilha(int ano) {
    Planilha anual; 

    anual.ano = ano;

    for(int i = 0; i < 12; i++) {
        anual.meses[i].inicio = NULL;
        anual.meses[i].tam = 0;
    }

    return anual;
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

// inicializa a planilha com variaveis pré criadas
void inicializarPlanilha(ListaPlanilhas *lp, Registro r) {
    NoPlanilha *planilha = buscarPlanilha(lp, r.data.ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, r.data.ano);
        planilha = buscarPlanilha(lp, r.data.ano);
    }

    Lista mensal = planilha->info.meses[r.data.mes];

    int ok = inserirOrdenadoPorData(&mensal, &r);
    if(ok) {
        printf("\nRegistrada com sucesso.\n");
    } else {
        printf("\nNão foi possivel registrar.\n");
    }

    const char categoriasEntradas[][TAM_NOME] = CATEGORIAS_ENTRADAS;
    const char tiposPagamentos[][TAM_NOME] = TIPOS_PAGAMENTOS;

    listarRegistro(&mensal, categoriasEntradas, tiposPagamentos);
}

// adicionar registro na planilha
void adicionarRegistroNaPlanilha(ListaPlanilhas *lp) {
    int ano = repetirAteDigitarNumeroInteiro("Digite o ano: ");
    NoPlanilha *planilha = buscarPlanilha(lp, ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, ano);
        planilha = buscarPlanilha(lp, ano);
    }

    int mes;
    do {
        mes = repetirAteDigitarNumeroInteiro("Digite o mês: ");
        if(mes < 1 || mes > 12) {
            printf("Não existe mês: %d. Digite novamente o mês!\n");
        }
    } while(mes < 1 || mes > 12);

    Lista mensal = planilha->info.meses[mes];

    adicionarRegistro(&mensal);

    // int ok = inserirOrdenadoPorData(&mensal, &r);
    // if(ok) {
    //     printf("\nRegistrada com sucesso.\n");
    // } else {
    //     printf("\nNão foi possivel registrar.\n");
    // }

    // const char categoriasEntradas[][TAM_NOME] = CATEGORIAS_ENTRADAS;
    // const char tiposPagamentos[][TAM_NOME] = TIPOS_PAGAMENTOS;

    // listarRegistro(&mensal, categoriasEntradas, tiposPagamentos);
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
