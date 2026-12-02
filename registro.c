// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "registro.h"

// Valida os dados, cria um registro e o retorna
Registro criarRegistro(const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos) {
    Registro r;
    int posicao;
    Data data;
    char nome[TAM_NOME];
    char resumo[TAM_RESUMO];
    int categoria;
    int tipoPagamento;
    float valor;

    printf("\n========== CRIANDO NOVO REGISTRO ==========\n\n");

    // inicializado com -1
    posicao = -1;

    // Cria uma data
    data = criarData(); 

    // pega o nome do registro
    printf("\nDigite o nome do registro: ");
    lerStringMinuscula(nome, TAM_NOME);

    // pega o resumo do registro
    printf("\nDigite o resumo do registro: ");
    lerStringMinuscula(resumo, TAM_RESUMO);

    // pega a categoria do registro
    categoria = validarNumeroInteiroNoIntervalo("Categoria", 1, qtdCategorias, 2, categorias);

    // pega o tipo de pagamento do registro
    tipoPagamento = validarNumeroInteiroNoIntervalo("Formas de pagamento", 1, qtdTiposPagamentos, 2, tiposPagamentos);

    // pega o valor do registro
    valor = validarNumeroFloat("Digite o valor do registro: R$");

    r.posicao = posicao;
    r.data.dia = data.dia;
    r.data.mes = data.mes;
    r.data.ano = data.ano;
    strcpy(r.nome, nome);
    strcpy(r.resumo, resumo);
    r.categoria = categoria;
    r.tipoPagamento = tipoPagamento;
    r.valor = valor;

    imprimirRegistro(r, categorias, tiposPagamentos);

    return r;
}

// Imprimir registro 
void imprimirRegistro(const Registro r, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    printf("\n-----------------------------------------\n");
    printf("\nPOSICAO: %d\nDATA: %02d/%02d/%04d\nNOME: %s\nRESUMO: %s\nCATEGORIA: %s\nTIPO DE PAGAMENTO: %s\nVALOR: R$%.2f\n", r.posicao, r.data.dia, r.data.mes, r.data.ano, r.nome, r.resumo, categorias[r.categoria - 1], tiposPagamentos[r.tipoPagamento - 1], r.valor);
    printf("\n-----------------------------------------\n");
}
