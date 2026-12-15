#include <stdio.h>
#include <stdlib.h>
#include "histograma.h"

struct tHistograma
{
    int *contagens;
    int nIntervalos;
    int tamIntervalo;
};

/**
 * @brief Função para calcular um histograma a partir de uma imagem.
 * @param image A imagem para calcular o histograma.
 * @param n_buckets O número de intervalos no histograma.
 * @return Um ponteiro para o histograma calculado.
 */
Histograma *CalcularHistograma(Imagem *img, int nIntervalos)
{
    Histograma *h = (Histograma*)malloc(sizeof(Histograma));

    h->nIntervalos = nIntervalos;
    h->tamIntervalo = (256+nIntervalos-1)/nIntervalos;

    h->contagens = (int *)calloc(nIntervalos, sizeof(int));

    int totalPixels = ObterAlturaImagem(img)*ObterLarguraImagem(img);
    Tipo tipo = ObterTipoImagem(img);
    void *dados = ObterDadosImagem(img);

    if(tipo == INT)
    {
        int *pixels = (int*)dados;
        for (int k = 0; k < totalPixels; k++) {
            int val = pixels[k];
            int idx = val / h->tamIntervalo;
            if (idx >= nIntervalos) 
                idx = nIntervalos - 1;
            h->contagens[idx]++;
        }
    }
    else if(tipo == FLOAT)
    {
        float *pixels = (float*)dados;
        for (int k = 0; k < totalPixels; k++) {
            int val = (int)(pixels[k]*255);
            int idx = val / h->tamIntervalo;
            if (idx >= nIntervalos) 
                idx = nIntervalos - 1;
            h->contagens[idx]++;
        }
    }



    return h;
}

/**
 * @brief Função para exibir um histograma na tela.
 * @param histogram O histograma a ser exibido.
 */
void MostrarHistograma(Histograma *histograma)
{
    for(int i = 0; i<histograma->nIntervalos; i++)
    {
        int inicio = i*histograma->tamIntervalo;
        int fim = (i+1)*histograma->tamIntervalo;
        printf("[%d, %d): %d\n", inicio, fim, histograma->contagens[i]);
    }
}

/**
 * @brief Função para destruir um histograma.
 * @param histogram O histograma a ser destruído.
 */
void DestruirHistograma(Histograma *histograma)
{
    if(histograma!=NULL)
    {
        if(histograma->contagens!=NULL)
            free(histograma->contagens);
        free(histograma);
    }
}
