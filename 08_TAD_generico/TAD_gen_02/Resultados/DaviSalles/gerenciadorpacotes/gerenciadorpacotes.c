
#include <stdio.h>
#include <stdlib.h>
#include "gerenciadorpacotes.h"

struct gerenciadorpacotes
{
    int nPacotes;
    tPacote **pacotes;
};

/**
 * @brief Cria uma TAD que gerencia pacotes. O pacote é um TAD genérico.
 *
 *
 * @return O gerenciador de pacotes
 */
tGerenciador* CriaGerenciador()
{
    tGerenciador *g = (tGerenciador*)malloc(sizeof(tGerenciador));
    if(g==NULL)
        return NULL;

    g->nPacotes = 0;
    g->pacotes = NULL;

    return g;
}

/**
 * @brief Adiciona um pacote ao gerenciador de pacotes.
 *
 * @param geren O gerenciador de pacotes que armazenará o pacote 
 * @param pac O pacote que queremos adicionar no gerenciador.
 *
 */
void AdicionaPacoteNoGerenciador(tGerenciador* geren, tPacote* pac)
{
    geren->nPacotes++;
    geren->pacotes = (tPacote**)realloc(geren->pacotes, sizeof(tPacote*)*geren->nPacotes);
    geren->pacotes[geren->nPacotes-1] = pac;
}


/**
 * @brief Destrói um gerenciador de pacotes
 *
 * @param geren O gerenciador de pacotes que será destruído (memória liberada)
 *
 */
void DestroiGerenciador(tGerenciador* geren)
{
    if(geren!=NULL)
    {
        if(geren->pacotes!=NULL)
        {
            for(int i = 0; i<geren->nPacotes; i++)
            {
                DestroiPacote(geren->pacotes[i]);
            }
            free(geren->pacotes);
        }
        free(geren);
    }
}

/**
 * @brief Imprime um pacote específico do gerenciador de pacotes.
 *
 * @param geren - O gerenciador de pacotes que terá um pacote impresso
 * @param idx - O índice do pacote a ser impresso (começa em zero!)
 *
 */
void ImprimirPacoteNoIndice(tGerenciador* geren, int idx)
{
    ImprimePacote(geren->pacotes[idx]);
}


/**
 * @brief Imprime todos os pacotes de um gerenciador de pacotes
 *
 * @param geren O gerenciador de pacotes que terá seus pacotes impressos
 *
 */
void ImprimirTodosPacotes(tGerenciador* geren)
{
    for(int i = 0; i<geren->nPacotes; i++)
    {
        ImprimePacote(geren->pacotes[i]);
    }
}
