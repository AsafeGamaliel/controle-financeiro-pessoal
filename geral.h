// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef GERAL_H
#define GERAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

extern const char* TIPOS_TRANSACOES[];
extern const char* CATEGORIAS[];
extern const char* METODOS_PAGAMENTOS[];

extern const int QTD_TIPOS_TRANSACOES;
extern const int QTD_CATEGORIAS;
extern const int QTD_METODOS_PAGAMENTOS;

#define TAM_NOME 40
#define TAM_DESCRICAO 160

// Limpa os buffer de \n e EOF
void limparBuffer();

//  diminui o texto, remove os acentos e valida se tem ao menos 3 letras
void lerNomeLimpo(const char mensagem[], char destino[], int tamanho_max);

// valida se o número digitado é um inteiro e repetir ate digitar um numero inteiro.
int repetirAteDigitarNumeroInteiro(const char mensagem[]);

// valida se o número digitado é um float e repete ate digitar um numero float
float repetirAteDigitarNumeroFloat(const char mensagem[]);

// retorna a mensagem do menu
char *obterMensagemMenuPrincipal();

// retorna uma mensagem com as opções em forma de menu
char* criarMensagemMenu(const char* titulo, const char *opcoes[], int qtd_opcoes);

// Retorna a posição em BYTES correspondente ao N-ésimo caractere visível
int obterIndiceByte(const char *str, int posVisivel);

// Conta quantos caracteres visíveis existem na string UTF-8
int contarCaracteresVisiveis(const char *str);

// Deixa string mais compacto e formatadas na impressão
void imprimirTextoLimpo(const char *texto, int limite);

// decide quais sao os filtros de imprimir
void escolherFiltros(int *filtroTipoTransacao, int *filtroCategoria, int *filtroMetodoPagamento, float *filtroValorMinimo);

// exibi os nomes dos campos dos registros, com o nome da categoria como titulo de divisão
void exibirCamposListaMensal();

// Verifica se 'busca' (já minúscula e sem acento) existe dentro de 'textoOriginal'
int contemTextoIgnorandoCaso(const char *textoOriginal, const char *busca);

#endif