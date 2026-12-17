#include <stdio.h>
#include <stdlib.h>
#include "estabelecimento.h"
#include "vector.h"


struct Estabelecimento
{
    Vector *produtos;
    int qtdProdutos;
};

/**
 * @brief Função para criar um novo estabelecimento.
 * @return Um ponteiro para o estabelecimento recém-criado. Se houver erro na alocação, o programa é encerrado.
 */
tEstabelecimento *CriaEstabelecimento()
{
    tEstabelecimento *e = (tEstabelecimento*)malloc(sizeof(tEstabelecimento));

    e->qtdProdutos = 0;
    e->produtos = VectorConstruct();

    return e;
}

/**
 * @brief Função para destruir um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento a ser destruído.
 */
void DestroiEstabelecimento(tEstabelecimento *estabelecimento)
{
    if(estabelecimento!=NULL)
    {
        VectorDestroy(estabelecimento->produtos,(void(*)(DataType))DestroiProduto);
        free(estabelecimento);
    }
}

/**
 * @brief Função para adicionar um produto a um estabelecimento.
 * @param estabelecimento Um ponteiro para o estabelecimento.
 * @param produto Um ponteiro para o produto a ser adicionado.
 */
void AdicionaProdutoEstabelecimento(tEstabelecimento *estabelecimento, tProduto *produto)
{
    VectorPushBack(estabelecimento->produtos, produto);
}

/**
 * @brief Função para ler um estabelecimento de um arquivo binário.
 * Inicialmente, deverá ser lido o nome do arquivo binário pela entrada padrão.
 * O arquivo binário deverá ser composto por um inteiro que representa a quantidade de produtos no estabelecimento, seguido pelos produtos.
 * @param estabelecimento Um ponteiro para o estabelecimento a ser lido.
 */
void LeEstabelecimento(tEstabelecimento *estabelecimento)
{
    char caminho[100];
    scanf("%[^\n]\n", caminho);
    FILE *f = fopen(caminho, "rb");
    if(f == NULL)
        return;
    
    int qtdProdutos;    
    fread(&qtdProdutos, sizeof(int), 1, f);
    for(int i = 0; i<qtdProdutos; i++)
    {
        tProduto *p = LeProduto(f);
        AdicionaProdutoEstabelecimento(estabelecimento,p);
    }

    fclose(f);
}

/**
 * @brief Função para imprimir produtos que estão faltando em um estabelecimento no seguinte formato: Codigo;Nome;Preco
 * @param estabelecimento Um ponteiro para o estabelecimento.
 */
void ImprimeProdutosEmFaltaEstabelecimento(tEstabelecimento *estabelecimento)
{
    int qtdProdutosZerados = 0;
    int tam = VectorSize(estabelecimento->produtos);

    printf("Produtos em falta:\n");
    printf("Codigo;Nome;Preco\n");

    for(int i = 0; i<tam; i++)
    {
        tProduto *p = (tProduto*)VectorGet(estabelecimento->produtos, i);
        if(!TemEstoqueProduto(p))
        {
            ImprimeProduto(p);
            qtdProdutosZerados++;
        }
    }
    if(qtdProdutosZerados == 0)
        printf("Nao ha produtos em falta!\n");
}
