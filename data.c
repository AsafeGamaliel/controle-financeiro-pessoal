// Nome: Asafe Gamaliel da Silva --- Matrícula: AQ3045391
// Nome: Vinícius Pereda --- Matrícula: AQ3046419
#include "data.h"

// Validar dia válido (mês e ano bissexto)
int validarDia(int dia, int mes, int ano) {
    switch (mes){
            case 1:case 3:case 5:case 7:case 8:case 10:case 12:
                if(dia < 1 || dia > 31) dia = -1;
                break;
            case 4:case 6:case 9:case 11:
                if(dia < 1 || dia > 30) dia = -1;
                break;
            case 2:
                if(dia < 1 || (isAnoBissexto(ano) && dia > 29) || (!isAnoBissexto(ano) && dia > 28)) dia = -1;
                break;
            default:
                printf("\nERRO: %d mês fora do escopo de 1 a 12.", mes);
                break;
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
