#include <stdio.h>
#include <stdlib.h>
#include "tSensorVazaoAgua.h"


struct _tSensorVazaoAgua
{
    int id;
    float vazao;
};

tSensorVazaoAgua *leSensorVazaoAgua(int id)
{
    tSensorVazaoAgua *t = (tSensorVazaoAgua*)malloc(sizeof(tSensorVazaoAgua));

    t->id = id;
    t->vazao = 0.0;
    scanf("%f", &t->vazao);

    return t;
}

void liberaSensorVazaoAgua(void *s)
{
    if(s!=NULL)
        free(s);
}

void processaSensorVazaoAgua(void *s)
{
    tSensorVazaoAgua *t = (tSensorVazaoAgua *)s;

    float capMax, qtdAtual;
    scanf("%f %f", &capMax, &qtdAtual);

    float proporcaoRestante = 1.0f - (qtdAtual / capMax);
    float vazao = t->vazao * proporcaoRestante;

    printf("SENSOR(%d)[%.2f] processando RESERVATORIO:%.1f e %.1f(%.2fL/MIN)\n",
           t->id, t->vazao, capMax, qtdAtual, vazao);
}

