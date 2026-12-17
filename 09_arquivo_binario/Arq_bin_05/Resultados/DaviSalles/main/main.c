#include <stdio.h>
#include <stdlib.h>
#include "produto.h"
#include "estabelecimento.h"


int main(int argc, char const *argv[])
{
    tEstabelecimento *e = CriaEstabelecimento();
    LeEstabelecimento(e);
    ImprimeProdutosEmFaltaEstabelecimento(e);
    DestroiEstabelecimento(e);
    
    return 0;
}
