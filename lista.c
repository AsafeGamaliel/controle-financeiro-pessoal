// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "lista.h"

// adiciona registro
void adicionarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos) {
    Registro r = criarRegistro(categorias, tiposPagamentos, qtdCategorias, qtdTiposPagamentos);
    int ok = inserirOrdenadoPorData(l, &r);

    if(ok) {
        printf("\nRegistrada com sucesso.\n");
        imprimirRegistro(r, categorias, tiposPagamentos);
    } else {
        printf("\nNão foi possivel registrar a entrada.\n");
    }
}

// Insere um nó ordenado por data:
int inserirOrdenadoPorData(Lista *l, const Registro *r) {
    No *novo = (No *) malloc(sizeof(No));
    int ok = 0;
    if(novo != NULL) {
        novo->info = *r;
        novo->prox = NULL;
        
        if(l->inicio == NULL || isDataNovaMenor(l->inicio->info.data, novo->info.data)) {
            novo->prox = l->inicio;
            l->inicio = novo;
            l->inicio->info.posicao = 1;
        } else {
            No *aux = l->inicio;
        
            while(aux->prox != NULL && !isDataNovaMenor(aux->prox->info.data, novo->info.data)) {
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }

        // Atualiza a posição de todos os nós da lista
        No *atual = l->inicio;
        int pos = 1; 
        while (atual != NULL) {
            atual->info.posicao = pos;
            pos++;
            atual = atual->prox;
        }

        ok = 1;
        l->tam = l->tam + 1;
    }

    return ok;
}

// Buscar registro por nome
No *buscarPorNome(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    No *p = l->inicio;
    No *achou = NULL;
    char nome[TAM_NOME];

    printf("\nDigite o nome do registro que deseja buscar: ");
    lerStringMinuscula(nome, TAM_NOME);

    while(p != NULL && achou == NULL) {
        if(strcmp(p->info.nome, nome) == 0 || strstr(p->info.nome, nome) != NULL) {
            achou = p;
        }
        p = p->prox;
    }

    if(achou != NULL) {
        imprimirRegistro(achou->info, categorias, tiposPagamentos);
    } else {
        printf("\nNão existe nenhum registro com o nome %s em sua lista.\n", nome);
    }

    return achou;
}

// Buscar registro por posicao
No *buscarPorPosicao(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    int posicao = validarNumeroInteiroNoIntervalo("\nDigite a posição buscada: ", 1, l->tam, 0, NULL);

    No *p = l->inicio;
    No *achou = NULL;

    while(p != NULL && achou == NULL) {
        if(p->info.posicao == posicao) {
            achou = p;
        }
        p = p->prox;
    }

    if(achou != NULL) {
        imprimirRegistro(achou->info, categorias, tiposPagamentos);
    } else {
        printf("\nNão existe a posição %d na lista.\n", posicao);
    }

    return achou;
}

// Alterar registro por nome ou posicao
void alterarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos) {
    No *p;
    int opcaoBusca = validarNumeroInteiroNoIntervalo("\nDeseja alterar o registro por [1 - NOME | 2 - POSICAO]: ", 1, 2, 0, NULL);

    if(opcaoBusca == 1) {
        p = buscarPorNome(l, categorias, tiposPagamentos);
    } else {
        p = buscarPorPosicao(l, categorias, tiposPagamentos);
    }

    if(p == NULL) {
        printf("\nPosicao invalida");
        return;
    }

    printf("\n========== ALTERANDO REGISTRO ==========\n\n");
    p->info.data = criarData(); 

    char nome[TAM_NOME];
    printf("Digite o nome do registro: ");
    lerStringMinuscula(nome, TAM_NOME);
    strcpy(p->info.nome, nome);

    char resumo[TAM_RESUMO];
    printf("Digite o resumo do registro: ");
    lerStringMinuscula(resumo, TAM_RESUMO);
    strcpy(p->info.resumo, resumo);

    p->info.categoria = validarNumeroInteiroNoIntervalo("Categoria", 1, qtdCategorias, 2, categorias);
    p->info.tipoPagamento = validarNumeroInteiroNoIntervalo("Formas de pagamento", 1, qtdTiposPagamentos, 2, tiposPagamentos);
    p->info.valor = validarNumeroFloat("Digite o valor do registro: R$");

    // imprimirRegistro(p->info, categorias, tiposPagamentos);

    Registro registroAtualizado = p->info;
    removerRegistroPorPosicao(l, p->info.posicao);
    inserirOrdenadoPorData(l, &registroAtualizado);
}

// decide se vai remover por nome ou posicao
void removerRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    int opcaoBusca = validarNumeroInteiroNoIntervalo("Deseja remover o registro por [1 - NOME | 2 - POSICAO]: ", 1, 2, 0, NULL);

    if(opcaoBusca == 1) {
        removerRegistroPorNome(l, categorias, tiposPagamentos);
    } else {
        int posicao = validarNumeroInteiroNoIntervalo("Digite a posição para remover: ", 1, l->tam, 0, NULL);
        removerRegistroPorPosicao(l, posicao);
    }

}

// Remover registro por nome
void removerRegistroPorNome(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    No *p = buscarPorNome(l, categorias, tiposPagamentos);

    if(p == NULL) {
        printf("\nPosicao invalida");
        return;
    }

    removerRegistroPorPosicao(l, p->info.posicao);
}

// remove registro por posicao
void removerRegistroPorPosicao(Lista *l, int posicao) {
    int pos = 0;

    No *ant = NULL;
    No *p = l->inicio;

    while(p != NULL && posicao != pos + 1) {
        ant = p;
        p = p->prox;
        pos++;
    }

    if(p != NULL) {
        if(ant == NULL) {
            l->inicio = p->prox;
        } else {
            ant->prox = p->prox;
        }
        free(p);
        l->tam = l->tam - 1;
    }
}

// lista todos os registros em ordem de insersão
void listarRegistro(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    No *p = l->inicio;
    int posicao = 0;

    printf("\n=================================================== LISTA DOS REGISTROS FINANCEIROS ===================================================\n");
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("%*s%7s%*s | %*s%4s%*s | %*s%4s%*s | %*s%6s%*s | %*s%s%*s | %*s%s%*s | %*s%s\n",
        2, "",
        "POSICAO",
        2, "",
        3, "",
        "DATA",
        3, "",
        7, "",
        "NOME",
        7, "",
        10, "",
        "RESUMO",
        10, "",
        6, "",
        "CATEGORIA",
        5, "",
        5, "",
        "PAGAMENTO",
        6, "",
        3, "",
        "VALOR"
    );
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");

    while(p != NULL) {
        printf("%*s%03d%*s | %02d/%02d/%04d | ", 
            4, "",
            posicao + 1,
            4, "",
            p->info.data.dia,
            p->info.data.mes,
            p->info.data.ano
        );

        imprimirTextoLimpo(p->info.nome, 18);
        printf(" | ");
        imprimirTextoLimpo(p->info.resumo, 26);
        printf(" | ");
        imprimirTextoLimpo(categorias[p->info.categoria - 1], 20);
        printf(" | ");
        imprimirTextoLimpo(tiposPagamentos[p->info.tipoPagamento - 1], 20);
        printf(" | ");

        printf("%*sR$%6.2f\n", 2, "", p->info.valor);
        p = p->prox;
        posicao++;
    }
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");
}

// Cria um vetor float (zerado) para registrar o total de cada categorias
// percorre a lista encadeada somando o valor do registro a cada categoria
void relatorioPorCategoria(const Lista *l, const char categorias[][TAM_NOME], int qtdCategorias) {

    float totais[qtdCategorias];
    for (int i = 0; i < qtdCategorias; i++) {
        totais[i] = 0.0f;
    }

    No *p = l->inicio;
    while (p != NULL) {
        int idx = p->info.categoria - 1; 
        if (idx >= 0 && idx < qtdCategorias) {
            totais[idx] += p->info.valor;
        }
        p = p->prox;
    }

    printf("\n=== RELATORIO POR CATEGORIA ===\n");
    for (int i = 0; i < qtdCategorias; i++) {
        printf("%-20s : R$ %8.2f\n", categorias[i], totais[i]);
    }
}

// Cria uma matriz onde as linhas sao categorias e colunas sao os meses (zerados)
// Vai somando os valores de categoria por mes
void relatorioCategoriaPorMes(const Lista *l, const char categorias[][TAM_NOME], int qtdCategorias) {
    int ano = validarNumeroInteiroNoIntervalo("Digite o ano do registro [2020-2030]: ", 2020, 2030, 0, NULL);

    float matriz[qtdCategorias][12];
    float totalMes[12] = {0.0f};
    float totalGeral = 0.0f;

    for (int i = 0; i < qtdCategorias; i++) {
        for (int m = 0; m < 12; m++) {
            matriz[i][m] = 0.0f;
        }
    }

    No *p = l->inicio;
    while (p != NULL) {
        if (p->info.data.ano == ano) {
            int lin = p->info.categoria - 1;
            int col = p->info.data.mes - 1;
            if (lin >= 0 && lin < qtdCategorias && col >= 0 && col < 12) {
                matriz[lin][col] += p->info.valor;
            }
        }
        p = p->prox;
    }

    printf("\n=== RELATORIO CATEGORIA x MES (%d) ===\n", ano);
    printf("%-16s |", "CATEGORIA");
    for (int m = 1; m <= 12; m++) {
        printf("  Mes %02d  |", m);
    }
    printf("   TOTAL   |\n");

    for (int i = 0; i < qtdCategorias; i++) {
        float totalCategoria = 0.0f;
        printf("%-16s |", categorias[i]);
        
        for (int m = 0; m < 12; m++) {
            printf(" %8.2f |", matriz[i][m]);
            totalCategoria += matriz[i][m];
            totalMes[m] += matriz[i][m];
        }
        
        printf(" %9.2f |\n", totalCategoria);
        totalGeral += totalCategoria;
    }

    printf("%-16s |", "TOTAL");
    for (int m = 0; m < 12; m++) {
        printf(" %8.2f |", totalMes[m]);
    }
    printf(" %9.2f |\n", totalGeral);
}

// vai pegar os valores na main: maior, menor, media, calcula e modificar eles direto da função
int calcularEstatisticas(const Lista *l, float *maior, float *menor, float *media) {
    if (l == NULL || l->inicio == NULL) {
        *maior = 0.0f;
        *menor = 0.0f;
        *media = 0.0f;
        return 0;
    }

    No *p = l->inicio;
    
    *maior = p->info.valor;
    *menor = p->info.valor;
    
    float soma = 0.0f;
    int qtd = 0;

    while (p != NULL) {
        if (p->info.valor > *maior) {
            *maior = p->info.valor;
        }
        if (p->info.valor < *menor) {
            *menor = p->info.valor;
        }
        soma += p->info.valor;
        qtd++;
        p = p->prox;
    }

    if(qtd != 0) {
        *media = soma / qtd;
    }
    return 1; // Retorna 1 (verdadeiro) indicando sucesso
}

// Retorna um vetor dinâmico alocado com malloc e salva o tamanho encontrado em *qtdEncontrados
Registro *filtrarPorValorMinimo(const Lista *l, float valorMinimo, int *qtdEncontrados) {
    *qtdEncontrados = 0;

    No *p = l->inicio;
    while (p != NULL) {
        if (p->info.valor >= valorMinimo) {
            (*qtdEncontrados)++;
        }
        p = p->prox;
    }

    if (*qtdEncontrados == 0) {
        return NULL;
    }

    Registro *vetorFiltrado = (Registro *) malloc((*qtdEncontrados) * sizeof(Registro));
    if (vetorFiltrado == NULL) {
        printf("\nErro de alocacao de memoria!\n");
        *qtdEncontrados = 0;
        return NULL;
    }

    p = l->inicio;
    int idx = 0;
    while (p != NULL) {
        if (p->info.valor >= valorMinimo) {
            vetorFiltrado[idx] = p->info;
            idx++;
        }
        p = p->prox;
    }

    return vetorFiltrado;
}

// chama a funcao de criar uma lista dinamica, e imprime ela.
void listarPorValorMinimo (const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    float min = validarNumeroFloat("Digite o valor minimo para filtrar: R$");
    int qtdFiltrados = 0;

    Registro *resultados = filtrarPorValorMinimo(l, min, &qtdFiltrados);

    if (resultados == NULL) {
        printf("\nNenhum registro encontrado com valor >= R$%.2f.\n", min);
    } else {
        printf("\nForam encontrados %d registros:\n", qtdFiltrados);
        for (int i = 0; i < qtdFiltrados; i++) {
            imprimirRegistro(resultados[i], categorias, tiposPagamentos);
        }

        free(resultados);
        resultados = NULL;
    }
}

// Função recursiva para liberar a memoria
void liberarNosRecursivo(No *p) {
    if (p == NULL) {
        return;
    }

    liberarNosRecursivo(p->prox);
    free(p);
}

//  libera a Lista
void destruirLista(Lista *l) {
    if (l != NULL) {
        liberarNosRecursivo(l->inicio);
        l->inicio = NULL;
        l->tam = 0;
    }
}
