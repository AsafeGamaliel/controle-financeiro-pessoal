// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "lista.h"

// Insere um nó de registro ordenado por dia
int inserirRegistroOrdenadoPorDia(Lista *lr, const Registro *r) {
    No *novo = (No *) malloc(sizeof(No));
    int ok = 0;
    if(novo != NULL) {
        novo->info = *r;
        novo->prox = NULL;
        
        if(lr->inicio == NULL || lr->inicio->info.data.dia > novo->info.data.dia) {
            novo->prox = lr->inicio;
            lr->inicio = novo;
        } else {
            No *aux = lr->inicio;
        
            while(aux->prox != NULL && aux->prox->info.data.dia <= novo->info.data.dia) {
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }

        ok = 1;
        lr->tam = lr->tam + 1;
    }

    return ok;
}

// adiciona registro a lista do mês
void adicionarRegistro(Lista *lr, Data data) {
    Registro r = criarRegistro();
    r.data = data;
    int ok = inserirRegistroOrdenadoPorDia(lr, &r);

    if(ok) {
        printf("\nRegistrada com sucesso.\n");
        imprimirRegistroExpandido(r);
    } else {
        printf("\nNão foi possivel registrar a entrada.\n");
    }
}

// Listar os registros por filtro:
// (1) tipo de transação
// (2) categorias
// (3) método de pagamento
int listarRegistroMensalPorFiltro(Lista *l, int filtroTipoTransacao, int filtroCategoria, int filtroMetodoPagamento, int filtroValorMinimo) {
    No *p;
    int posicao = 0;
    int encontrouAlgumNoMes = 0;

    for (int i = 0; i < QTD_TIPOS_TRANSACOES; i++)
    {

        if(filtroTipoTransacao == 0 || filtroTipoTransacao == i + 1) {
            p = l->inicio;
            while(p != NULL) {
                if(i == p->info.tipoTransacao - 1) {
                    if(filtroCategoria == 0 || filtroCategoria == p->info.categoria) {
                        if(filtroMetodoPagamento == 0 || filtroMetodoPagamento == p->info.metodoPagamento) {
                            if(filtroValorMinimo <= p->info.valor) {
                                if(encontrouAlgumNoMes == 0) {
                                    printf("\n---------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                                    printf("=================================================== PLANILHA FINANCEIRA: %02d/%04d ===================================================", l->mes, l->ano);
                                    printf("\n---------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                                }

                                if(posicao == 0) {
                                    exibirCamposListaMensal();
                                }
                                posicao++;
                                encontrouAlgumNoMes = 1;
                                imprimirRegistroLinha(p->info, posicao);
                            }
                        }
                    }
                }
                p = p->prox;
            }
        }

        posicao = 0;
    }

    return encontrouAlgumNoMes;
}

//  libera a Lista
void liberarLista(Lista *l) {
    if (l == NULL) {
        return;
    }

    No *atual = l->inicio;
    while (atual != NULL) {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }

    l->inicio = NULL;
    l->tam = 0;
}
