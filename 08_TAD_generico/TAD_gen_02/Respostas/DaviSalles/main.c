#include <stdio.h>
#include <stdlib.h>
#include "gerenciadorpacotes.h"
#include "pacote.h"


int main(int argc, char const *argv[])
{
    tGerenciador *g = CriaGerenciador();
    int opcao;

    printf("tad_gen_02\n");

    const char *menu = 
    "\nEscolha uma opcao:\n"
    "\t(1) Cadastrar um novo pacote\n"
    "\t(2) Imprimir um pacote específico\n"
    "\t(3) Imprimir todos os pacotes e sair\n";
    

    printf("%s", menu);
    while(scanf("%d", &opcao)==1 && opcao!=3)
    {
        if(opcao == 1)
        {
            tPacote *p;
            int tipo, nElementos;
            printf("Digite o tipo (0-char, 1-int) e o numero de elementos do pacote/mensagem: ");
            scanf("%d %d", &tipo, &nElementos);
            if(tipo == 1 || tipo == 0)
            {
                Type t = (tipo == 0) ? CHAR : INT;
                p = CriaPacote(t, nElementos);
                LePacote(p);
                AdicionaPacoteNoGerenciador(g, p);
            }
            else
            {
                printf("\nDigite um tipo valido!");
            }
            
            
        }
        if(opcao == 2)
        {
            int indice;
            scanf("%d", &indice);
            ImprimirPacoteNoIndice(g, indice);
        }
        if(opcao != 1 && opcao!=2)
        {
            printf("Escolha uma opcao valida para o menu!");
        }

        printf("%s", menu);
    }

    ImprimirTodosPacotes(g);
    DestroiGerenciador(g);
    return 0;
}
