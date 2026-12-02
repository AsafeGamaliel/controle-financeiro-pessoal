// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "data.h"

// Valida os dados, cria uma data e a retorna
Data criarData() {
    Data data;

    int dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-31]: ", 1, 31, 0, NULL);
    int mes = validarNumeroInteiroNoIntervalo("Digite o mês do registro [1-12]: ", 1, 12, 0, NULL);
    int ano = validarNumeroInteiroNoIntervalo("Digite o ano do registro [2020-2030]: ", 2020, 2030, 0, NULL);

    dia = validarDia(dia, mes, ano);

    data.dia = dia;
    data.mes = mes;
    data.ano = ano;

    return data;
}

// Validar dia válido (mês e ano bissexto)
int validarDia(int dia, int mes, int ano) {
    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Vai verificar se for passado um dia dentro do intervalo de 1 a 31 que ultrapassa os dias do mes na vida real
    // Caso algum dado não bata, vai ser refeito a validação de número inteiro com um novo intervalo
    if(mes == 2) { // verifica se é fevereiro
        if(isAnoBissexto(ano) && dia > 29) { // verifica se é ano que tem um dia a mais
            printf("\nRefazendo a validação do dia: o mês de feveiro tem somente 29 dias, em ano bissexto.\n\n");
            dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-29]: ", 1, 29, 0, NULL);
        } else if(!isAnoBissexto(ano) && dia > 28) { // verifica se é um ano normal
            printf("\nRefazendo a validação do dia: o mês de feveiro tem somente 28 dias.\n\n");
            dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-28]: ", 1, 28, 0, NULL);
        }
    } else if(dia == 31 && dia != diasPorMes[mes - 1]) { // vai verificar se os dias 31 são dos meses que tem 31 dias
        printf("\nRefazendo a validação do dia: o mês %d tem somente 30 dias.\n\n", mes);
        dia = validarNumeroInteiroNoIntervalo("Digite o dia do registro [1-30]: ", 1, 30, 0, NULL);
    }

    return dia;
}

// Validar ano bissexto
int isAnoBissexto(int ano) {
    int isDivisivelPor4 = ano % 4 == 0;
    int isDivisivelPor100 = ano % 100 == 0;
    int isDivisivelPor400 = ano % 400 == 0;

    return isDivisivelPor4 && (!isDivisivelPor100 || isDivisivelPor400);
}

// Compara duas datas e questiona se novo tem data menor do que a anterior
int isDataNovaMenor(Data dataAnterior, Data dataNova) {
    if(dataAnterior.ano != dataNova.ano) {
        return dataNova.ano < dataAnterior.ano;
    }

    if(dataAnterior.mes != dataNova.mes) {
        return dataNova.mes < dataAnterior.mes;
    }

    return dataNova.dia < dataAnterior.dia;
}
