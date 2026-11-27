#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 40
#define TAM_RESUMO 160
#define FORMAS_PAGAMENTO 5

// estrutura para controlar a data de entrada/saida de dinheiro.
typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

// estrutura para controlar as categorias de entrada/saida
typedef struct {
    int isEntrada; // 0 - saída | 1 - entrada
    char nome[TAM_NOME]; // nome da categoria
} Categoria;

// estrutura para controlar os tipos de pagamento de entrada/saida
typedef struct {
    int isEntrada; // 0 - saida | 1 - entrada
    char nome[TAM_NOME]; // nome do tipo de pagamento
} TipoPagamento;

// estrutura pra registrar a entrada/saída de dinheiro.
typedef struct {
    int isEntrada; // 0 - registro de saída | 1 - registro de entrada
    Data data; // data que foi feito o registro
    char nome[TAM_NOME]; // nome do ganho/gasto que foi realizado
    char resumo[TAM_RESUMO]; // resume o local e o contexto do ganho/gasto
    int categoria; // inteiro que aponta a posição da categoria no vetor
    int tipoPagamento; // inteiro que aponta o tipo de pagamento no vetor
    float valor;
} Registro;

// cria um nó com o registro e a informação para o próximo nó
typedef struct No{
    Registro info;
    struct No *prox;
} No;

// cria uma lista que guarda o endereço do primeiro no e o tamanho da lista
typedef struct {
    No *inicio;
    int tam;
} Lista;

// incializa a lista com uns valores padrões
void inicializarListaComValoresPadroes(Lista *l, const Registro *registros, const int qtd);
// Compara duas datas e questiona se novo tem data menor do que aux
int isDataMenor(No *aux, No *novo);
// Insere um nó no ordenado por data
int inserirOrdenadoPorData(Lista *l, const Registro *r);
// Deixa o texto de nome e resumo mais compacto
void imprimirTextoLimpo(const char *texto, int limite);
// Lista os registros na tela (com execeção do resumo)
void listarRegistro(const Lista *l, const Categoria *c, const TipoPagamento *tp);
// Libera a memória da lista
void liberarMemoria(Lista *l);

int main(void) {

    Lista financas = {NULL, 0};

    Categoria categorias[] = {
        {0, "Mercado"},
        {0, "Lazer"},
        {1, "Salario"},
    };

    TipoPagamento tiposPagamentos[] = {
        {0, "Dinheiro"},
        {0, "Debito"},
        {1, "Conta corrente"},
        {0, "PIX"}
    };

    Data datas[] = {
        {20, 11, 2026},
        {2, 11, 2026},
        {26, 10, 2026},
        {27, 12, 25},
        {24, 7, 2026}
    };

    Registro registros[] = {
        {0, datas[0], "Mercado", "Compra meio do mes", 0, 0, 102.87f},
        {0, datas[1], "Cinema", "No shopping, fui assistir matrix", 1, 1, 63.75f},
        {1, datas[2], "Salario", "Salario do inicio do mes", 2, 2, 1500.0f},
        {0, datas[3], "Sorvete", "fui tomar sorvete com minha namorada na praça", 1, 3, 30.67f},
        {1, datas[4], "Vale", "40\% salario no dia 20", 2, 2, 800.0f},
    };

    int qtd = sizeof(registros) / sizeof(registros[0]);
    inicializarListaComValoresPadroes(&financas, registros, qtd);
    listarRegistro(&financas, categorias, tiposPagamentos);

    liberarMemoria(&financas);

    return 0;
}

// coloca alguns valores padrões dentro da lista encadeada (teste)
void inicializarListaComValoresPadroes(Lista *l, const Registro *registros, const int qtd) {
    for (int i = 0; i < qtd; i++)
    {
        int ok = inserirOrdenadoPorData(l, &registros[i]);
        if(ok) {
            printf("Registros efetuado com sucesso!\n");
        } else {
            printf("Erro: não foi possível adicionar o novo refgistro!\n");
        }
    }
}

// Compara duas datas e questiona se novo tem data menor do que aux
int isDataMenor(No *aux, No *novo) {
    int dataAux = aux->info.data.ano * 10000 + aux->info.data.mes * 100 + aux->info.data.dia;
    int dataNovo = novo->info.data.ano * 10000 + novo->info.data.mes * 100 + novo->info.data.dia;
    
    return dataAux > dataNovo;
}

// Insere um nó ordenado por data:
int inserirOrdenadoPorData(Lista *l, const Registro *r) {
    No *novo = (No *) malloc(sizeof(No));
    int ok = 0;
    if(novo != NULL) {
        novo->info = *r;
        novo->prox = NULL;
        
        if(l->inicio == NULL || isDataMenor(l->inicio, novo)) {
            novo->prox = l->inicio;
            l->inicio = novo;
        } else {
            No *aux = l->inicio;
        
            while(aux->prox != NULL && !isDataMenor(aux->prox, novo)) {
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }

        l->tam = l->tam + 1;
        ok = 1;
    }

    return ok;
}

void imprimirTextoLimpo(const char *texto, int larguraTotal) {
    int tam = strlen(texto);

    // Se já cabe inteiro, imprime normal
    if (tam <= larguraTotal) {
        printf("%-*s", larguraTotal, texto);
    } else {
        // Procura o último espaço em branco antes da larguraTotal
        int corte = larguraTotal - 3; // Reserva 3 espaços para o "..."
        while (corte > 0 && texto[corte] != ' ') {
            corte--;
        }

        // Se for uma palavra gigante sem espaços, corta no limite mesmo
        if (corte == 0) {
            corte = larguraTotal - 3;
        }

        // Imprime o texto cortado com "..."
        printf("%.*s...", corte, texto);

        // Calcula quantos espaços faltam para completar "larguraTotal"
        int usados = corte + 3;
        int espacosFaltando = larguraTotal - usados;

        if(espacosFaltando > 0) {
            // Completa com espaços em branco à direita
            printf("%*s", espacosFaltando, "");
        }
    }
}

void listarRegistro(const Lista *l, const Categoria *c, const TipoPagamento *tp) {
    No *p = l->inicio;
    char tipoRegistro[][8] = {"SAIDA", "ENTRADA"};

    printf("\n=================================== LISTA DOS REGISTROS FINANCEIROS ===================================\n");
    printf("-------------------------------------------------------------------------------------------------------\n");
    printf("%*s%-5s | %*s%4s%*s | %*s%4s%*s | %*s%6s%*s | %*s%s%*s | %*s%s%*s | %*s%s\n",
        2, "",
        "TIPO",
        3, "",
        "DATA",
        3, "",
        3, "",
        "NOME",
        3, "",
        4, "",
        "RESUMO",
        5, "",
        3, "",
        "CATEGORIA",
        3, "",
        3, "",
        "PAGAMENTO",
        3, "",
        3, "",
        "VALOR"
    );
    printf("-------------------------------------------------------------------------------------------------------\n");

    while(p != NULL) {
        printf("%-7s | %02d/%02d/%04d | ", 
            tipoRegistro[p->info.isEntrada],
            p->info.data.dia,
            p->info.data.mes,
            p->info.data.ano
        );

        imprimirTextoLimpo(p->info.nome, 10);
        printf(" | ");
        imprimirTextoLimpo(p->info.resumo, 15);
        printf(" | ");
        imprimirTextoLimpo(c[p->info.categoria].nome, 15);
        printf(" | ");
        imprimirTextoLimpo(tp[p->info.tipoPagamento].nome, 15);
        printf(" | ");

        printf("%*sR$%5.2f\n", 2, "", p->info.valor);
        p = p->prox;
    }
    printf("-------------------------------------------------------------------------------------------------------\n");
}

void liberarMemoria(Lista *l) {
    No *p = l->inicio;
    while(p != NULL) {
        No *prox = p->prox;
        free(p);
        p = prox;
    }
    l->inicio = NULL;
    l->tam = 0;
}
