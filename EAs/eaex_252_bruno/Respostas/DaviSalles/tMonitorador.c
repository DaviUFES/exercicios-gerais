#include <stdio.h>
#include <stdlib.h>
#include "tMonitorador.h"

/***
O monitorador eh um TAD generico uniforme que tem o objetivo de 
varrer os sensores registrados processando cada um deles continuamente.
*/
struct _tMonitorador
{
    FptrProcessaElemento funcPE;
    FptrLiberaElemento funcLE;
    void **listaSensores;
    int qtdSensores;
};

/// @brief Cria um monitorador valido definindo, de acordo com o tipo de elemento,
/// @param funcPE Callback para a função de Processar Elemento
/// @param funcLE Callback para a função de Liberar Elemento
/// @return O monitorador do tipo definido via callbacks
tMonitorador * criaMonitorador(FptrProcessaElemento funcPE, FptrLiberaElemento funcLE)
{
    tMonitorador *t = (tMonitorador*)malloc(sizeof(tMonitorador));

    t->funcPE = funcPE;
    t->funcLE = funcLE;
    t->listaSensores = NULL;
    t->qtdSensores = 0;

    return t;
}

/// @brief Função que libera toda a memória de um monitorador
/// @param m - um monitorador valido
void liberaMonitorador(tMonitorador* m)
{
    if(m!=NULL)
    {
        if(m->listaSensores!=NULL)
        {
            for(int i = 0; i<m->qtdSensores; i++)
            {
                m->funcLE(m->listaSensores[i]);
            }
            free(m->listaSensores);
        }
        free(m);
    }
}

/// @brief Função que "cadastra" um sensor no monitorador.
/// @param m - Um monitorador Válido
/// @param e - Um ponteiro genérico para o monitorador, que DEVE SER do tipo especificado pelas funções PE e LE
void adicionaElementoMonitorador(tMonitorador * m, void * e)
{
    m->qtdSensores++;
    m->listaSensores = (void**)realloc(m->listaSensores, sizeof(void*)*m->qtdSensores);
    m->listaSensores[m->qtdSensores-1] = e;
}

/// @brief Função que inicia o processo de monitoramento dos sensores cadastrados em um monitorador
/// @param m - Um monitorador válido
/// @param numeroDeCiclos - Número de ciclos de leitura de cada sensor.
void iniciaMonitoramentotMonitorador(tMonitorador* m, int numeroDeCiclos)
{
    for(int i = 0; i<numeroDeCiclos; i++)
    {
        for(int j = 0; j<m->qtdSensores; j++)
        {
            m->funcPE(m->listaSensores[j]);
        }
    }
}
