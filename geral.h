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


// Apenas declara que esses vetores existem em algum lugar do projeto
extern const char* TIPOS_TRANSACOES[];
extern const char* CATEGORIAS_ENTRADAS[];
extern const char* CATEGORIAS_SAIDAS[];
extern const char* METODOS_PAGAMENTOS[];

// Se você usa macros de quantidade, defina os números fixos ou constantes aqui:
extern const int QTD_TIPOS_TRANSACOES;
extern const int QTD_CATEGORIAS_ENTRADAS;
extern const int QTD_CATEGORIAS_SAIDAS;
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

// Deixa string mais compacto e formatadas na impressão
void imprimirTextoLimpo(const char *texto, int limite);

#endif