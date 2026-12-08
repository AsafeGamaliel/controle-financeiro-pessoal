// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "geral.h"

const char *TIPOS_TRANSACOES[] = {"entrada", "conta fixa", "parcelado", "gasto variado"};
const char *CATEGORIAS_ENTRADAS[] = {"salario", "presente", "devolucao", "emprestimo"};
const char *CATEGORIAS_SAIDAS[] = {"mercado", "saude", "presente", "transporte", "restaurante", "necessidade", "boleto"};
const char *METODOS_PAGAMENTOS[] = {"dinheiro", "debito", "credito", "deposito", "pix"};

const int QTD_TIPOS_TRANSACOES = sizeof(TIPOS_TRANSACOES) / sizeof(TIPOS_TRANSACOES[0]);
const int QTD_CATEGORIAS_ENTRADAS = sizeof(CATEGORIAS_ENTRADAS) / sizeof(CATEGORIAS_ENTRADAS[0]);
const int QTD_CATEGORIAS_SAIDAS = sizeof(CATEGORIAS_SAIDAS) / sizeof(CATEGORIAS_SAIDAS[0]);
const int QTD_METODOS_PAGAMENTOS = sizeof(METODOS_PAGAMENTOS) / sizeof(METODOS_PAGAMENTOS[0]);

// Limpa os buffer de \n e EOF
void limparBuffer() {
    int c;
     // Limpa o buffer descartando tudo até o Enter ('\n')
    while ((c = getchar()) != '\n' && c != EOF) {
        // Corpo vazio: apenas lê e joga fora os caracteres
    }
}

// diminui o texto, remove os acentos e valida se tem ao menos 3 letras
void lerNomeLimpo(const char mensagem[], char destino[], int tamanho_max) {
    int valido;

    do {
        valido = 1;
        printf("%s", mensagem);

        if (fgets(destino, tamanho_max, stdin) == NULL) {
            clearerr(stdin);
            valido = 0;
            continue;
        }

        if (strchr(destino, '\n') == NULL) {
            limparBuffer();
        }

        destino[strcspn(destino, "\r\n")] = '\0';

        int letras_validas = 0;
        int j = 0; // Índice de escrita (para compactar a string ao remover 2 bytes -> 1 byte)

        for (int i = 0; destino[i] != '\0'; i++) {
            unsigned char c = (unsigned char)destino[i];

            // 1. Verifica se é um caractere acentuado em UTF-8 (inicia com 0xC3)
            if (c == 0xC3 && destino[i + 1] != '\0') {
                unsigned char prox = (unsigned char)destino[i + 1];
                char sem_acento = '\0';

                // Mapeia maiúsculas e minúsculas acentuadas direto para ASCII minúsculo
                if ((prox >= 0x80 && prox <= 0x85) || (prox >= 0xA0 && prox <= 0xA5)) {
                    sem_acento = 'a'; // À, Á, Â, Ã, Ä, à, á, â, ã, ä
                } else if (prox == 0x87 || prox == 0xA7) {
                    sem_acento = 'c'; // Ç, ç
                } else if ((prox >= 0x88 && prox <= 0x8B) || (prox >= 0xA8 && prox <= 0xAB)) {
                    sem_acento = 'e'; // È, É, Ê, Ë, è, é, ê, ë
                } else if ((prox >= 0x8C && prox <= 0x8F) || (prox >= 0xAC && prox <= 0xAF)) {
                    sem_acento = 'i'; // Ì, Í, Î, Ï, ì, í, î, ï
                } else if (prox == 0x91 || prox == 0xB1) {
                    sem_acento = 'n'; // Ñ, ñ
                } else if ((prox >= 0x92 && prox <= 0x96) || (prox >= 0xB2 && prox <= 0xB6)) {
                    sem_acento = 'o'; // Ò, Ó, Ô, Õ, Ö, ò, ó, ô, õ, ö
                } else if ((prox >= 0x99 && prox <= 0x9C) || (prox >= 0xB9 && prox <= 0xBC)) {
                    sem_acento = 'u'; // Ù, Ú, Û, Ü, ù, ú, û, ü
                }

                if (sem_acento != '\0') {
                    destino[j++] = sem_acento;
                    letras_validas++;
                    i++; // Pula o segundo byte do acento
                    continue;
                }
            }

            // 2. Caractere comum (1 byte)
            if (!isspace(c)) {
                letras_validas++;
            }
            destino[j++] = (char)tolower(c);
        }

        // Fecha a nova string compactada
        destino[j] = '\0';

        if (letras_validas < 3) {
            printf("\nErro: O texto deve ter pelo menos 3 caracteres (sem contar espaços).\n\n");
            valido = 0;
        }

    } while (!valido);
}

// valida se o número digitado é um inteiro e repetir ate digitar um numero inteiro.
int repetirAteDigitarNumeroInteiro(const char mensagem[]) {
    char buffer[64];
    long entrada;
    int valido;

    do {
        valido = 1;
        printf("%s", mensagem);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            clearerr(stdin);
            valido = 0;
            continue;
        }

        if (strchr(buffer, '\n') == NULL) {
            limparBuffer();
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (buffer[0] == '\0' || isspace((unsigned char)buffer[0])) {
            printf("\nOpção digitada tem que ser um número inteiro. Digite novamente!!!\n");
            valido = 0;
            continue;
        }

        char *fim_leitura;
        errno = 0; // Reseta indicador de erro de limite numérico
        entrada = strtol(buffer, &fim_leitura, 10);

        // Verifica se sobrou texto (ex: "12abc", "12.5") OU se estourou o limite de um int
        if (*fim_leitura != '\0' || errno == ERANGE || entrada < INT_MIN || entrada > INT_MAX) {
            printf("\nOpção digitada tem que ser um número inteiro válido. Digite novamente!!!\n");
            valido = 0;
        }

    } while (!valido);

    return (int)entrada;
}

// valida se o número digitado é um float e repeti ate digitar um float
float repetirAteDigitarNumeroFloat(const char mensagem[]) {
    char buffer[64];
    float entrada;
    int valido;
    
    do {
        valido = 1;
        printf("\n%s", mensagem);

        if(fgets(buffer, sizeof(buffer), stdin) == NULL) { 
            valido = 0;
        } else {
            if(strchr(buffer, '\n') == NULL) {
                limparBuffer();
            }

            buffer[strcspn(buffer, "\r\n")] = '\0';

            int qtdSeparadores = 0;
            int i = 0;
            while(buffer[i] != '\0') {
                if(buffer[i] == ',') {
                    buffer[i] = '.';
                    qtdSeparadores++;
                } else if(buffer[i] == '.') {
                    qtdSeparadores++;
                }
                i++;
            }

            if(buffer[0] == '\0' || qtdSeparadores > 1) {
                printf("\nEntrada inválida! Digite apenas um número decimal.\n");
                valido = 0;
            } else {
                char *fimLeitura;
                entrada = strtof(buffer, &fimLeitura);

                if(*fimLeitura != '\0' || isspace((unsigned char) buffer[0])) {
                    printf("\nEntrada inválida! Não digite letras ou espaços junto ao número.\n");
                    valido = 0;
                }  else if (entrada == 0.0f) {
                    printf("\nO número não pode ser zero. Digite novamente!\n");
                    valido = 0;
                }
            }
        }
    } while(!valido);

    return entrada;
}

// retorna a mensagem do menu principal
char *obterMensagemMenuPrincipal() {
    return "\n========= MENU PRINCIPAL =========\n\n(1) Adicionar registro.\nOpção: ";
}

// retorna uma mensagem com as opções em forma de menu
char *criarMensagemMenu(const char* titulo, const char* opcoes[], int qtd_opcoes) {
    if (titulo == NULL || opcoes == NULL || qtd_opcoes <= 0) {
        return NULL;
    }

    // 1. Calcula o tamanho exato necessário para evitar estouro de buffer
    // Tamanho do título + '\n' após o título + '\0' final
    size_t tamanho_total = strlen(titulo) + 2; 

    for (int i = 0; i < qtd_opcoes; i++) {
        // Tamanho da opção + espaço para numeração e separador (ex: "10. " e " | " ou "\n")
        tamanho_total += strlen(opcoes[i]) + 15; 
    }

    // 2. Aloca a memória exata no heap
    char* mensagem = (char*)malloc(tamanho_total);
    if (mensagem == NULL) {
        return NULL; // Falha na alocação
    }

    // 3. Inicia a concatenação colocando o título e uma quebra de linha
    int offset = snprintf(mensagem, tamanho_total, "%s\n", titulo);
    if (offset < 0 || (size_t)offset >= tamanho_total) {
        free(mensagem);
        return NULL;
    }

    // 4. Itera pelas opções aplicando \n a cada 2 itens
    int i = 0;
    int erro = 0;
    while(i < qtd_opcoes && !erro) {
        // Verifica se é a segunda opção do par (índices ímpares: 1, 3, 5...) 
        // ou se é a última opção da lista
        int quebrar_linha = ((i + 1) % 2 == 0) || (i == qtd_opcoes - 1);
        
        // Define o separador: "\n" para fechar o par, ou "   " (espaços) entre a 1ª e a 2ª
        const char* separador = quebrar_linha ? "\n" : "   |   ";

        int escritos = snprintf(mensagem + offset, tamanho_total - offset, "(%d) %s%s", 
                                i + 1, opcoes[i], separador);

        // Proteção extra contra truncamento ou erro de escrita
        if (escritos < 0 || (size_t)escritos >= tamanho_total - offset) {
            erro = 1;
        } else {
            offset += escritos;
            i++;
        }
    }

    return mensagem;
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
