#include <stdio.h>
#include <stdlib.h>
#include "imagem.h"


int main(int argc, char const *argv[])
{
    char caminho[100];
    scanf("%s", caminho);
    Imagem *i = LerImagem(caminho);
    printf("Numero de bytes lidos: %d\n", ObterNumeroBytesLidos(i));
    ImprimirImagem(i);
    DestruirImagem(i);
    
    return 0;
}
