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

// Limpa os buffer de \n e EOF
void limparBuffer();
// pedi um número com a mensagem, valida se é inteiro dentro do intervalo e retorna o valor
int validarNumeroInteiroNoIntervalo(int opcaoMenu, int inicio, int final);
// Validar ano bissexto
int isAnoBissexto(int ano);
// Validar dia e retornar ele (dias no mês e ano bissexto para fevereiro)
int validarDia(int dia, int mes, int ano);
// Valida os dados, cria uma data e a retorna
Data criarData();
// retorna um menu com as categorias filtradas para entrada/saida de dinheiro
void menuCategorias(const char categorias[][TAM_NOME], int qtdCategorias);
// valida se o número digitado é um float
float validarNumeroFloat(const char mensagem[]);
// Cria, valida e retorna um registro
Registro criarRegistro(const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamento);
// Compara duas datas e questiona se novo tem data menor do que aux
int isDataMenor(No *aux, No *novo);
// Insere um nó no ordenado por data
int inserirOrdenadoPorData(Lista *l, const Registro *r);
// Deixa o texto de nome e resumo mais compacto
void imprimirTextoLimpo(const char *texto, int limite);
// Lista os registros na tela 
void listarRegistro(const Lista *l, const char categorias[][TAM_NOME], const char tipoPagamentos[][TAM_NOME]);
// Libera a memória da lista
void liberarMemoria(Lista *l);

int main(void) {
    Lista entradas = {NULL, 0};
    Lista saidas = {NULL, 0};

    char categoriasEntrada[][TAM_NOME] = {"Salario"};
    char categoriasSaida[][TAM_NOME] = {"Mercado", "Lazer"};
    char tiposPagamentos[][TAM_NOME] = {"Dinheiro", "Debito", "Credito" "Conta corrente", "PIX"};

    int qtdTiposPagamento = sizeof(tiposPagamentos) / sizeof(tiposPagamentos[0]);
    int qtdCategoriasEntrada = sizeof(categoriasEntrada) / sizeof(categoriasEntrada[0]);
    int qtdCategoriasSaida = sizeof(categoriasSaida) / sizeof(categoriasSaida[0]);

    char opcoesMenu[] = {
        "======= MENU PRINCIPAL =======",
        "1 - Adicionar entrada de dinheiro",
    };
    char menu[] = "MENU";

    int opcao;

    do {
        exibirMenu(1);
        opcao = validarNumeroInteiroNoIntervalo(1, 0, 4);
    } while(opcao != 0);

    Registro r;
    int ok;
    int isEntrada = validarNumeroInteiroNoIntervalo("O novo registro é entrada de dinheiro [1 - SIM | 0 - NAO]: ", 0, 1);

    if(isEntrada) {
        r = criarRegistro(categorias, tiposPagamentos, qtdCategorias, qtdTiposPagamento);
    } else {

    }

    criarRegistro(categoriasEntrada, tiposPagamentos, qtdCategoriasEntrada, qtdTiposPagamento);
    criarRegistro(categoriasSaida, tiposPagamentos, qtdCategoriasSaida, qtdTiposPagamento);

    liberarMemoria(&entradas);
    liberarMemoria(&saidas);

    return 0;
}

// Adiciona um novo registro: pergunta se é entrada ou saida, cria um registro e adiciona no nó da lista
void adicionarRegistro(Lista *l, const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamento) {
    Registro r;
    int ok;
    int isEntrada = validarNumeroInteiroNoIntervalo("O novo registro é entrada de dinheiro [1 - SIM | 0 - NAO]: ", 0, 1);

    if(isEntrada) {
        r = criarRegistro(categorias, tiposPagamentos, qtdCategorias, qtdTiposPagamento);
    } else {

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
    printf("(0) Sair.\n");
    printf("\nOpção: ");
}

void exibirMenu(int opcao) {
    switch (opcao)
    {
        case 1:
            exibirMenuPrincipal();
            break;
        case 2: 
            
        default:
            printf("\n\nERROOO PASSOU UMA OPCAO DE MENU QUE NAO EXISTE\n\n");
            break;
    }
}

// valida se o número digitado é um inteiro dentro de um intervalo
int validarNumeroInteiroNoIntervalo(const char mensagem[], int inicio, int final, int opcaoMenu) {
    int ok = 2;
    int entrada;
    char proxChar;
    
    do {
        exibirMenu(opcaoMenu);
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
            dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-29]: ", 1, 29);
        } else if(dia > 28) { // verifica se é um ano normal
            printf("\nRefazendo a validação do dia: o mês de feveiro tem somente 28 dias.\n\n");
            dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-28]: ", 1, 28);
        }
    } else if(dia == 31 && dia != diasPorMes[mes - 1]) { // vai verificar se os dias 31 são dos meses que tem 31 dias
        printf("\nRefazendo a validação do dia: o mês %d tem somente 30 dias.\n\n", mes);
        dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-30]: ", 1, 30);
    }

    return dia;
}

// Valida os dados, cria uma data e a retorna
Data criarData() {
    Data data;

    int dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-31]: ", 1, 31);
    int mes = validarNumeroInteiroNoIntervalo("Digite o mês do registro [1-12]: ", 1, 12);
    int ano = validarNumeroInteiroNoIntervalo("Digite o ano do registro [2020-2030]: ", 2020, 2030);

    dia = validarDia(dia, mes, ano);

    data.dia = dia;
    data.mes = mes;
    data.ano = ano;

    return data;
}

// Altera um vetor de char com todas as categorias somente de entrada ou somente de saida
void menuCategorias(char menu[], int maxChar, const char categorias[][TAM_NOME], int qtdCategorias, char titulo[]) {
    int offset = 0;

    offset += snprintf(menu + offset, maxChar - offset, "Escolha uma das %d categorias: \n", qtdCategorias);

    for(int i = 0; i < qtdCategorias; i++) {
        offset += snprintf(menu + offset, maxChar - offset, "%d - %s\n", i + 1, categorias[i]);
    }

    snprintf(menu + offset, maxChar - offset, "%s", "Opção: ");
}

// valida se o número digitado é um float
float validarNumeroFloat(const char mensagem[]) {
    int ok = 2;
    float entrada;
    char proxChar;
    
    do {
        printf("%s", mensagem);
        ok = scanf("%f%c", &entrada, &proxChar);

        if(ok != 2) { 
            limparBuffer(); 
            printf("\nOpção digita tem que ser um número decimal. Digite novamente!!!\n\n");
        } else if(entrada < 0.0) {
            printf("\nNúmero não pode ser zero ou negativo. Digite novamente!!!\n\n");
            ok = -1;
        }
    } while(ok != 2);

    return entrada;
}

// Valida os dados, cria um registro e o retorna
Registro criarRegistro(const char categorias[][TAM_NOME], const char tiposPagamentos[][TAM_NOME], int qtdCategorias, int qtdTiposPagamento) {
    Registro r;
    Data data;
    char nome[TAM_NOME];
    char resumo[TAM_RESUMO];
    int categoria;
    float valor;
    int qtd;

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
    int maxChar = qtdCategorias * (TAM_NOME + 15) + 100;
    char menuCategoria[maxChar];
    menuCategorias(menuCategoria, maxChar, categorias, qtdCategorias);
    categoria = validarNumeroInteiroNoIntervalo(menuCategoria, 1, qtdCategorias);

    // pega o tipo de pagamento do registro
    maxChar = qtdTiposPagamento * (TAM_NOME + 15) + 100;
    char menuTipoPagamento[maxChar];
    menuCategorias(menuTipoPagamento, maxChar, categorias, qtdCategorias);
    categoria = validarNumeroInteiroNoIntervalo(menuTipoPagamento, 1, qtdCategorias);

    // pega o valor do registro
    valor = validarNumeroFloat("Digite o valor do registro: ");

    r.data.dia = data.dia;
    r.data.mes = data.mes;
    r.data.ano = data.ano;
    strcpy(r.nome, nome);
    strcpy(r.resumo, resumo);
    r.categoria = categoria;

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
void listarRegistro(const Lista *l, const char categorias[][TAM_NOME], const char tipoPagamentos[][TAM_NOME]) {
    No *p = l->inicio;
    int posicao = 0;

    printf("\n=================================== LISTA DOS REGISTROS FINANCEIROS ===================================\n");
    printf("-------------------------------------------------------------------------------------------------------\n");
    printf("%*s%-5s | %*s%4s%*s | %*s%4s%*s | %*s%6s%*s | %*s%s%*s | %*s%s%*s | %*s%s\n",
        2, "",
        "POSIÇÃO",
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
            posicao,
            p->info.data.dia,
            p->info.data.mes,
            p->info.data.ano
        );

        imprimirTextoLimpo(p->info.nome, 10);
        printf(" | ");
        imprimirTextoLimpo(p->info.resumo, 15);
        printf(" | ");
        imprimirTextoLimpo(categorias[p->info.categoria], 15);
        printf(" | ");
        imprimirTextoLimpo(tipoPagamentos[p->info.tipoPagamento], 15);
        printf(" | ");

        printf("%*sR$%5.2f\n", 2, "", p->info.valor);
        p = p->prox;
        posicao++;
    }
    printf("-------------------------------------------------------------------------------------------------------\n");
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
