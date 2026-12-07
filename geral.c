// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "geral.h"

// Limpa os buffer de \n e EOF
void limparBuffer() {
    int c;
     // Limpa o buffer descartando tudo até o Enter ('\n')
    while ((c = getchar()) != '\n' && c != EOF) {
        // Corpo vazio: apenas lê e joga fora os caracteres
    }
}

void imprimirCategorias() {
    int categorias[][40] = CATEGORIAS_ENTRADAS;

    printf("Categorias: ");

    for(int i = 0; i < QTD_CATEGORIAS_ENTRADAS; i++) {
        printf("%d - %s\n", i + 1, categorias[i]);
    }
}

// adiciona as string em minusculo
void lerStringMinuscula(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';

        for (int i = 0; destino[i] != '\0'; i++) {
            destino[i] = tolower((unsigned char)destino[i]);
        }
    }
}

// copia as string de um vetor de string para outro
void copiarCategorias(char destino[][TAM_NOME], const char origem[][TAM_NOME], int qtd) {
    for (int i = 0; i < qtd; i++) {
        strcpy(destino[i], origem[i]);
    }
}

// valida se o número digitado é um inteiro dentro de um intervalo, e escolhe uma mensagem ou menu para mostrar caso erre o menu.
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
        } else if(proxChar != '\n' && proxChar != '\r') {
            limparBuffer();
            printf("\nOpção digitada tem que ser um número inteiro. Digite novamente!!!\n");
            ok = -1;
            proxChar = '\0';
        } 
    } while(ok != 2);

    return entrada;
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

// exibe o menu principal
void exibirMenuPrincipal() {
    printf("\n========= MENU PRINCIPAL =========\n\n");
    printf("(1) Adicionar registro.\n");
    printf("(2) Listar registros.\n");
    printf("(3) Buscar registros por nome.\n");
    printf("(4) Buscar registros por posicao.\n");
    printf("(5) Alterar registros.\n");
    printf("(6) Remover registros.\n");
    printf("(7) Listar registros por categoria.\n");
    printf("(8) Listar registros por categoria no mês.\n");
    printf("(9) Listar o valor maior, menor e média do registro.\n");
    printf("(10) Listar registros por valor mínimo.\n");
    printf("(0) Sair.\n");
    printf("\nOpção: ");
}

// Exibe um menu de opções: categorias (entrada ou saida) ou tipo de pagamento
void exibirMenuOpcoes(const char mensagem[], const char opcoes[][TAM_NOME], int qtdOpcoes) {
    printf("\nEscolha uma das %d %s: \n\n", qtdOpcoes, mensagem);

    for(int i = 0; i < qtdOpcoes; i++) {
        printf("(%d) - %s\n", i + 1, opcoes[i]);
    }

    printf("\nOpção: ");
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
