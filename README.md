# Sistema de Gestão Financeira Pessoal em C

**Autores:** Asafe Gamaliel da Silva (AQ3045391) e Vinícius Pereda (AQ3046419)

## Objetivo
Este projeto é um sistema de controle financeiro pessoal desenvolvido em linguagem C para rodar via terminal. O objetivo é permitir que o usuário organize, filtre e analise suas entradas e saídas financeiras ao longo dos anos, garantindo persistência de dados em arquivo externo e gerenciamento dinâmico de memória.

## Como funciona (Resumo)
O sistema organiza os dados em uma estrutura hierárquica de **listas simplesmente encadeadas**:
1. **Lista de Anos (`ListaPlanilhas`):** Armazena as planilhas anuais ordenadas cronologicamente.
2. **Vetor de Meses (`Planilha`):** Cada ano possui 12 listas mensais (Janeiro a Dezembro).
3. **Lista de Registros (`Lista`):** Cada mês guarda os lançamentos financeiros ordenados pelo dia.

* **Persistência:** Ao iniciar, o programa carrega os lançamentos salvos em `registros.txt`. Ao encerrar (opção `0`), todas as alterações são gravadas novamente no arquivo e a memória alocada dinamicamente é liberada.
* **Funcionalidades:** Adicionar registros com validação de data (incluindo anos bissextos), listar com múltiplos filtros combinados (ano, mês, tipo, categoria, pagamento e valor mínimo), buscar por nome, alterar dados (com realocação automática se a data mudar), remover registros e gerar relatórios consolidados e estatísticas.

## Como Compilar e Executar

Certifique-se de ter o compilador **GCC** instalado e todos os arquivos `.c` e `.h` na mesma pasta.

### 1. Compilação
Abra o terminal na pasta do projeto e execute:
```bash
gcc main.c geral.c data.c registro.c lista.c planilha.c listaPlanilha.c -o financas
gcc -Wall -Wextra -std=c99 financas.c listaPlanilha.c noPlanilha.c planilha.c lista.c no.c registro.c data.c geral.c -o financas.exe && financas.exe
```

### 2. Execução Interativa
* **Linux / macOS:**
  ```bash
  ./financas
  ```
* **Windows (CMD ou PowerShell):**
  ```cmd
  financas.exe
  ```

### 3. Execução Automatizada (Teste com `entrada.txt`)
Caso queira testar o sistema automaticamente utilizando o arquivo de entradas pré-definidas:
* **Linux / macOS / Git Bash:**
  ```bash
  ./financas < entrada.txt
  ```
* **Windows (CMD):**
  ```cmd
  financas.exe < entrada.txt
  ```
* **Windows (PowerShell):**
  ```powershell
  Get-Content entrada.txt | .\financas.exe
  ```
