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

// filtra os registros em um vetor dinamico e retorna eles
Registro *filtrarRegistroMensal(Lista *l, int filtroTipoTransacao, int filtroCategoria, int filtroMetodoPagamento, float filtroValorMinimo, Registro *resultados, int *qtdTotal) {
    if (l == NULL || l->inicio == NULL) {
        return resultados;
    }

    int erro = 0;
    No *p;
    for (int i = 0; i < QTD_TIPOS_TRANSACOES; i++) {
        if (filtroTipoTransacao == 0 || filtroTipoTransacao == i + 1) {
            p = l->inicio;
            while (p != NULL) {
                if (i == p->info.tipoTransacao - 1) {
                    if (filtroCategoria == 0 || filtroCategoria == p->info.categoria) {
                        if (filtroMetodoPagamento == 0 || filtroMetodoPagamento == p->info.metodoPagamento) {
                            if (filtroValorMinimo <= p->info.valor) {
                                Registro *temp = realloc(resultados, (*qtdTotal + 1) * sizeof(Registro));
                                if (temp == NULL) {
                                    free(resultados);
                                    *qtdTotal = 0;
                                    erro = 1;
                                    i = QTD_TIPOS_TRANSACOES;
                                    p = NULL;
                                } else {
                                    resultados = temp;
                                    resultados[*qtdTotal] = p->info;
                                    (*qtdTotal)++;
                                }
                            }
                        }
                    }
                }
                p = p->prox;
            }
        }
    }
    if(erro) {
        return NULL;
    }
    return resultados;
}

// Função recursiva que libera a memória de trás para frente 
void liberarNosRecursivo(No *atual) {
    if (atual == NULL) {
        return; 
    }

    liberarNosRecursivo(atual->prox); 
    free(atual);              
}

// libera a memória chamando uma recursiva
void liberarLista(Lista *l) {
    if (l == NULL) {
        return;
    }

    liberarNosRecursivo(l->inicio);

    l->inicio = NULL;
    l->tam = 0; 
}

