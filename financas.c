// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "listaPlanilha.h"

int main(void) {
    ListaPlanilhas financas = {NULL, 0};

    carregarDadosDoArquivo(&financas, "registros.txt");

    int opcao;

    do {
        opcao = repetirAteDigitarNumeroInteiro(obterMensagemMenuPrincipal());

        switch (opcao)
        {
            case 1:
                adicionarRegistroNaPlanilha(&financas);
                break;
            case 2:
                listarTodasPlanilhas(&financas);
                break;
            case 3:
                buscarRegistroPorNomeNaPlanilha(&financas);
                break;
            case 4:
                alterarRegistroNaPlanilha(&financas);
                break;
            case 5:
                removerRegistroDaPlanilha(&financas);
                break;
            case 6:
                relatorioPorCategoriaNaPlanilha(&financas);
                break;
            case 7:
                relatorioCategoriaPorMesNaPlanilha(&financas);
                break;
            case 8:
                calcularEstatisticasNaPlanilha(&financas);
                break;
            case 9:
                listarPlanilhaAnualPorFiltro(&financas);
                break;
            case 0:
                printf("\nPrograma finalizado com sucesso!\n\n");
                break;
            default:
                printf("\nNão existe está opção no Menu, digite novamente!\n");
                break;
        }
    } while(opcao != 0);

    salvarDadosNoArquivo(&financas, "registros.txt");

    liberarPlanilha(&financas);

    return 0;
}
