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

    // vou ter que mudar tudo kkkk

    for(int i = 0; i < 3; i++) {
        inicializarPlanilha(&financas, registrosInicial[i]);
    }

    Lista entradas = {NULL, 0};
    Lista saidas = {NULL, 0};

    const char categoriasEntradas[][TAM_NOME] = CATEGORIAS_ENTRADAS;
    const char categoriasSaidas[][TAM_NOME] = CATEGORIAS_SAIDAS;
    const char tiposPagamentos[][TAM_NOME] = TIPOS_PAGAMENTOS;

    int opcao;

    Lista *l;
    char categorias[][TAM_NOME] = {};
    int qtdCategoria = 0;

    float maior, menor, media;

    do {
        opcao = validarNumeroInteiroNoIntervalo("\nExibir menu para [1 - ENTRADA | 2 - SAIDA | 0 - SAIR]: ", 0, 2, 0, NULL);
        if(opcao == 1) {
            l = &entradas;
            copiarCategorias(categorias, categoriasEntradas, QTD_CATEGORIAS_ENTRADAS);
            qtdCategoria = QTD_CATEGORIAS_ENTRADAS;
        } else if(opcao == 2) {
            l = &saidas;
            copiarCategorias(categorias, categoriasSaidas, QTD_CATEGORIAS_SAIDAS);
            qtdCategoria = QTD_CATEGORIAS_SAIDAS;
        }
        
        if(opcao != 0) {
            opcao = validarNumeroInteiroNoIntervalo("", 0, 10, 1, NULL);
        }
        
        switch (opcao)
        {
            case 1:
                adicionarRegistro(l, categorias, tiposPagamentos, qtdCategoria, QTD_TIPOS_PAGAMENTOS);
                break;
            case 2:
                listarRegistro(l, categorias, tiposPagamentos);
                break;
            case 3:
                buscarPorNome(l, categorias, tiposPagamentos);
                break;
            case 4:
                buscarPorPosicao(l, categorias, tiposPagamentos);
                break;
            case 5:
                if (entradas.tam == 0) {
                    printf("\nA lista de entradas esta vazia!\n");
                } else {
                    alterarRegistro(l, categorias, tiposPagamentos, qtdCategoria, QTD_TIPOS_PAGAMENTOS);
                }
                break;
            case 6:
                if (entradas.tam == 0) {
                    printf("\nA lista de entradas esta vazia!\n");
                } else {
                    removerRegistro(l, categorias, tiposPagamentos);
                }
                break;
            case 7:
                relatorioPorCategoria(l, categorias, qtdCategoria);
                break;
            case 8:
                relatorioCategoriaPorMes(l, categorias, qtdCategoria);
                break;
            case 9:
                if (calcularEstatisticas(l, &maior, &menor, &media)) {
                    printf("\n=== ESTATISTICAS ===\n");
                    printf("Maior valor: R$ %.2f\n", maior);
                    printf("Menor valor: R$ %.2f\n", menor);
                    printf("Media:       R$ %.2f\n", media);
                } else {
                    printf("\nNao ha registros cadastrados para calcular estatisticas.\n");
                }
                break;
            case 10:
                listarPorValorMinimo(l, categorias, tiposPagamentos);
                break;
            case 0:
                printf("\nPrograma finalizado com sucesso!\n\n");
                break;
            default:
                printf("\n\nALGUMA COISA DEU ERRADO\n\n");
                break;
        }
    } while(opcao != 0);

    destruirLista(&entradas);
    destruirLista(&saidas);

    return 0;
}
