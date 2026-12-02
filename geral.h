// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#ifndef GERAL_H
#define GERAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAM_NOME 40
#define TAM_RESUMO 160

#define CATEGORIAS_ENTRADAS {"salario", "presente", "freelancer", "devolucao", "emprestimo"}
#define CATEGORIAS_SAIDAS {"mercado", "saude", "presente", "transporte", "restaurante", "necessidade", "boleto"}
#define TIPOS_PAGAMENTOS {"dinheiro", "debito", "credito a vista", "credito parcelado", "deposito", "pix"}

#define QTD_CATEGORIAS_ENTRADAS 5
#define QTD_CATEGORIAS_SAIDAS 7
#define QTD_TIPOS_PAGAMENTOS 6

// Limpa os buffer de \n e EOF
void limparBuffer();

// adiciona as string em minusculo
void lerStringMinuscula(char *destino, int tamanho);

// copia as string de um vetor de string para outro
void copiarCategorias(char destino[][TAM_NOME], const char origem[][TAM_NOME], int qtd);

// pedi um número com a mensagem, valida se é inteiro dentro do intervalo e retorna o valor
int validarNumeroInteiroNoIntervalo(const char mensagem[], int inicio, int final, int opcaoMenu, const char opcoes[][TAM_NOME]);

// valida se o número digitado é um float
float validarNumeroFloat(const char mensagem[]);

// escolhe qual menu exibir
void exibirMenu(const char mensagem[], int opcao, const char opcoes[][TAM_NOME], int qtdOpcoes);

// Exibir menu principal
void exibirMenuPrincipal();

// Exibe um menu de opções: categorias (entrada/saida) e tipo de pagamento
void exibirMenuOpcoes(const char mensagem[], const char opcoes[][TAM_NOME], int qtdOpcoes);

// Deixa string mais compacto e formatadas na impressão
void imprimirTextoLimpo(const char *texto, int limite);

#endif