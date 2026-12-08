// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "listaPlanilha.h"

int main(void) {
    ListaPlanilhas financas = {NULL, 0};

    Registro registrosInicial[] = {
        {1, {1, 1, 2026}, "produto 1", "descrição produto 1", 1, 1, 1.1},
        {2, {2, 1, 2026}, "produto 2", "descrição produto 2", 1, 1, 1.2},
        {3, {3, 1, 2026}, "produto 3", "descrição produto 3", 1, 1, 1.3},
    };

    // TODO: precisa validar entradas, se algo estiver errado, pedir para concertar ou simplesmente pular
    // TODO: pensei em algo, vai ser na leitura e conversão para variaveis de entrada que eu vou validar os valores
    for(int i = 0; i < 3; i++) {
        inicializarPlanilha(&financas, registrosInicial[i]);
    }

    int opcao;
    // int ok;
    // float maior, menor, media;

    do {
        opcao = repetirAteDigitarNumeroInteiro(obterMensagemMenuPrincipal());

        switch (opcao)
        {
            case 1:
                adicionarRegistroNaPlanilha(&financas);
                break;
            case 2:
                // listarRegistro(l, categorias, tiposPagamentos);
                break;
            case 3:
                // buscarPorNome(l, categorias, tiposPagamentos);
                break;
            case 4:
                // buscarPorPosicao(l, categorias, tiposPagamentos);
                break;
            case 5:
                // if (entradas.tam == 0) {
                //     printf("\nA lista de entradas esta vazia!\n");
                // } else {
                //     alterarRegistro(l, categorias, tiposPagamentos, qtdCategoria, QTD_TIPOS_PAGAMENTOS);
                // }
                break;
            case 6:
                // if (entradas.tam == 0) {
                //     printf("\nA lista de entradas esta vazia!\n");
                // } else {
                //     removerRegistro(l, categorias, tiposPagamentos);
                // }
                break;
            case 7:
                // relatorioPorCategoria(l, categorias, qtdCategoria);
                break;
            case 8:
                // relatorioCategoriaPorMes(l, categorias, qtdCategoria);
                break;
            case 9:
                // if (calcularEstatisticas(l, &maior, &menor, &media)) {
                //     printf("\n=== ESTATISTICAS ===\n");
                //     printf("Maior valor: R$ %.2f\n", maior);
                //     printf("Menor valor: R$ %.2f\n", menor);
                //     printf("Media:       R$ %.2f\n", media);
                // } else {
                //     printf("\nNao ha registros cadastrados para calcular estatisticas.\n");
                // }
                break;
            case 10:
                // listarPorValorMinimo(l, categorias, tiposPagamentos);
                break;
            case 0:
                // printf("\nPrograma finalizado com sucesso!\n\n");
                break;
            default:
                printf("\nNão existe está opção no Menu, digite novamente!\n");
                break;
        }
    } while(opcao != 0);

    liberarPlanilha(&financas);

    return 0;
}
