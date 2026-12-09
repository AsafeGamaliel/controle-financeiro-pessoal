// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "registro.h"

// Valida os dados, cria um registro e o retorna
Registro criarRegistro() {
    Registro r;
    
    printf("\n-----------------------------------------\n");
    printf("\n========= CRIANDO NOVO REGISTRO =========\n");

    // tipo de transação do registro
    char *mensagemTipoTransacao = criarMensagemMenu("\n========= MENU DE CATEGORIAS =========", TIPOS_TRANSACOES, QTD_TIPOS_TRANSACOES);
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
    char *mensagemCategoria = criarMensagemMenu("\n======== MENU CATEGORIAS ========", CATEGORIAS, QTD_CATEGORIAS);
    do {
        r.categoria = repetirAteDigitarNumeroInteiro(mensagemCategoria);
        
        if(r.categoria < 1 || r.categoria > QTD_CATEGORIAS) {
            printf("\nOpção de categoria não existe! Digite novamente!\n");
        }
    } while(r.categoria < 1 || r.categoria > QTD_CATEGORIAS);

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

// Imprimir registro expandido, cada dado numa linha
void imprimirRegistroExpandido(const Registro r) {
    printf("\n-----------------------------------------\n");
    printf("\nTipo transação: %s\nData: %02d/%02d/%04d\nNome: %s\nDescrição: %s\nCategoria: %s\nMétodo de pagamento: %s\nValor: R$%.2f\n", TIPOS_TRANSACOES[r.tipoTransacao - 1], r.data.dia, r.data.mes, r.data.ano, r.nome, r.descricao, CATEGORIAS[r.categoria - 1], METODOS_PAGAMENTOS[r.metodoPagamento - 1], r.valor);
    printf("\n-----------------------------------------\n");
}

// Imprimir o registro em uma linha, feito para listas
void imprimirRegistroLinha(const Registro r, int posicao) {
    printf("%*s%03d%*s", 3, "", posicao, 2, "");
    printf(" | ");
    imprimirTextoLimpo(TIPOS_TRANSACOES[r.tipoTransacao - 1], 17);
    printf(" | ");
    printf("%02d/%02d/%04d", r.data.dia, r.data.mes, r.data.ano);
    printf(" | ");
    imprimirTextoLimpo(r.nome, 18);
    printf(" | ");
    imprimirTextoLimpo(r.descricao, 23);
    printf(" | ");
    imprimirTextoLimpo(CATEGORIAS[r.categoria - 1], 20);
    printf(" | ");
    imprimirTextoLimpo(METODOS_PAGAMENTOS[r.metodoPagamento - 1], 20);
    printf(" | ");
    printf("%*sR$%6.2f\n", 2, "", r.valor);
}
