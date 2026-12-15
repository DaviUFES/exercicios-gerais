#include <stdio.h>
#include <stdlib.h>
#include "tadgen.h"


int main(int argc, char const *argv[])
{
    tGeneric *g;
    int tipo, nElementos;

    printf("tad_gen_01\n");
    printf("Digite o tipo e numero de elementos: ");
    scanf("%d %d", &tipo, &nElementos);
    g = CriaGenerico(tipo, nElementos);

    LeGenerico(g);
    ImprimeGenerico(g);
    DestroiGenerico(g);

    return 0;
}
