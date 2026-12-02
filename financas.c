#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 40
#define TAM_RESUMO 160

// estrutura para criar datas
typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

// estrutura pra registrar a entrada/saida do dinheiro
// data: quando foi feito
// nome: apelido escolhido
// resume: contexto/local
// categoria: número da categoria d
// tipoPagamento: número do tipo de pagamento
// valor: decimal
typedef struct {
    Data data;
    char nome[TAM_NOME]; 
    char resumo[TAM_RESUMO]; 
    int categoria; 
    int tipoPagamento;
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

// adiciona entrada
void adicionarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos);
// Limpa os buffer de \n e EOF
void limparBuffer();
// pedi um número com a mensagem, valida se é inteiro dentro do intervalo e retorna o valor
int validarNumeroInteiroNoIntervalo(const char mensagem[], int inicio, int final, int opcaoMenu, const char opcoes[][TAM_NOME]);
// Validar ano bissexto
int isAnoBissexto(int ano);
// Validar dia e retornar ele (dias no mês e ano bissexto para fevereiro)
int validarDia(int dia, int mes, int ano);
// Valida os dados, cria uma data e a retorna
Data criarData();
// escolhe qual menu exibir
void exibirMenu(const char mensagem[], int opcao, const char opcoes[][TAM_NOME], int qtdOpcoes);
// Exibir menu principal
void exibirMenuPrincipal();
// Exibe um menu de opções: categorias (entrada/saida) e tipo de pagamento
void exibirMenuOpcoes(const char mensagem[], const char opcoes[][TAM_NOME], int qtdOpcoes);
// valida se o número digitado é um float
float validarNumeroFloat(const char mensagem[]);
// Cria, valida e retorna um registro
Registro criarRegistro(const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamento);
// Compara duas datas e questiona se novo tem data menor do que aux
int isDataNovaMenor(Data dataAnterior, Data dataNova);
// Insere um nó no ordenado por data
int inserirOrdenadoPorData(Lista *l, const Registro *r);
// Deixa o texto de nome e resumo mais compacto
void imprimirTextoLimpo(const char *texto, int limite);
// Lista os registros na tela 
void listarRegistro(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);
// Libera a memória da lista
void liberarMemoria(Lista *l);
// Imprimir registro 
void imprimirRegistro(const Registro r, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);
// Buscar registro por nome
No *buscarPorNome(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);
// Buscar por posição
No *buscarPorPosicao(const Lista *l, int posicao);
// Alterar registro por nome 
void alterarRegistroPorPosicao(Lista *l, int posicao, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos);
// remove registros por posicao
void removerRegistroPorPosicao(Lista *l, int posicao);
// lista por categoria
void listarPorCategoria(const Lista *l, int categoria, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);
// lista por categoria por mes
void listarPorCategoriaNoMes(const Lista *l, int categoria, int mes, int ano, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]);

int main(void) {
    Lista entradas = {NULL, 0};
    Lista saidas = {NULL, 0};

    char categoriasEntrada[][TAM_NOME] = {"Salario", "Presente", "Freelancer", "Devolucao", "Emprestimo"};
    char categoriasSaida[][TAM_NOME] = {"Mercado", "Lazer", "Assinatura", "Roupas", "Saude", "Presente", "Transporte", "Restaurante", "Necessidade", "Boleto", "Curso"};
    char tiposPagamentos[][TAM_NOME] = {"Dinheiro", "Debito", "Credito a Vista", "Credito parcelado", "Conta corrente", "PIX"};

    int qtdTiposPagamento = sizeof(tiposPagamentos) / sizeof(tiposPagamentos[0]);
    int qtdCategoriasEntrada = sizeof(categoriasEntrada) / sizeof(categoriasEntrada[0]);
    int qtdCategoriasSaida = sizeof(categoriasSaida) / sizeof(categoriasSaida[0]);

    int opcao;
    int posicao;
    int categoria;
    int mes;
    int ano;

    do {
        opcao = validarNumeroInteiroNoIntervalo("", 0, 14, 1, 0);
        
        switch (opcao)
        {
            case 1:
                adicionarRegistro(&entradas, categoriasEntrada, tiposPagamentos, qtdCategoriasEntrada, qtdTiposPagamento);
                break;
            case 2:
                adicionarRegistro(&saidas, categoriasSaida, tiposPagamentos, qtdCategoriasSaida, qtdTiposPagamento);
                break;
            case 3:
                listarRegistro(&entradas, categoriasEntrada, tiposPagamentos);
                break;
            case 4:
                listarRegistro(&saidas, categoriasSaida, tiposPagamentos);
                break;
            case 5:
                buscarPorNome(&entradas, categoriasEntrada, tiposPagamentos);
                break;
            case 6:
                buscarPorNome(&saidas, categoriasSaida, tiposPagamentos);
                break;
            case 7:
                if (entradas.tam == 0) {
                    printf("\nA lista de entradas esta vazia!\n");
                } else {
                    posicao = validarNumeroInteiroNoIntervalo("Digite a posição buscada para alterar: ", 1, entradas.tam, 0, 0);
                    alterarRegistroPorPosicao(&entradas, posicao, categoriasEntrada, tiposPagamentos, qtdCategoriasEntrada, qtdTiposPagamento);
                }
                break;
            case 8:
                if (saidas.tam == 0) {
                    printf("\nA lista de saidas esta vazia!\n");
                } else {
                    posicao = validarNumeroInteiroNoIntervalo("Digite a posição buscada para alterar: ", 1, saidas.tam, 0, 0);
                    alterarRegistroPorPosicao(&saidas, posicao, categoriasSaida, tiposPagamentos, qtdCategoriasSaida, qtdTiposPagamento);
                }
                break;
            case 9:
                if (entradas.tam == 0) {
                    printf("\nA lista de entradas esta vazia!\n");
                } else {
                    posicao = validarNumeroInteiroNoIntervalo("Digite a posição buscada para remover: ", 1, entradas.tam, 0, 0);
                    removerRegistroPorPosicao(&entradas, posicao);
                }
                break;
            case 10:
                if (saidas.tam == 0) {
                    printf("\nA lista de saidas esta vazia!\n");
                } else {
                    posicao = validarNumeroInteiroNoIntervalo("Digite a posição buscada para remover: ", 1, saidas.tam, 0, 0);
                    removerRegistroPorPosicao(&saidas, posicao);
                }
                break;
            case 11:
                categoria = validarNumeroInteiroNoIntervalo("Categorias", 1,qtdCategoriasEntrada, 2, categoriasEntrada);
                listarPorCategoria(&entradas, categoria, categoriasEntrada, tiposPagamentos);
                break;
            case 12:
                categoria = validarNumeroInteiroNoIntervalo("Categorias", 1,qtdCategoriasSaida, 2, categoriasSaida);
                listarPorCategoria(&saidas, categoria, categoriasSaida, tiposPagamentos);
                break;
            case 13:
                categoria = validarNumeroInteiroNoIntervalo("Categorias", 1,qtdCategoriasEntrada, 2, categoriasEntrada);
                mes = validarNumeroInteiroNoIntervalo("Digite o mês do registro [1-12]: ", 1, 12, 0, 0);
                ano = validarNumeroInteiroNoIntervalo("Digite o ano do registro [2020-2030]: ", 2020, 2030, 0, 0);
                listarPorCategoriaNoMes(&entradas, categoria, mes, ano, categoriasEntrada, tiposPagamentos);
                break;
            case 14:
                categoria = validarNumeroInteiroNoIntervalo("Categorias", 1,qtdCategoriasSaida, 2, categoriasSaida);
                mes = validarNumeroInteiroNoIntervalo("Digite o mês do registro [1-12]: ", 1, 12, 0, 0);
                ano = validarNumeroInteiroNoIntervalo("Digite o ano do registro [2020-2030]: ", 2020, 2030, 0, 0);
                listarPorCategoriaNoMes(&saidas, categoria, mes, ano, categoriasSaida, tiposPagamentos);
                break;
            case 0:
                printf("\nPrograma finalizado com sucesso!\n\n");
                break;
            default:
                printf("\n\nALGUMA COISA DEU ERRADO\n\n");
                break;
        }
    } while(opcao != 0);

    liberarMemoria(&entradas);
    liberarMemoria(&saidas);

    return 0;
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

// Alterar registro por posicao
void alterarRegistroPorPosicao(Lista *l, int posicao, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos) {
    No *p = buscarPorPosicao(l, posicao);

    if(p == NULL) {
        printf("\nPosicao invalida");
        return;
    }

    printf("\n========== ALTERANDO REGISTRO ==========\n\n");
    printf("Data anterior: %02d/%02d/%02d\n", p->info.data.dia, p->info.data.mes, p->info.data.ano);
    p->info.data = criarData(); 

    char nome[TAM_NOME];

    printf("\nNome anterior: %s\n", p->info.nome);
    printf("Digite o novo nome do registro: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';
    strcpy(p->info.nome, nome);


    char resumo[TAM_RESUMO];

    printf("\nResumo anterior: %s\n", p->info.resumo);
    printf("Digite o resumo do registro: ");
    fgets(resumo, sizeof(resumo), stdin);
    resumo[strcspn(resumo, "\n")] = '\0';
    strcpy(p->info.resumo, resumo);

    printf("\nCategoria anterior: (%d) %s\n", p->info.categoria, categorias[p->info.categoria - 1]);
    p->info.categoria = validarNumeroInteiroNoIntervalo("Categoria", 1, qtdCategorias, 2, categorias);

    printf("\nTipo de pagamento anterior: (%d) %s\n", p->info.tipoPagamento, tiposPagamentos[p->info.tipoPagamento - 1]);
    p->info.tipoPagamento = validarNumeroInteiroNoIntervalo("Formas de pagamento", 1, qtdTiposPagamentos, 2, tiposPagamentos);

    printf("\nValor anterior: R$%.2f\n", p->info.valor);
    p->info.valor = validarNumeroFloat("Digite o valor do registro: R$");

    imprimirRegistro(p->info, categorias, tiposPagamentos);

    Registro registroAtualizado = p->info;
    removerRegistroPorPosicao(l, posicao);
    inserirOrdenadoPorData(l, &registroAtualizado);
}

// Buscar registro por nome
No *buscarPorPosicao(const Lista *l, int posicao) {
    No *p = l->inicio;
    No *achou = NULL;
    int pos = 0;

    while(p != NULL && achou == NULL) {
        if(pos == posicao - 1) {
            achou = p;
        }
        p = p->prox;
        pos++;
    }

    return achou;
}

// Buscar registro por nome
No *buscarPorNome(const Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    No *p = l->inicio;
    No *achou = NULL;
    int pos = 0;
    char nome[TAM_NOME];

    printf("\nDigite o nome do registro que deseja buscar: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    while(p != NULL && achou == NULL) {
        if(strcmp(p->info.nome, nome) == 0) {
            achou = p;
        }
        p = p->prox;
        pos++;
    }

    if(achou != NULL) {
        printf("\nO registro com o nome %s foi achado na posição %d de sua lista.\n", nome, pos);
        imprimirRegistro(achou->info, categorias, tiposPagamentos);
    } else {
        printf("\nNão existe nenhum registro com o nome %s em sua lista.\n", nome);
    }

    return achou;
}

// Imprimir registro 
void imprimirRegistro(const Registro r, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    printf("\n-----------------------------------------\n");
    printf("\nDATA: %02d/%02d/%04d\nNOME: %s\nRESUMO: %s\nCATEGORIA: %s\nTIPO DE PAGAMENTO: %s\nVALOR: R$%.2f\n", r.data.dia, r.data.mes, r.data.ano, r.nome, r.resumo, categorias[r.categoria - 1], tiposPagamentos[r.tipoPagamento - 1], r.valor);
    printf("\n-----------------------------------------\n");
}

// adiciona entrada de registro
void adicionarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos) {
    Registro r = criarRegistro(categorias, tiposPagamentos, qtdCategorias, qtdTiposPagamentos);
    int ok = inserirOrdenadoPorData(l, &r);

    if(ok) {
        printf("\nRegistrada com sucesso.\n");
    } else {
        printf("\nNão foi possivel registrar a entrada.\n");
    }
}

// Compara duas datas e questiona se novo tem data menor do que aux
int isDataNovaMenor(Data dataAnterior, Data dataNova) {
    if(dataAnterior.ano != dataNova.ano) {
        return dataNova.ano < dataAnterior.ano;
    }

    if(dataAnterior.mes != dataNova.mes) {
        return dataNova.mes < dataAnterior.mes;
    }

    return dataNova.dia < dataAnterior.dia;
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
        } else {
            No *aux = l->inicio;
        
            while(aux->prox != NULL && !isDataNovaMenor(aux->prox->info.data, novo->info.data)) {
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

// Limpa os buffer de \n e EOF
void limparBuffer() {
    int c;
     // Limpa o buffer descartando tudo até o Enter ('\n')
    while ((c = getchar()) != '\n' && c != EOF) {
        // Corpo vazio: apenas lê e joga fora os caracteres
    }
}

void exibirMenuPrincipal() {
    printf("\n========= MENU PRINCIPAL =========\n\n");
    printf("(1) Adicionar registro de entrada.\n");
    printf("(2) Adicionar registro de saida.\n");
    printf("(3) Listar registros de entrada.\n");
    printf("(4) Listar registros de saida.\n");
    printf("(5) Buscar registros de entrada por nome.\n");
    printf("(6) Buscar registros de saida por nome.\n");
    printf("(7) Alterar registros de entrada por posicao.\n");
    printf("(8) Alterar registros de saida por posicao.\n");
    printf("(9) Remover registros de entrada por posicao.\n");
    printf("(10) Remover registros de saida por posicao.\n");
    printf("(11) Listar registros de entrada por categoria.\n");
    printf("(12) Listar registros de saida por categoria.\n");
    printf("(13) Listar registros de entrada por categoria no mês.\n");
    printf("(14) Listar registros de saida por categoria no mês.\n");
    printf("(0) Sair.\n");
    printf("\nOpção: ");
}

// Exibe um menu de opções: categorias (entrada/saida) e tipo de pagamento
void exibirMenuOpcoes(const char mensagem[], const char opcoes[][TAM_NOME], int qtdOpcoes) {
    printf("\nEscolha uma das %d %s: \n\n", qtdOpcoes, mensagem);

    for(int i = 0; i < qtdOpcoes; i++) {
        printf("(%d) - %s\n", i + 1, opcoes[i]);
    }

    printf("\nOpção: ");
}

// escolhe um menu para escolher
void exibirMenu(const char mensagem[], int opcao, const char opcoes[][TAM_NOME], int qtdOpcoes) {
    switch (opcao)
    {
        case 1:
            exibirMenuPrincipal();
            break;
        case 2: 
            exibirMenuOpcoes(mensagem, opcoes, qtdOpcoes);
            break;
        default:
            printf("\n\nERROOO PASSOU UMA OPCAO DE MENU QUE NAO EXISTE\n\n");
            break;
    }
}

// valida se o número digitado é um inteiro dentro de um intervalo
int validarNumeroInteiroNoIntervalo(const char mensagem[], int inicio, int final, int opcaoMenu, const char opcoes[][TAM_NOME]) {
    int ok = 2;
    int entrada;
    char proxChar;
    
    do {
        if(opcaoMenu) {
            exibirMenu(mensagem, opcaoMenu, opcoes, final);
        } else {
            printf("%s", mensagem);
        }
    
        ok = scanf("%d%c", &entrada, &proxChar);

        if(ok != 2) { 
            limparBuffer(); 
            printf("\nOpção digita tem que ser um número. Digite novamente!!!\n");
        } else if(entrada < inicio || entrada > final) {
            printf("\nNão existe opção com este número. Digite novamente!!!\n");
            ok = -1;
        } else if(proxChar != '\n') {
            limparBuffer();
            printf("\nOpção digitada tem que ser um número inteiro. Digite novamente!!!\n");
            ok = -1;
            proxChar = '\0';
        } 
    } while(ok != 2);

    return entrada;
}

// Validar ano bissexto
int isAnoBissexto(int ano) {
    int isDivisivelPor4 = ano % 4 == 0;
    int isDivisivelPor100 = ano % 100 == 0;
    int isDivisivelPor400 = ano % 400 == 0;

    return isDivisivelPor4 && (!isDivisivelPor100 || isDivisivelPor400);
}

// Validar dia válido (mês e ano bissexto)
int validarDia(int dia, int mes, int ano) {
    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Vai verificar se for passado um dia dentro do intervalo de 1 a 31 que ultrapassa os dias do mes na vida real
    // Caso algum dado não bata, vai ser refeito a validação de número inteiro com um novo intervalo
    if(mes == 2) { // verifica se é fevereiro
        if(isAnoBissexto(ano) && dia > 29) { // verifica se é ano que tem um dia a mais
            printf("\nRefazendo a validação do dia: o mês de feveiro tem somente 29 dias, em ano bissexto.\n\n");
            dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-29]: ", 1, 29, 0, 0);
        } else if(!isAnoBissexto(ano) && dia > 28) { // verifica se é um ano normal
            printf("\nRefazendo a validação do dia: o mês de feveiro tem somente 28 dias.\n\n");
            dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-28]: ", 1, 28, 0, 0);
        }
    } else if(dia == 31 && dia != diasPorMes[mes - 1]) { // vai verificar se os dias 31 são dos meses que tem 31 dias
        printf("\nRefazendo a validação do dia: o mês %d tem somente 30 dias.\n\n", mes);
        dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-30]: ", 1, 30, 0, 0);
    }

    return dia;
}

// Valida os dados, cria uma data e a retorna
Data criarData() {
    Data data;

    int dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-31]: ", 1, 31, 0, 0);
    int mes = validarNumeroInteiroNoIntervalo("Digite o mês do registro [1-12]: ", 1, 12, 0, 0);
    int ano = validarNumeroInteiroNoIntervalo("Digite o ano do registro [2020-2030]: ", 2020, 2030, 0, 0);

    dia = validarDia(dia, mes, ano);

    data.dia = dia;
    data.mes = mes;
    data.ano = ano;

    return data;
}

// valida se o número digitado é um float
float validarNumeroFloat(const char mensagem[]) {
    int ok = 2;
    float entrada;
    char proxChar;
    
    do {
        printf("\n%s", mensagem);
        ok = scanf("%f%c", &entrada, &proxChar);

        if(ok != 2) { 
            limparBuffer(); 
            printf("\nOpção digita tem que ser um número decimal. Digite novamente!!!\n\n");
        } else if(entrada <= 0.0) {
            printf("\nNúmero não pode ser zero ou negativo. Digite novamente!!!\n\n");
            ok = -1;
        }
    } while(ok != 2);

    return entrada;
}

// Valida os dados, cria um registro e o retorna
Registro criarRegistro(const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamentos) {
    Registro r;
    Data data;
    char nome[TAM_NOME];
    char resumo[TAM_RESUMO];
    int categoria;
    int tipoPagamento;
    float valor;

    printf("\n========== CRIANDO NOVO REGISTRO ==========\n\n");

    // Cria uma data
    data = criarData(); 

    // pega o nome do registro
    printf("\nDigite o nome do registro: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    // pega o resumo do registro
    printf("\nDigite o resumo do registro: ");
    fgets(resumo, sizeof(resumo), stdin);
    resumo[strcspn(resumo, "\n")] = '\0';

    // pega a categoria do registro
    categoria = validarNumeroInteiroNoIntervalo("Categoria", 1, qtdCategorias, 2, categorias);

    // pega o tipo de pagamento do registro
    tipoPagamento = validarNumeroInteiroNoIntervalo("Formas de pagamento", 1, qtdTiposPagamentos, 2, tiposPagamentos);

    // pega o valor do registro
    valor = validarNumeroFloat("Digite o valor do registro: R$");

    r.data.dia = data.dia;
    r.data.mes = data.mes;
    r.data.ano = data.ano;
    strcpy(r.nome, nome);
    strcpy(r.resumo, resumo);
    r.categoria = categoria;
    r.tipoPagamento = tipoPagamento;
    r.valor = valor;

    printf("\nDATA: %02d/%02d/%04d\nNOME: %s\nRESUMO: %s\nCATEGORIA: %s\nTIPO DE PAGAMENTO: %s\nVALOR: R$%.2f\n", r.data.dia, r.data.mes, r.data.ano, r.nome, r.resumo, categorias[r.categoria - 1], tiposPagamentos[r.tipoPagamento - 1], r.valor);

    return r;
}

// formata o texto apresentando na tela, para não estourar o espaço reservado.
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

// lista por categoria
void listarPorCategoria(const Lista *l, int categoria, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    No *p = l->inicio;
    int posicao = 0;
    float total = 0;
    int qtd = 0;

    printf("\n========================================================= LISTA POR CATEGORIA =========================================================\n");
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
        if(p->info.categoria == categoria) {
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

            total += p->info.valor;
            qtd++;
        }
        p = p->prox;
        posicao++;
    }
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");

    printf("\nQuantidade: %d itens da categoria %s | Total: R$%.2f\n", qtd, categorias[categoria - 1], total);
}

// lista por categoria por mes
void listarPorCategoriaNoMes(const Lista *l, int categoria, int mes, int ano, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME]) {
    No *p = l->inicio;
    int posicao = 0;
    float total = 0;
    int qtd = 0;

    printf("\n========================================================= LISTA POR CATEGORIA =========================================================\n");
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
        if(p->info.categoria == categoria && p->info.data.mes == mes && p->info.data.ano == ano) {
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

            total += p->info.valor;
            qtd++;
        }
        p = p->prox;
        posicao++;
    }
    printf("---------------------------------------------------------------------------------------------------------------------------------------\n");

    printf("\nQuantidade: %d itens da categoria %s | Total: R$%.2f\n", qtd, categorias[categoria - 1], total);
}

// passa por toda a lista liberando a memória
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
