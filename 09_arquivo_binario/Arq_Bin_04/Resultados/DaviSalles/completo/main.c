#include <stdio.h>
#include <stdlib.h>
#include "histograma.h"
#include "imagem.h"


int main(int argc, char const *argv[])
{
    Imagem *i;
    Histograma *h;
    char caminho[100];
    int nIntervalos;

    scanf("%s %d", caminho, &nIntervalos);
    i = LerImagem(caminho);
    h = CalcularHistograma(i, nIntervalos);
    MostrarHistograma(h);

    DestruirHistograma(h);
    DestruirImagem(i);

    return 0;
}
