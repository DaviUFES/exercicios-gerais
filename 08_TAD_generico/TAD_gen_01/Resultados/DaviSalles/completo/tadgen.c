#include <stdio.h>
#include <stdlib.h>
#include "tadgen.h"


struct generic
{
    Type tipo;
    int nElementos;
    void *elemento;
};

/**
 * @brief Cria uma estrutura genérica e dinâmica que pode armazenar tanto inteiros quanto floats
 *
 * @param type - Tipo do vetor genérico. Segue o Enum definido acima.
 * @param numElem A quantidade de elementos que serão armazenados no vetor
 *
 * @return O vetor genérico
 */
tGeneric* CriaGenerico(Type type, int numElem)
{
    tGeneric *g = (tGeneric*)malloc(sizeof(tGeneric));

    g->nElementos = numElem;
    g->tipo = type;

    if(type == INT)
    {
        g->elemento = (int*)malloc(sizeof(int)*numElem);
    }
    else if(type == FLOAT)
    {
        g->elemento = (float*)malloc(sizeof(float)*numElem);
    }

    return g;
}

/**
 * @brief Destroi o vetor genérico (libera a memória alocada dinamicamente)
 *
 * @param gen - O vetor genérico que terá seu conteúdo liberado/destruído
 */
void DestroiGenerico(tGeneric* gen)
{
    if(gen!=NULL)
    {
        if(gen->elemento!=NULL)
            if(gen->tipo == INT)
                free((int*)gen->elemento);
            else if(gen->tipo == FLOAT)
                free((float*)gen->elemento);
        free(gen);
    }
}

/**
 * @brief Lê o conteúdo do vetor genérico e salva no local adequado
 *
 * @param gen - O vetor genérico que terá seu conteúdo preenchido/lido
 */
void LeGenerico(tGeneric* gen)
{

    printf("\nDigite o vetor:\n");

    if(gen->tipo==INT)
    {
        for(int i = 0; i<gen->nElementos; i++)
        {
            scanf("%d", &((int*)gen->elemento)[i]);
        }
    }
    else if (gen->tipo == FLOAT)
    {
        for(int i = 0; i<gen->nElementos; i++)
        {
            scanf("%f",&((float*)gen->elemento)[i]);
        }
    }
    
}

/**
 * @brief Busca uma conta na agencia que possui um id específico
 *
 * @param gen - O vetor genérico que terá seu conteúdo impresso em tela
 */
void ImprimeGenerico(tGeneric* gen)
{
    if(gen->tipo == INT)
    {
        for(int i = 0; i<gen->nElementos; i++)
        {
            printf("%d ",((int*)gen->elemento)[i]);
        }
    }
    else if (gen->tipo == FLOAT)
    {
        for(int i = 0; i<gen->nElementos; i++)
        {
            printf("%.2f ", ((float*)gen->elemento)[i]);
        }
    }
}

