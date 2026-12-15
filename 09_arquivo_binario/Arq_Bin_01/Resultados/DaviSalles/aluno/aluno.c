#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"

struct aluno
{
    char nome[100];
    char dtNasc[100];
    char cursoUfes[100];
    char periodoIngresso[100];
    int percConclusao;
    float CRA;
};

Aluno** CriaVetorAlunos(int numeroAlunos)
{
    Aluno **a = (Aluno**)malloc(sizeof(Aluno*)*numeroAlunos);

    return a;
}

Aluno* CriaAluno(char *nome, char *dtNasc, char *cursoUfes, char* periodoIngresso, int percConclusao, float CRA)
{
    Aluno *a = (Aluno*)malloc(sizeof(Aluno));

    strcpy(a->nome, nome);
    strcpy(a->dtNasc, dtNasc);
    strcpy(a->cursoUfes, cursoUfes);
    strcpy(a->periodoIngresso, periodoIngresso);
    a->percConclusao = percConclusao;
    a->CRA = CRA;

    return a;
}

void LeAlunos(Aluno** vetorAlunos, int numeroAlunos)
{
    char nome[100], dtNasc[100], cursoUfes[100], periodoIngresso[100];
    int percConclusao = 0;
    float CRA = 0.0;
    for(int i = 0; i<numeroAlunos; i++)
    {
        scanf(" %[^\n]", nome);
        scanf(" %[^\n]", dtNasc);
        scanf(" %[^\n]", cursoUfes);
        scanf(" %[^\n]", periodoIngresso);
        scanf("%d", &percConclusao);
        scanf("%f", &CRA);

        vetorAlunos[i] = CriaAluno(nome, dtNasc, cursoUfes, periodoIngresso, percConclusao, CRA);
    }
}

void LiberaAlunos(Aluno** alunos, int numeroAlunos)
{
    if(alunos != NULL)
    { 
        for(int i = 0; i<numeroAlunos; i++)
        {
            free(alunos[i]);
        }
        free(alunos);
    }
}

void SalvaAlunosBinario(Aluno **alunos, char *fileName, int numeroAlunos)
{
    int qtdBytes = 0;
    int tamanhoString;

    FILE *f = fopen(fileName, "wb");

    qtdBytes = sizeof(int)*fwrite(&numeroAlunos,sizeof(int), 1, f);


    for(int i = 0; i<numeroAlunos; i++)
    {
        tamanhoString = strlen(alunos[i]->nome);
        qtdBytes += (fwrite(&tamanhoString, sizeof(int), 1, f)*sizeof(int));
        qtdBytes += fwrite(alunos[i]->nome, sizeof(char), tamanhoString,f);

        tamanhoString = strlen(alunos[i]->dtNasc);
        qtdBytes += (fwrite(&tamanhoString, sizeof(int), 1, f)*sizeof(int));
        qtdBytes += fwrite(alunos[i]->dtNasc, sizeof(char), tamanhoString,f);

        tamanhoString = strlen(alunos[i]->cursoUfes);
        qtdBytes += (fwrite(&tamanhoString, sizeof(int), 1, f)*sizeof(int));
        qtdBytes += fwrite(alunos[i]->cursoUfes, sizeof(char), tamanhoString,f);

        tamanhoString = strlen(alunos[i]->periodoIngresso);
        qtdBytes += (fwrite(&tamanhoString, sizeof(int), 1, f)*sizeof(int));
        qtdBytes += fwrite(alunos[i]->periodoIngresso, sizeof(char), tamanhoString,f);

        qtdBytes += (fwrite(&(alunos[i]->percConclusao), sizeof(int), 1, f)*sizeof(int));

        qtdBytes += (fwrite(&(alunos[i]->CRA), sizeof(float),1,f)*sizeof(float));
    }

    printf("Numero de bytes salvos: %d\n", qtdBytes);
    fclose(f);
}

void CarregaAlunosBinario(Aluno **alunos, char *fileName)
{
    FILE *f = fopen(fileName, "rb");

    char nome[100], dtNasc[100], cursoUfes[100], periodo[100];
    int percConclusao;
    float CRA;
    int qtdAlunos, tam;

    fread(&qtdAlunos, sizeof(int), 1, f);

    for(int i = 0; i<qtdAlunos; i++)
    {

        /*
        memset(nome, 0, 100);
        memset(dtNasc, 0, 100);
        memset(cursoUfes, 0, 100);
        memset(periodo, 0, 100);
        */

        fread(&tam, sizeof(int), 1, f);
        fread(nome, sizeof(char), tam, f);
        nome[tam] = '\0';

        fread(&tam, sizeof(int), 1, f);
        fread(dtNasc, sizeof(char), tam, f);
        dtNasc[tam] = '\0';

        fread(&tam, sizeof(int), 1, f);
        fread(cursoUfes, sizeof(char), tam, f);
        cursoUfes[tam] = '\0';

        fread(&tam, sizeof(int), 1, f);
        fread(periodo, sizeof(char), tam, f);
        periodo[tam] = '\0';

        fread(&percConclusao, sizeof(int), 1, f);

        fread(&CRA, sizeof(float), 1, f);

        alunos[i] = CriaAluno(nome, dtNasc, cursoUfes, periodo, percConclusao, CRA);
    }


    fclose(f);
}

void ImprimeAlunos(Aluno** alunos, int numeroAlunos)
{

    for(int i = 0; i<numeroAlunos; i++)
    {
        printf("Aluno %d:\n", i);
        printf("Nome: %s\n", alunos[i]->nome);
        printf("Data Nascimento: %s\n",alunos[i]->dtNasc);
        printf("Curso: %s\n", alunos[i]->cursoUfes);
        printf("Periodo Ingresso: %s\n", alunos[i]->periodoIngresso);
        printf("%% Conclusao do Curso: %d\n", alunos[i]->percConclusao);
        printf("CRA: %.2f\n", alunos[i]->CRA);
    }
}
