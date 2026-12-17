#include <stdio.h>
#include <stdlib.h>
#include "lista_contato.h"
#include "contato.h"


int main(int argc, char const *argv[])
{
    char caminho[100];
    tListaContato *l = CriarListaContato();

    printf("Digite o caminho do arquivo binario para leitura:\n");

    if(scanf("%s\n", caminho)==1)
    {
        CarregarListaContato(l,caminho);
    }


    const char *menu = "1 - Cadastrar contato\n"
    "2 - Remover contato\n"
    "3 - Realizar busca\n"
    "4 - Exibir todos os contatos\n"
    "0 - Sair da lista de contatos\n";

    const char *menu_busca = "\n1 - Buscar pelo nome\n"
    "2 - Buscar pelo numero de telefone\n";

    int opcao;

    printf("%s", menu);
    while(scanf("%d\n",&opcao)==1 && opcao!=0)
    {
        printf("Opcao escolhida:\n");
        if(opcao==1)
        {
            tContato *c = LeContato();
            AdicionarContatoListaContato(l, c);
        }
        if(opcao==2)
        {
            RemoverContatoListaContato(l);
        }
        if(opcao==3)
        {
            int opcao_busca;
            printf("%s", menu_busca);
            scanf("%d\n", &opcao_busca);
            if(opcao_busca==1)
                BuscarPorNomeListaContato(l);
            else if(opcao_busca==2)
                BuscarPorNumeroTelefoneListaContato(l);
        }
        if(opcao==4)
        {
            ImprimirListaContato(l);
        }

        printf("%s", menu);
    }

    printf("Opcao escolhida:\n");
    printf("Digite o caminho do arquivo binario para escrita:\n");
    if (scanf("%[^\n]\n", caminho) == 1)
    {
        SalvarListaContato(l, caminho);
    }

    DestruirListaContato(l);

    return 0;
}
