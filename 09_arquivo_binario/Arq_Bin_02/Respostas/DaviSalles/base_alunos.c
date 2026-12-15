#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "base_alunos.h"
#include "aluno.h"

/**
 * @brief Estrutura para representar uma base de alunos.
 */
struct BaseAlunos
{
    tAluno **alunos;
    int qtd;
};

/**
 * @brief Função para criar uma nova base de alunos.
 * 
 * @return Um ponteiro para a base de alunos recém-criada. Se houver erro na alocação de memória, o programa é encerrado.
 */
tBaseAlunos* CriarBaseAlunos()
{
    tBaseAlunos *ba = (tBaseAlunos*)malloc(sizeof(tBaseAlunos));
    if(ba == NULL)
        return NULL;
    
    ba->alunos = NULL;
    ba->qtd = 0;


    return ba;
}

/**
 * @brief Função para destruir uma base de alunos.
 * 
 * @param baseAlunos A base de alunos a ser destruída.
 */
void DestruirBaseAlunos(tBaseAlunos* baseAlunos)
{
    if(baseAlunos!=NULL)
    {
        if(baseAlunos->alunos!=NULL)
        {
            for(int i = 0; i<baseAlunos->qtd; i++)
                DestruirAluno(baseAlunos->alunos[i]);
        }
        free(baseAlunos->alunos);
        free(baseAlunos);
    }
}

/**
 * @brief Função para ler uma base de alunos de um arquivo binário.
 * 
 * @param baseAlunos A base de alunos para ler o arquivo.
 * @param nomeArquivo O nome do arquivo a ser lido.
 */
void LerBaseAlunos(tBaseAlunos* baseAlunos, char* nomeArquivo)
{
    int qtdAlunos = 0;
    FILE *f = fopen(nomeArquivo, "rb");

    fread(&qtdAlunos, sizeof(int), 1, f);

    baseAlunos->qtd = qtdAlunos;
    baseAlunos->alunos = (tAluno**)malloc(sizeof(tAluno*)*qtdAlunos);

    for(int i = 0; i<qtdAlunos; i++)
    {
        baseAlunos->alunos[i] = LeAluno(f);
    }
    fclose(f);
}

/**
 * @brief Função para obter o coeficiente de rendimento médio de uma base de alunos.
 * 
 * @param baseAlunos A base de alunos para obter o coeficiente de rendimento médio.
 * @return O coeficiente de rendimento médio da base de alunos.
 */
float GetCoeficienteRendimentoMedioBaseAlunos(tBaseAlunos* baseAlunos)
{
    float coeficienteMedio = 0.0;
    for(int i = 0; i<baseAlunos->qtd; i++)
    {
        coeficienteMedio += GetCoeficienteRendimentoAluno(baseAlunos->alunos[i]);
    }
    coeficienteMedio = coeficienteMedio/baseAlunos->qtd;

    return coeficienteMedio;
}
