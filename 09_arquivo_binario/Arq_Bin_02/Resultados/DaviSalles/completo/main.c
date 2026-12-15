#include <stdio.h>
#include <stdlib.h>
#include "base_alunos.h"


int main(int argc, char const *argv[])
{
    
    tBaseAlunos *ba = CriarBaseAlunos();
    char nomeArquivo[100];

    scanf("%s", nomeArquivo);
    LerBaseAlunos(ba, nomeArquivo);
    printf("Coeficiente de Rendimento Medio da base de alunos: %.2f", GetCoeficienteRendimentoMedioBaseAlunos(ba));
    DestruirBaseAlunos(ba);


    return 0;
}
