// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "listaPlanilha.h"

// carrega os dados do arquivo dentro da planilha
void carregarDadosDoArquivo(ListaPlanilhas *lp, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("\nAviso: Arquivo '%s' nao encontrado. Iniciando planilha vazia.\n", nomeArquivo);
        return;
    }

    char linha[512];
    Registro r;
    int carregados = 0;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';

        if(linha[0] != '\0') {
            int lidos = sscanf(linha, "%d;%d;%d;%d;%39[^;];%159[^;];%d;%d;%f", &r.tipoTransacao, &r.data.dia, &r.data.mes, &r.data.ano, r.nome, r.descricao, &r.categoria, &r.metodoPagamento, &r.valor);

            if (lidos == 9) {
                inicializarPlanilha(lp, r);
                carregados++;
            }
        }
    }

    fclose(arquivo);
    printf("\n%d registros carregados com sucesso de '%s'!\n", carregados, nomeArquivo);
}

// salva os dados no arquivo
void salvarDadosNoArquivo(const ListaPlanilhas *lp, const char *nomeArquivo) {
    if (lp == NULL) return;

    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("\nErro: Nao foi possivel abrir '%s' para salvar os dados!\n", nomeArquivo);
        return;
    }

    int salvos = 0;
    NoPlanilha *pp = lp->inicio;

    while (pp != NULL) {
        for (int i = 0; i < 12; i++) {
            No *reg = pp->info.meses[i].inicio;
            while (reg != NULL) {
                fprintf(arquivo, "%d;%d;%d;%d;%s;%s;%d;%d;%.2f\n",
                        reg->info.tipoTransacao,
                        reg->info.data.dia,
                        reg->info.data.mes,
                        reg->info.data.ano,
                        reg->info.nome,
                        reg->info.descricao,
                        reg->info.categoria,
                        reg->info.metodoPagamento,
                        reg->info.valor);
                salvos++;
                reg = reg->prox;
            }
        }
        pp = pp->prox;
    }

    fclose(arquivo);
    printf("\n%d registros salvos com sucesso em '%s'!\n", salvos, nomeArquivo);
}

// insere planilha em ordenado por ano
int inserirPlanilhaOrdenadaPorAno(ListaPlanilhas *lp, const Planilha *anual) {
    NoPlanilha *novaPlanilha = (NoPlanilha *) malloc(sizeof(NoPlanilha));
    int ok = 0;

    if(novaPlanilha != NULL) {
        novaPlanilha->info = *anual;
        novaPlanilha->prox = NULL;

        if(lp->inicio == NULL || lp->inicio->info.ano > novaPlanilha->info.ano) {
            novaPlanilha->prox = lp->inicio;
            lp->inicio = novaPlanilha;
        } else {
            NoPlanilha *pp = lp->inicio;

            while(pp->prox != NULL && pp->prox->info.ano <= novaPlanilha->info.ano) {
                pp = pp->prox;
            }

            novaPlanilha->prox = pp->prox;
            pp->prox = novaPlanilha;
        }
        ok = 1;
        lp->tam = lp->tam + 1;
    }

    return ok;
}

// adiciona planilha
void adicionarPlanilha(ListaPlanilhas *lp, int ano) {
    Planilha anual = criarPlanilha(ano);
    int ok = inserirPlanilhaOrdenadaPorAno(lp, &anual);

    if(ok) {
        printf("\nPlanilha anual adicionada com sucesso!\n");
    } else {
        printf("\nNão foi possível adicionar a planilha anual!\n");
    }
}

// retorna a planilha anual
NoPlanilha *buscarPlanilhaPorAno(ListaPlanilhas *lp, int ano) {
    NoPlanilha *pp = lp->inicio;
    NoPlanilha *achou = NULL;

    while(pp != NULL && achou == NULL) {
        if(pp->info.ano == ano) {
            achou = pp;
        }
        pp = pp->prox;
    }

    return achou;
}

// inicializa a planilha com variaveis pré criadas
void inicializarPlanilha(ListaPlanilhas *lp, Registro r) {
    NoPlanilha *planilha = buscarPlanilhaPorAno(lp, r.data.ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, r.data.ano);
        planilha = buscarPlanilhaPorAno(lp, r.data.ano);
    }

    int ok = inserirRegistroOrdenadoPorDia(&planilha->info.meses[r.data.mes - 1], &r);
    if(!ok) {
        printf("\nNão foi possivel registrar.\n");
    }
}

// adicionar registro na planilha
void adicionarRegistroNaPlanilha(ListaPlanilhas *lp) {
    int ano;
    do {
        ano = repetirAteDigitarNumeroInteiro("\nDigite o ano: ");

        if(ano < 1) {
            printf("\nAno não pode ser 0 ou negativo! Digite novamente o ano!\n");
        }
    } while(ano < 1);

    NoPlanilha *planilha = buscarPlanilhaPorAno(lp, ano);

    if(planilha == NULL) {
        adicionarPlanilha(lp, ano);
        planilha = buscarPlanilhaPorAno(lp, ano);
    }

    int mes;
    do {
        mes = repetirAteDigitarNumeroInteiro("Digite o mês: ");
        if(mes < 1 || mes > 12) {
            printf("Não existe mês: %d. Digite novamente o mês!\n", mes);
        }
    } while(mes < 1 || mes > 12);

    int dia;
    do {
        dia = repetirAteDigitarNumeroInteiro("Digite o dia: ");
        dia = validarDia(dia, mes, ano);

        if(dia == -1) {
            printf("\nDia fora dos dias possiveis do %d mês. Digite um dia que exista no mês.\n", mes);
        }
    } while(dia == -1);

    Data data = {dia, mes, ano};
    adicionarRegistro(&planilha->info.meses[mes - 1], data);
}

// lista os anos que existem dentro da lista de planilha
void listarAnos(ListaPlanilhas *lp) {
    NoPlanilha *pp = lp->inicio;

    if(pp == NULL) {
        printf("\nNão tem nenhuma planilha de ano cadastrado!\n");
    } else {
        printf("\nPLANILHAS ANUAIS: ");
    }

    while(pp != NULL) {
        printf("%d", pp->info.ano);
    
        if(pp->prox != NULL) {
            printf(" | ");
        }

        pp = pp->prox;
    }

    printf("\n");
}

// listar todas planilhas
void listarTodasPlanilhas(ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    NoPlanilha *pp = lp->inicio;
    int encontrouAlgumGeral = 0;

    printf("\n-----------------------------------------\n");
    printf("=== TODOS OS REGISTROS ===");
    printf("\n-----------------------------------------\n");

    while (pp != NULL) {
        for (int i = 0; i < 12; i++) {
            Lista *l = &pp->info.meses[i];
            
            if (l->inicio != NULL) {
                int encontrouAlgumNoMes = 0;

                for (int i = 0; i < QTD_TIPOS_TRANSACOES; i++) {
                    No *p = l->inicio;
                    int posicao = 0;

                    while (p != NULL) {
                        if (i == p->info.tipoTransacao - 1) {
                            if (encontrouAlgumNoMes == 0) {
                                printf("\n---------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                                printf("=================================================== PLANILHA FINANCEIRA: %02d/%04d ===================================================", l->mes, l->ano);
                                printf("\n---------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                                encontrouAlgumNoMes = 1;
                                encontrouAlgumGeral = 1;
                            }

                            if (posicao == 0) {
                                exibirCamposListaMensal();
                            }

                            posicao++;
                            imprimirRegistroLinha(p->info, posicao);
                        }
                        p = p->prox;
                    }
                }
            }
        }
        pp = pp->prox;
    }

    if(encontrouAlgumGeral == 0) {
        printf("\nNenhum registro cadastrado nas planilhas!\n");
    }
}

// lista as planilhas anuais por filtros
void listarPlanilhaAnualPorFiltro(ListaPlanilhas *lp) {

    if(lp == NULL || lp->inicio == NULL) {
        printf("\nNão tem nenhuma planilha cadastrada!\n");
        return;
    }

    NoPlanilha *pp;
    int encontrou = 0;
    int parar = 0;
    int ano;
    int mes = -1;

    int filtroTipoTransacao = -1;
    int filtroCategoria = -1;
    int filtroMetodoPagamento = -1;
    float filtroValorMinimo = -1.0f;

    Registro *resultados = NULL;
    int qtdTotal = 0;

    printf("\n-----------------------------------------\n");
    printf("=== FILTRAR LISTA ===");
    printf("\n-----------------------------------------\n");


    do {
        listarAnos(lp);
        ano = repetirAteDigitarNumeroInteiro("\n=== FILTRAR ANO ===\n\n[0 - SEM FILTRO] Digite o filtro do ano: ");

        if(ano < 0) {
            printf("\nAno não pode ser negativo! Digite novamente o ano!\n");
        } else {
            pp = lp->inicio;
            encontrou = 0;
            parar = 0;

            while(pp != NULL && !parar) {
                if(ano == 0 || pp->info.ano == ano) {
                    encontrou = 1;

                    if(pp->info.ano == ano) parar = 1;
                    
                    resultados = filtrarPlanilhaMensal(&pp->info, &mes, &filtroTipoTransacao, &filtroCategoria, &filtroMetodoPagamento, &filtroValorMinimo, resultados, &qtdTotal);
                }
                pp = pp->prox;
            }

            if(encontrou == 0) {
                printf("Não existe este ano: %d. Digite novamente o ano!\n", ano);
            }
        }
    } while(ano < 0 || encontrou == 0);  
    
    if (resultados != NULL && qtdTotal > 0) {
        int mesAtual = -1;
        int anoAtual = -1;
        int tipoAtual = -1;
        int posicao = 0;

        for (int i = 0; i < qtdTotal; i++) {
            if (resultados[i].data.mes != mesAtual || resultados[i].data.ano != anoAtual) {
                mesAtual = resultados[i].data.mes;
                anoAtual = resultados[i].data.ano;
                tipoAtual = -1;

                printf("\n---------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                printf("=================================================== PLANILHA FINANCEIRA: %02d/%04d ===================================================", mesAtual, anoAtual);
                printf("\n---------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }
    
            if (resultados[i].tipoTransacao != tipoAtual) {
                tipoAtual = resultados[i].tipoTransacao;
                posicao = 0;
                exibirCamposListaMensal();
            }

            posicao++;
            imprimirRegistroLinha(resultados[i], posicao);
        }

        free(resultados);
        resultados = NULL;
    }
}

// busca registro por nome
void buscarRegistroPorNomeNaPlanilha(const ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    char nome[TAM_NOME];
    lerNomeLimpo("\nDigite o nome buscado: ", nome, TAM_NOME);

    int encontrados = 0;
    NoPlanilha *pp = lp->inicio;

    while (pp != NULL) {
        for (int i = 0; i < 12; i++) {
            No *reg = pp->info.meses[i].inicio;
            while (reg != NULL) {
                if (contemTextoIgnorandoCaso(reg->info.nome, nome)) {
                    encontrados++;
                    imprimirRegistroExpandido(reg->info);
                }
                reg = reg->prox;
            }
        }
        pp = pp->prox;
    }

    if (encontrados == 0) {
        printf("\nNenhum registro encontrado com o termo '%s'.\n", nome);
    } else {
        printf("\nTotal encontrado: %d registro(s).\n", encontrados);
    }
}

// remove o registro
void removerRegistroDaPlanilha(ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    char nome[TAM_NOME];
    lerNomeLimpo("\nDigite o nome que vai remover: ", nome, TAM_NOME);

    No *nosEncontrados[100];
    Lista *listasPai[100];
    int qtd = 0;

    NoPlanilha *pp = lp->inicio;
    while (pp != NULL && qtd < 100) {
        for (int i = 0; i < 12 && qtd < 100; i++) {
            No *reg = pp->info.meses[i].inicio;
            while (reg != NULL && qtd < 100) {
                if (contemTextoIgnorandoCaso(reg->info.nome, nome)) {
                    nosEncontrados[qtd] = reg;
                    listasPai[qtd] = &pp->info.meses[i];
                    
                    printf("\n[%d] %02d/%02d/%04d | %s | R$ %.2f (%s)",
                        qtd + 1,
                        reg->info.data.dia, reg->info.data.mes, reg->info.data.ano,
                        reg->info.nome, reg->info.valor, reg->info.descricao);
                    qtd++;
                }
                reg = reg->prox;
            }
        }
        pp = pp->prox;
    }

    if (qtd == 0) {
        printf("\nNenhum registro encontrado com '%s'.\n", nome);
        return;
    }

    int escolha;
    do {
        escolha = repetirAteDigitarNumeroInteiro("\n\n[0 - CANCELAR] Digite o número do registro que deseja excluir: ");
        if (escolha < 0 || escolha > qtd) {
            printf("Opção inválida! Escolha entre 0 e %d.\n", qtd);
        }
    } while (escolha < 0 || escolha > qtd);

    if (escolha == 0) {
        printf("\nRemoção cancelada.\n");
        return;
    }

    No *alvo = nosEncontrados[escolha - 1];
    Lista *listaDoMes = listasPai[escolha - 1];

    No *ant = NULL;
    No *atual = listaDoMes->inicio;

    while (atual != NULL && atual != alvo) {
        ant = atual;
        atual = atual->prox;
    }

    if (atual != NULL) {
        if (ant == NULL) {
            listaDoMes->inicio = atual->prox;
        } else {
            ant->prox = atual->prox;
        }
        free(atual);
        listaDoMes->tam--;
        printf("\nRegistro removido com sucesso!\n");
    }
}

// altera o registro
void alterarRegistroNaPlanilha(ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    char nome[TAM_NOME];
    lerNomeLimpo("\nDigite o nome para alterar: ", nome, TAM_NOME);

    No *nosEncontrados[100];
    Lista *listasPai[100];
    int qtd = 0;

    NoPlanilha *pp = lp->inicio;
    while (pp != NULL && qtd < 100) {
        for (int i = 0; i < 12 && qtd < 100; i++) {
            No *reg = pp->info.meses[i].inicio;
            while (reg != NULL && qtd < 100) {
                if (contemTextoIgnorandoCaso(reg->info.nome, nome)) {
                    nosEncontrados[qtd] = reg;
                    listasPai[qtd] = &pp->info.meses[i];
                    printf("\n[%d] %02d/%02d/%04d | %s | R$ %.2f (%s)",
                        qtd + 1, reg->info.data.dia, reg->info.data.mes, reg->info.data.ano,
                        reg->info.nome, reg->info.valor, reg->info.descricao);
                    qtd++;
                }
                reg = reg->prox;
            }
        }
        pp = pp->prox;
    }

    if (qtd == 0) {
        printf("\nNenhum registro encontrado com '%s'.\n", nome);
        return;
    }

    int escolha;
    do {
        escolha = repetirAteDigitarNumeroInteiro("\n\n[0 - CANCELAR] Digite o número do registro que deseja alterar: ");
    } while (escolha < 0 || escolha > qtd);

    if (escolha == 0) {
        printf("\nAlteração cancelada.\n");
        return;
    }

    No *alvo = nosEncontrados[escolha - 1];
    Lista *listaOriginal = listasPai[escolha - 1];
    Registro temp = alvo->info;
    int dataMudou = 0;
    int opCampo;

    do {
        imprimirRegistroExpandido(temp);
        opCampo = repetirAteDigitarNumeroInteiro(
            "O que deseja alterar?\n"
            "(1) Tipo de transação\n"
            "(2) Data\n"
            "(3) Nome\n"
            "(4) Descrição\n"
            "(5) Categoria\n"
            "(6) Método de pagamento\n"
            "(7) Valor\n"
            "(0) Concluir alterações\n\nOpção: "
        );

        switch (opCampo) {
            case 1: {
                char *msg = criarMensagemMenu("\n=== NOVO TIPO DE TRANSAÇÃO ===", TIPOS_TRANSACOES, QTD_TIPOS_TRANSACOES);
                do {
                    temp.tipoTransacao = repetirAteDigitarNumeroInteiro(msg);
                } while (temp.tipoTransacao < 1 || temp.tipoTransacao > QTD_TIPOS_TRANSACOES);
                free(msg);
                break;
            }
            case 2: {
                int novoAno, novoMes, novoDia;
                do {
                    novoAno = repetirAteDigitarNumeroInteiro("Novo ano: ");
                } while (novoAno < 1);
                do {
                    novoMes = repetirAteDigitarNumeroInteiro("Novo mês (1-12): ");
                } while (novoMes < 1 || novoMes > 12);
                do {
                    novoDia = validarDia(repetirAteDigitarNumeroInteiro("Novo dia: "), novoMes, novoAno);
                    if (novoDia == -1) printf("Dia inválido para este mês!\n");
                } while (novoDia == -1);

                temp.data.dia = novoDia;
                temp.data.mes = novoMes;
                temp.data.ano = novoAno;
                dataMudou = 1;
                break;
            }
            case 3:
                lerNomeLimpo("Novo nome: ", temp.nome, TAM_NOME);
                break;
            case 4:
                lerNomeLimpo("Nova descrição: ", temp.descricao, TAM_DESCRICAO);
                break;
            case 5: {
                char *msg = criarMensagemMenu("\n=== NOVA CATEGORIA ===", CATEGORIAS, QTD_CATEGORIAS);
                do {
                    temp.categoria = repetirAteDigitarNumeroInteiro(msg);
                } while (temp.categoria < 1 || temp.categoria > QTD_CATEGORIAS);
                free(msg);
                break;
            }
            case 6: {
                char *msg = criarMensagemMenu("\n=== NOVO MÉTODO DE PAGAMENTO ===", METODOS_PAGAMENTOS, QTD_METODOS_PAGAMENTOS);
                do {
                    temp.metodoPagamento = repetirAteDigitarNumeroInteiro(msg);
                } while (temp.metodoPagamento < 1 || temp.metodoPagamento > QTD_METODOS_PAGAMENTOS);
                free(msg);
                break;
            }
            case 7:
                temp.valor = repetirAteDigitarNumeroFloat("Novo valor: R$");
                break;
            case 0:
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while (opCampo != 0);

    if (dataMudou) {
        No *ant = NULL, *atual = listaOriginal->inicio;
        while (atual != NULL && atual != alvo) {
            ant = atual;
            atual = atual->prox;
        }
        if (atual != NULL) {
            if (ant == NULL) listaOriginal->inicio = atual->prox;
            else ant->prox = atual->prox;
            free(atual);
            listaOriginal->tam--;
        }
        inicializarPlanilha(lp, temp);
    } else {
        alvo->info = temp;
    }

    printf("\nRegistro atualizado com sucesso!\n");
}

// relatorio por categoria
void relatorioPorCategoriaNaPlanilha(const ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    listarAnos((ListaPlanilhas *)lp);
    int anoFiltro = repetirAteDigitarNumeroInteiro("\n[0 - TODOS OS ANOS] Digite o ano para o relatório: ");

    float totais[QTD_CATEGORIAS];
    for (int i = 0; i < QTD_CATEGORIAS; i++) totais[i] = 0.0f;

    float totalGeral = 0.0f;
    NoPlanilha *pp = lp->inicio;

    while (pp != NULL) {
        if (anoFiltro == 0 || pp->info.ano == anoFiltro) {
            for (int m = 0; m < 12; m++) {
                No *reg = pp->info.meses[m].inicio;
                while (reg != NULL) {
                    int idx = reg->info.categoria - 1;
                    if (idx >= 0 && idx < QTD_CATEGORIAS) {
                        totais[idx] += reg->info.valor;
                        totalGeral += reg->info.valor;
                    }
                    reg = reg->prox;
                }
            }
        }
        pp = pp->prox;
    }

    printf("\n=== RELATÓRIO POR CATEGORIA (%s) ===\n", anoFiltro == 0 ? "GERAL" : "ANO SELECIONADO");
    printf("-----------------------------------------\n");
    for (int i = 0; i < QTD_CATEGORIAS; i++) {
        int visiveis = contarCaracteresVisiveis(CATEGORIAS[i]);
        int espacos = (visiveis < 18) ? (18 - visiveis) : 0;
        printf("%s%*s : R$ %9.2f\n", CATEGORIAS[i], espacos, "", totais[i]);
    }
    printf("-----------------------------------------\n");
    printf("TOTAL MOVIMENTADO  : R$ %9.2f\n", totalGeral);
}

// relatorio de categoria por mes
void relatorioCategoriaPorMesNaPlanilha(const ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    listarAnos((ListaPlanilhas *)lp);
    int ano = repetirAteDigitarNumeroInteiro("\nDigite o ano para gerar a matriz mensal: ");

    NoPlanilha *planilha = buscarPlanilhaPorAno((ListaPlanilhas *)lp, ano);
    if (planilha == NULL) {
        printf("\nNão existe planilha cadastrada para o ano %d!\n", ano);
        return;
    }

    float matriz[QTD_CATEGORIAS][12];
    float totalMes[12] = {0.0f};
    float totalGeral = 0.0f;

    for (int i = 0; i < QTD_CATEGORIAS; i++) {
        for (int m = 0; m < 12; m++) matriz[i][m] = 0.0f;
    }

    for (int m = 0; m < 12; m++) {
        No *reg = planilha->info.meses[m].inicio;
        while (reg != NULL) {
            int lin = reg->info.categoria - 1;
            if (lin >= 0 && lin < QTD_CATEGORIAS) {
                matriz[lin][m] += reg->info.valor;
            }
            reg = reg->prox;
        }
    }

    printf("\n=== RELATÓRIO CATEGORIA x MÊS (%d) ===\n", ano);
    printf("CATEGORIA        |");
    for (int m = 1; m <= 12; m++) printf("  Mês %02d  |", m);
    printf("   TOTAL    |\n");

    for (int i = 0; i < QTD_CATEGORIAS; i++) {
        float totalCategoria = 0.0f;
        int visiveis = contarCaracteresVisiveis(CATEGORIAS[i]);
        int espacos = (visiveis < 16) ? (16 - visiveis) : 0;
        printf("%s%*s |", CATEGORIAS[i], espacos, "");

        for (int m = 0; m < 12; m++) {
            printf(" %8.2f |", matriz[i][m]);
            totalCategoria += matriz[i][m];
            totalMes[m] += matriz[i][m];
        }
        printf(" %10.2f |\n", totalCategoria);
        totalGeral += totalCategoria;
    }

    printf("TOTAL            |");
    for (int m = 0; m < 12; m++) printf(" %8.2f |", totalMes[m]);
    printf(" %10.2f |\n", totalGeral);
}

// mostra as estatisticas 
void calcularEstatisticasNaPlanilha(const ListaPlanilhas *lp) {
    if (lp == NULL || lp->inicio == NULL) {
        printf("\nNão há nenhuma planilha cadastrada!\n");
        return;
    }

    float maior = -1.0f, menor = -1.0f;
    char nomeMaior[TAM_NOME] = "", nomeMenor[TAM_NOME] = "";
    float somaTotal = 0.0f, totalEntradas = 0.0f, totalSaidas = 0.0f;
    int qtd = 0;

    NoPlanilha *pp = lp->inicio;
    while (pp != NULL) {
        for (int m = 0; m < 12; m++) {
            No *reg = pp->info.meses[m].inicio;
            while (reg != NULL) {
                float val = reg->info.valor;

                if (qtd == 0 || val > maior) {
                    maior = val;
                    strcpy(nomeMaior, reg->info.nome);
                }
                if (qtd == 0 || val < menor) {
                    menor = val;
                    strcpy(nomeMenor, reg->info.nome);
                }

                // Tipo 1 = ENTRADA; Tipos 2, 3, 4 = Saídas
                if (reg->info.tipoTransacao == 1) totalEntradas += val;
                else totalSaidas += val;

                somaTotal += val;
                qtd++;
                reg = reg->prox;
            }
        }
        pp = pp->prox;
    }

    if (qtd == 0) {
        printf("\nNão há registros cadastrados para calcular estatísticas.\n");
        return;
    }

    printf("\n============== ESTATÍSTICAS GERAIS ==============\n");
    printf("Total de registros : %d\n", qtd);
    printf("Maior transação    : R$ %.2f (%s)\n", maior, nomeMaior);
    printf("Menor transação    : R$ %.2f (%s)\n", menor, nomeMenor);
    printf("Média por registro : R$ %.2f\n", somaTotal / qtd);
    printf("-------------------------------------------------\n");
    printf("Total de Entradas  : R$ %.2f\n", totalEntradas);
    printf("Total de Saídas    : R$ %.2f\n", totalSaidas);
    printf("Saldo Líquido      : R$ %.2f\n", totalEntradas - totalSaidas);
    printf("=================================================\n");
}

// libera a memória da planilha
void liberarPlanilha(ListaPlanilhas *lp) {
    if(lp == NULL) {
        return;
    }

    NoPlanilha *pp = lp->inicio;

    while(pp != NULL) {    
        for(int i = 0; i < 12; i++) {
            liberarLista(&pp->info.meses[i]);
        }

        NoPlanilha *prox = pp->prox;
        free(pp);
        pp = prox;
    }

    lp->inicio = NULL;
    lp->tam = 0;
}
