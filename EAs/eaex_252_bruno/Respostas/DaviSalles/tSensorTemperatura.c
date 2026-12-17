#include <stdio.h>
#include <stdlib.h>
#include "tSensorTemperatura.h"


struct _tSensorTemperatura
{
    int id;
    int tempMin;
    int tempMax;
    int estado;
};

/// @brief Le as configuracoes de um sensor de presenca da entrada padrao e retorna um sensor valido
/// O sensor servira para controlar um ar que inicialmente esta desligado.
/// Configuracoes serao dadas em uma linha seguindo "#MIN #MAX"
/// #MIN sendo a temperatura limite minima para desligar o AR ao ficar abaixo dela
/// #MAX sendo a temperatura limite maxima para ligar o AR ao ficar acima dela
/// @param id - id do sensor
/// @return Um ponteiro para o sensor de presença lido. Ver especificação do EA para mais detalhes
tSensorTemperatura *leSensorTemperatura(int id)
{
    tSensorTemperatura *t = (tSensorTemperatura*)malloc(sizeof(tSensorTemperatura));

    t->id = id;
    t->estado = 0;
    t->tempMin = 0;
    t->tempMax = 0;

    scanf("%d %d", &t->tempMin, &t->tempMax);

    return t;
}

/// @brief Dado um sensor de temperatura valido, libera sua memoria
/// @param s - ponteiro para o sensor a ser liberado
void liberaSensorTemperatura(void *s)
{
    if(s!=NULL)
        free(s);
}




/// @brief Dado um sensor de temperatura valido, faz a leitura da temperatura ambiente do sensor fisico e
/// controla o estado do ar condicionado (ver comentários abaixo e/ou especificação)
/// @param s - ponteiro genérico para o sensor.
void processaSensorTemperatura(void *s)
{
    tSensorTemperatura *t = (tSensorTemperatura*)s;

    int temperaturaAtual;
    scanf("%d", &temperaturaAtual);
    if(temperaturaAtual<t->tempMin)
    {
        if(t->estado==0)
            printf("SENSOR(%d)[%d-%d] processando TEMP:%d(MANTEM AR)\n", t->id,t->tempMin, t->tempMax, temperaturaAtual);
        else
        {
            printf("SENSOR(%d)[%d-%d] processando TEMP:%d(DESLIGANDO AR)\n", t->id,t->tempMin, t->tempMax, temperaturaAtual);
            t->estado = 0;
        }
    }
    else if(temperaturaAtual>t->tempMax)
    {
        if(t->estado==0)
        {
            printf("SENSOR(%d)[%d-%d] processando TEMP:%d(LIGANDO AR)\n", t->id,t->tempMin, t->tempMax, temperaturaAtual);
            t->estado = 1;
        }
        else
            printf("SENSOR(%d)[%d-%d] processando TEMP:%d(MANTEM AR)\n", t->id,t->tempMin, t->tempMax, temperaturaAtual);
    }
    else
    {
        printf("SENSOR(%d)[%d-%d] processando TEMP:%d(MANTEM AR)\n", t->id,t->tempMin, t->tempMax, temperaturaAtual);
    }

}


/***
A leitura do sensor de temperatura sera simulada aqui por uma leitura de um inteiro da entrada padrao
O controle do estado do ar condicionado sera simulado aqui com uma impressao em uma linha da saida padrao sendo
    "SENSOR(#ID)[#MIN-#MAX] processando TEMP:#T\n" em que #ID eh o id do sensor,
    #MIN e #MAX sao conforme definidos acima e #T eh a temperatura lida do sensor fisico, seguida de
    "(DESLIGANDO AR)" para representar que o ar deve desligar ao ficar abaixo da temperatura minima e estava ligado
    "(LIGANDO AR)" para representar que o ar deve ligar ao ficar acima da temperatura maxima e estiver desligado
    "(MANTEM AR)" caso contrario
*/


