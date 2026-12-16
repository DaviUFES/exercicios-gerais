#include <stdio.h>
#include <stdlib.h>
#include "lista_contato.h"


struct ListaContato
{
    tContato **contatos;
    int qtdContatos;
};

/**
 * @brief Cria uma lista de contatos.
 * 
 * @return tListaContato* Retorna um ponteiro para a lista de contatos criada. Caso não seja possível alocar memória, encerra o programa.
*/
tListaContato *CriarListaContato()
{
    tListaContato *l = (tListaContato*)malloc(sizeof(tListaContato));

    if(l==NULL)
        return NULL;

    l->qtdContatos = 0;
    l->contatos = NULL;

    return l;
}

/**
 * @brief Libera a memória alocada para uma lista de contatos.
 * 
 * @param l Ponteiro para a lista de contatos a ser liberada.
*/
void DestruirListaContato(tListaContato *l)
{
    if(l!=NULL)
    {
        if(l->contatos!=NULL)
        {
            for(int i = 0; i<l->qtdContatos; i++)
            {
                DestruirContato(l->contatos[i]);
            }
            free(l->contatos);
        }
        free(l);
    }
}

/**
 * @brief Adiciona um contato a uma lista de contatos, somente se o contato ainda não existir na lista 
 * (não pode haver dois contatos com o mesmo nome e/ou número de telefone).
 * 
 * @param l Ponteiro para a lista de contatos.
 * @param contato Ponteiro para o contato a ser adicionado.
*/
void AdicionarContatoListaContato(tListaContato *l, tContato *contato)
{

    for (int i = 0; i < l->qtdContatos; i++)
    {
        if (ComparaNomeContato(l->contatos[i], contato) || ComparaTelefoneContato(l->contatos[i], contato))
        {
            printf("Ja existe um contato com esse nome e/ou numero de telefone\n");
            DestruirContato(contato);
            return;
        }
    }

    l->qtdContatos++;
    l->contatos = (tContato**)realloc(l->contatos, sizeof(tContato*)*l->qtdContatos);
    l->contatos[l->qtdContatos-1] = contato;
}

/**
 * @brief Carrega uma lista de contatos de um arquivo binário.
 * Se o arquivo não existir, a lista de contatos permanece vazia.
 * Dica: Se o arquivo não existir, o ponteiro para o arquivo será NULL. Portanto, se o ponteiro for NULL, a função deve retornar sem fazer nada.
 * 
 * Formato do arquivo binário (caso exista):
 * - int: quantidade de contatos
 * - para cada contato:
 *  - char[100]: nome
 *  - char[20]: telefone
 * 
 * @param l Ponteiro para a lista de contatos.
 * @param nomeArquivo Nome do arquivo binário de onde a lista de contatos será carregada.
*/
void CarregarListaContato(tListaContato *l, char* nomeArquivo)
{
    FILE *f = fopen(nomeArquivo, "rb");

    if(f==NULL)
        return;

    int qtdContatosCadastrados;

    fread(&qtdContatosCadastrados, sizeof(int),1,f);
    
    for(int i = 0; i<qtdContatosCadastrados; i++)
    {
        tContato *c = CarregarContato(f);
        AdicionarContatoListaContato(l, c);
    }

    fclose(f);

};

/**
 * @brief Salva uma lista de contatos em um arquivo binário.
 * 
 * Formato do arquivo binário:
 * - int: quantidade de contatos
 * - para cada contato:
 *  - char[100]: nome
 *  - char[20]: telefone
 * 
 * @param l Ponteiro para a lista de contatos.
 * @param nomeArquivo Nome do arquivo binário onde a lista de contatos será salva.
*/
void SalvarListaContato(tListaContato *l, char* nomeArquivo)
{
    FILE *f = fopen(nomeArquivo, "wb");

    fwrite(&l->qtdContatos, sizeof(int), 1, f);

    for(int i = 0; i<l->qtdContatos; i++)
    {
        SalvarContato(l->contatos[i], f);
    }

    fclose(f);
}

/**
 * @brief Busca um contato na lista de contatos pelo número de telefone e imprime as informações do contato na tela.
 * Se o contato não existir, imprime "Contato nao encontrado".
 * 
 * @param l Ponteiro para a lista de contatos.
*/
void BuscarPorNumeroTelefoneListaContato(tListaContato *l)
{
    unsigned long int telefone;
    int achou = 0;
    scanf("%lu\n", &telefone);
    
    for(int i = 0; i<l->qtdContatos; i++)
    {
        if(ChecaTelefoneContato(l->contatos[i], telefone))
        {
            ImprimirContato(l->contatos[i]);
            achou = 1;
        }
    }
    if(!achou)
        printf("Contato nao encontrado\n");
    
}

/**
 * @brief Busca um contato na lista de contatos pelo nome e imprime as informações do contato na tela.
 * Se o contato não existir, imprime "Contato nao encontrado".
 * 
 * @param l Ponteiro para a lista de contatos.
*/
void BuscarPorNomeListaContato(tListaContato *l)
{
    char nome[100];
    int achou = 0;
    scanf("%[^\n]\n", nome);
    
    for(int i = 0; i<l->qtdContatos; i++)
    {
        if(ChecaNomeContato(l->contatos[i], nome))
        {
            ImprimirContato(l->contatos[i]);
            achou = 1;
        }
    }
    if(!achou)
        printf("Contato nao encontrado\n");
}

/**
 * @brief Imprime a lista de contatos na tela.
 * 
 * @param l Ponteiro para a lista de contatos.
*/
void ImprimirListaContato(tListaContato *l)
{
    printf("Lista de contatos cadastrados\n");

    for(int i = 0; i<l->qtdContatos; i++)
    {
        ImprimirContato(l->contatos[i]);
    }
}

/**
 * @brief Remove um contato da lista de contatos caso ele exista.
 * 
 * @param l Ponteiro para a lista de contatos.
*/
void RemoverContatoListaContato(tListaContato *l)
{
    unsigned long int telefone;
    scanf("%lu\n", &telefone);

    int qtdEncontrados = 0;
    int idxEncontrado = -1;

    for(int i = 0; i<l->qtdContatos; i++)
    {
        if(ChecaTelefoneContato(l->contatos[i], telefone))
        {
            qtdEncontrados++;
            idxEncontrado = i;
        }
    }

    if (qtdEncontrados == 0)
    {
        printf("Nao existe um contato cadastrado com esse numero de telefone\n");
        return;
    }

    if(qtdEncontrados == 2)
    {
        char tipo;
        scanf("%c\n", tipo);
        for(int i = 0; i<l->qtdContatos; i++)
        {
            if(ChecaTelefoneContato(l->contatos[i], telefone) && ChecaTipoContato(l->contatos[i],tipo))
            {
                idxEncontrado = i;
                break;
            }
        }
    }

    DestruirContato(l->contatos[idxEncontrado]);

    for(int j = idxEncontrado; j<l->qtdContatos-1; j++)
    {
        l->contatos[j] = l->contatos[j+1];
    }

    l->qtdContatos--;

    if(l->qtdContatos==0)
    {
        free(l->contatos);
        l->contatos = NULL;
    }
    else
    {
        l->contatos = (tContato**)realloc(l->contatos, sizeof(tContato*)*l->qtdContatos);
    }

    printf("Contato removido com sucesso\n");
}
