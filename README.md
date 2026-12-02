# TEMA: controle-financeiro-pessoal
Projeto de controle financeiro pessoal, utilizando a linguagem C em modo texto. O programa vai registrar entradas e saída de dinheiro, fazer relatórios através de um menu que permite o usuário adicionar, lista, procurar, alterar  e remover algum item da lista financeira (como fosse uma planilha de controle de gastos pessoais).

# COMO COMPILAR E EXECUTAR, ATÉ ENTRADA DE DADOS:
# WINDOW:

#como compilar e rodar um arquivo:
gcc ./financas.c -o ./financas.exe & financas.exe 

#como compilar e rodar com um arquivo de entrada:
gcc ./financas.c -o ./financas.exe & financas.exe < entrada.txt > saida.txt

#compila temporariamente e cria o executavel de financas.c
gcc -Wall -Wextra -std=c99 financas.c lista.c no.c registro.c data.c geral.c -o financas.exe && financas.exe

# LINUX:

#como compilar e rodar um arquivo:
gcc ./financas.c -o ./financas && ./financas

#como compilar e rodar com um arquivo de entrada:
gcc ./financas.c -o ./financas && ./financas < entrada.txt

#compila temporariamente e cria o executavel de financas.c
gcc -Wall -Wextra -std=c99 financas.c lista.c no.c registro.c data.c geral.c -o financas && financas


# Funcionalidades
(1) Adicionar registro.
(2) Listar registros.
(3) Buscar registros por nome.
(4) Buscar registros por posicao.
(5) Alterar registros.
(6) Remover registros.
(7) Listar registros por categoria.
(8) Listar registros por categoria no mês.
(9) Listar o valor maior, menor e média do registro.
(10) Listar registros por valor mínimo.
(0) Sair.

# Divisão de tarefas:

Asafe: propois o tema, criou a base da lista (o que ia ter).
Vinicius: avaliou, e refinou o código.

Os dois foram implementando juntos.

# Uso de IA
criar arquivo de entrada.txt e tirar duvidas sobre o código.

