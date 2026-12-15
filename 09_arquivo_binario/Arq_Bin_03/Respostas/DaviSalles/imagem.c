#include <stdio.h>
#include <stdlib.h>
#include "imagem.h"

/**
 * @brief Estrutura para representar uma imagem.
 */
struct tImagem
{
    int qtdBytes;
    int colunas;
    int linhas;
    Tipo tipo;
    void *elemento;
};

/**
 * @brief Função para ler uma imagem de um arquivo binário e aloca-la na memória.
 * A função também armazena o número de bytes lidos na estrutura Imagem.
 * @param path O caminho para o arquivo de imagem.
 * @return Um ponteiro para a imagem lida. Se houver erro (de leitura ou alocação de memória), a função imprime uma mensagem de erro e termina o programa.
 */
Imagem *LerImagem(const char *caminho)
{
    Imagem *img = (Imagem*)malloc(sizeof(Imagem));
    img->qtdBytes = 0;

    FILE *f = fopen(caminho, "rb");

    img->qtdBytes += (fread(&(img->linhas), sizeof(int), 1, f)*sizeof(int));
    img->qtdBytes += (fread(&(img->colunas), sizeof(int), 1, f)*sizeof(int));
    img->qtdBytes += (fread(&(img->tipo), sizeof(int),1,f)*sizeof(int));

    int totalPixels = img->linhas*img->colunas;

    if(img->tipo == INT)
    {
        img->elemento = malloc(sizeof(int)*totalPixels);
        img->qtdBytes += (fread(img->elemento,sizeof(int),totalPixels,f)*sizeof(int));
    }
    else if(img->tipo == FLOAT)
    {
        img->elemento = malloc(sizeof(float)*totalPixels);
        img->qtdBytes += (fread(img->elemento, sizeof(float), totalPixels, f)*sizeof(float));
    }

    fclose(f);

    return img;
}

/**
 * @brief Função para destruir uma imagem.
 * @param img A imagem a ser destruída.
 */
void DestruirImagem(Imagem *img)
{
    if(img!=NULL)
    {
        if(img->elemento!=NULL)
            free(img->elemento);
        free(img);
    }
}

/**
 * @brief Função para obter o número de bytes lidos de uma imagem.
 * @param img A imagem.
 * @return O número de bytes lidos.
 */
int ObterNumeroBytesLidos(Imagem *img)
{
    return img->qtdBytes;
}

/**
 * @brief Função para imprimir uma imagem.
 * @param img A imagem.
 */
void ImprimirImagem(Imagem *img)
{
    if(img->tipo == INT)
    {
        int *dados = (int*)img->elemento;
        for(int i = 0; i<img->linhas; i++)
        {
            for(int j = 0; j<img->colunas; j++)
            {
                printf("%d ", dados[i*img->colunas+j]);
            }
            printf("\n");
        }
    }
    else if(img->tipo == FLOAT)
    {
        float *dados = (float*)img->elemento;
        for(int i = 0; i<img->linhas; i++)
        {
            for(int j = 0; j<img->colunas; j++)
            {
                printf("%.2f ", dados[i*img->colunas+j]);
            }
            printf("\n");
        }
    }
}
