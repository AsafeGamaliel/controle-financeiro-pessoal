// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "registro.h"

// Valida os dados, cria um registro e o retorna
Registro criarRegistro() {
    Registro r;
    
    printf("\n========== CRIANDO NOVO REGISTRO ==========\n\n");

    // tipo de transação do registro
    char *mensagemTipoTransacao = criarMensagemMenu("\n====== MENU DE CATEGORIAS ======", TIPOS_TRANSACOES, QTD_TIPOS_TRANSACOES);
    do {
        r.tipoTransacao = repetirAteDigitarNumeroInteiro(mensagemTipoTransacao);

        if(r.tipoTransacao < 1 || r.tipoTransacao > QTD_TIPOS_TRANSACOES) {
            printf("\nOpção de tipo de transação não existe! Digite novamente!\n");
        }
    } while(r.tipoTransacao < 1 || r.tipoTransacao > QTD_TIPOS_TRANSACOES);

    // nome do registro
    lerNomeLimpo("\nDigite o nome do registro: ", r.nome, TAM_NOME);

    // descrição do registro
    lerNomeLimpo("\nDigite a descrição do registro: ", r.descricao, TAM_DESCRICAO);

    // categoria do registro
    const char **CATEGORIAS = r.tipoTransacao == 1 ? CATEGORIAS_ENTRADAS : CATEGORIAS_SAIDAS;
    const int QTD_CATEGORIA = r.tipoTransacao == 1 ? QTD_CATEGORIAS_ENTRADAS : QTD_CATEGORIAS_SAIDAS;
    char *mensagemCategoria = criarMensagemMenu("\n======== MENU CATEGORIAS ========", CATEGORIAS, QTD_CATEGORIA);
    do {
        r.categoria = repetirAteDigitarNumeroInteiro(mensagemCategoria);
        
        if(r.categoria < 1 || r.categoria > QTD_CATEGORIA) {
            printf("\nOpção de categoria não existe! Digite novamente!\n");
        }
    } while(r.categoria < 1 || r.categoria > QTD_CATEGORIA);

    // método de pagamento do registro
    char *mensagemMetodoPagamento = criarMensagemMenu("\n======== MENU MÉTODOS DE PAGAMENTO ========", METODOS_PAGAMENTOS, QTD_METODOS_PAGAMENTOS);
    do {
        r.metodoPagamento = repetirAteDigitarNumeroInteiro(mensagemMetodoPagamento);
        
        if(r.metodoPagamento < 1 || r.metodoPagamento > QTD_METODOS_PAGAMENTOS) {
            printf("\nOpção de método de pagamento não existe! Digite novamente!\n");
        }
    } while(r.metodoPagamento < 1 || r.metodoPagamento > QTD_METODOS_PAGAMENTOS);

    // valor do registro
    r.valor = repetirAteDigitarNumeroFloat("Digite o valor do registro: R$");
    if(r.tipoTransacao == 1 && r.valor < 0) {
        r.valor = r.valor * -1;
    } else {
        if(r.valor > 0) {
            r.valor = r.valor * -1;
        }
    }

    if (mensagemTipoTransacao != NULL) {
        free(mensagemTipoTransacao); // libere a memória alocada!
    }

    if (mensagemCategoria != NULL) {
        free(mensagemCategoria); // libere a memória alocada!
    }

    if (mensagemMetodoPagamento != NULL) {
        free(mensagemMetodoPagamento); // libere a memória alocada!
    }

    return r;
}

// Imprimir registro 
void imprimirRegistro(const Registro r) {
    const char **CATEGORIAS = r.tipoTransacao == 1 ? CATEGORIAS_ENTRADAS : CATEGORIAS_SAIDAS;

    printf("\n-----------------------------------------\n");
    printf("\nTIPO DE TRANSAÇÃO: %s\nDATA: %02d/%02d/%04d\nNOME: %s\nDESCRIÇÃO: %s\nCATEGORIA: %s\nMÉTODO DE PAGAMENTO: %s\nVALOR: R$%.2f\n", TIPOS_TRANSACOES[r.tipoTransacao - 1], r.data.dia, r.data.mes, r.data.ano, r.nome, r.descricao, CATEGORIAS[r.categoria - 1], METODOS_PAGAMENTOS[r.metodoPagamento - 1], r.valor);
    printf("\n-----------------------------------------\n");
}
