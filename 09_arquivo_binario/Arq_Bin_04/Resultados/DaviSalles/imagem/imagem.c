#include <stdio.h>
#include <stdlib.h>
#include "imagem.h"


struct tImagem
{
    int linhas;
    int colunas;
    Tipo tipo;
    void *elementos;
};

/**
 * @brief Função para ler uma imagem de um arquivo binário e aloca-la na memória.
 * @param path O caminho para o arquivo de imagem.
 * @return Um ponteiro para a imagem lida. Se houver erro (de leitura ou alocação de memória), a função imprime uma mensagem de erro e termina o programa.
 */
Imagem *LerImagem(const char *caminho)
{
    Imagem *i = (Imagem*)malloc(sizeof(Imagem));

    FILE *f = fopen(caminho, "rb");

    fread(&(i->linhas), sizeof(int),1,f);
    fread(&(i->colunas),sizeof(int),1,f);
    fread(&(i->tipo),sizeof(int),1,f);

    int totalPixels = i->linhas*i->colunas;

    if(i->tipo == INT)
    {
        i->elementos = malloc(sizeof(int)*totalPixels);
        fread(i->elementos,sizeof(int),totalPixels,f);
    }
    else if(i->tipo == FLOAT)
    {
        i->elementos = malloc(sizeof(float)*totalPixels);
        fread(i->elementos,sizeof(float),totalPixels,f);
    }

    fclose(f);

    return i;
}

/**
 * @brief Função para destruir uma imagem.
 * @param img A imagem a ser destruída.
 */
void DestruirImagem(Imagem *img)
{
    if(img!=NULL)
    {
        if(img->elementos!=NULL)
            free(img->elementos);
        free(img);
    }
}

/**
 * @brief Função para obter a altura de uma imagem.
 * @param img A imagem.
 * @return A altura da imagem.
 */
int ObterAlturaImagem(Imagem *img)
{
    return img->linhas;
}

/**
 * @brief Função para obter a largura de uma imagem.
 * @param img A imagem.
 * @return A largura da imagem.
 */
int ObterLarguraImagem(Imagem *img)
{
    return img->colunas;
}

/**
 * @brief Função para obter o tipo de uma imagem.
 * @param img A imagem.
 * @return O tipo da imagem.
 */
Tipo ObterTipoImagem(Imagem *img)
{
    return img->tipo;
}

/**
 * @brief Função para obter os dados de uma imagem.
 * @param img A imagem.
 * @return Um ponteiro para os dados da imagem.
 */
void *ObterDadosImagem(Imagem *img)
{
    return img->elementos;
}
