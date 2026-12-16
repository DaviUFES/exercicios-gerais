#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pacote.h"


struct pacote
{
    void *dado;
    int qtdElementos;
    int somaPacote;
    Type tipo;
};

/**
 * @brief Cria uma estrutura genérica e dinâmica que pode armazenar um pacote a ser transmitido
 *
 * @param type - Tipo do vetor genérico. Segue o Enum definido acima.
 * @param numElem A quantidade de elementos que serão armazenados no vetor
 *
 * @return O vetor genérico
 */
tPacote* CriaPacote(Type type, int numElem)
{
    tPacote *p = (tPacote*)malloc(sizeof(tPacote));
    if(p==NULL)
        return NULL;

    p->qtdElementos = numElem;
    p->tipo = type;
    p->somaPacote = 0;

    if(type == CHAR)
    {
        p->dado = (char*)malloc(sizeof(char)*(numElem+1));
    }
    else if (type == INT)
    {
        p->dado = (int*)malloc(sizeof(int)*numElem);
    }

    return p;
}

/**
 * @brief Destroi o vetor genérico (libera a memória alocada dinamicamente)
 *
 * @param pac - O vetor genérico que terá seu conteúdo liberado/destruído
 */
void DestroiPacote(tPacote* pac)
{
    if(pac!=NULL)
    {
        if(pac->dado!=NULL)
        {
            if(pac->tipo == INT)
                free((int*)pac->dado);
            if(pac->tipo == CHAR)
                free((char*)pac->dado);
        }
        free(pac);
    }
}

/**
 * @brief Lê o conteúdo do vetor genérico e salva no local adequado
 *
 * @param pac - O vetor genérico que terá seu conteúdo preenchido/lido
 */
void LePacote(tPacote* pac)
{
    printf("\nDigite o conteúdo do vetor/mensagem:");
    getchar();
    for(int i = 0; i<pac->qtdElementos; i++)
    {
        if(pac->tipo == CHAR)
        {
            scanf("%c", &((char*)pac->dado)[i]);
            if(((char*)pac->dado)[i] == '\n')
                ((char*)pac->dado)[i] = '\0';
        }
        else if (pac->tipo == INT)
        {
            scanf("%d", &((int*)pac->dado)[i]);
        }
    }
    
}

/**
 * @brief Busca uma conta na agencia que possui um id específico
 *
 * @param pac - O vetor genérico que terá seu conteúdo impresso em tela
 */
void ImprimePacote(tPacote* pac)
{

    CalculaSomaVerificacaoPacote(pac);
    printf("%d ", pac->somaPacote);

    for (int i = 0; i <pac->qtdElementos; i++)
    {
        if(pac->tipo == CHAR)
        {
            printf("%c", ((char*)pac->dado)[i]);
        }
        else if (pac->tipo == INT)
        {
            printf("%d ", ((int*)pac->dado)[i]);
        }
    }
    printf("\n");
}

/**
 * @brief Calcula a soma de verificacao de um pacote e a armazena internamente
 *
 * @param pac - O vetor genérico que terá sua soma de verificacao calculada
 */
void CalculaSomaVerificacaoPacote(tPacote* pac)
{
    pac->somaPacote = 0;
    for (int i = 0; i <pac->qtdElementos; i++)
    {
        if(pac->tipo == CHAR)
        {
            pac->somaPacote += (int)((char*)pac->dado)[i]; 
        }
        else if (pac->tipo == INT)
        {
            pac->somaPacote += ((int*)pac->dado)[i];
        }
    }
}
