#include <stdio.h>
#include <stdlib.h>
#include "tMonitorador.h"
#include "tSensorTemperatura.h"
#include "tSensorPresenca.h"
#include "tSensorVazaoAgua.h"

int main(void)
{
    char tipo;
    int qtdSensores;

    if (scanf(" %c", &tipo) != 1)
        return 1;
    scanf("%d", &qtdSensores);

    tMonitorador *m = NULL;

    if (tipo == 'T')
    {
        m = criaMonitorador(processaSensorTemperatura, liberaSensorTemperatura);
        for (int i = 1; i <= qtdSensores; i++)
        {
            adicionaElementoMonitorador(m, leSensorTemperatura(i));
        }
    }
    else if (tipo == 'P')
    {
        m = criaMonitorador(processaSensorPresenca, liberaSensorPresenca);
        for (int i = 1; i <= qtdSensores; i++)
        {
            adicionaElementoMonitorador(m, leSensorPresenca(i));
        }
    }
    else if (tipo == 'V')
    {
        m = criaMonitorador(processaSensorVazaoAgua, liberaSensorVazaoAgua);
        for (int i = 1; i <= qtdSensores; i++)
        {
            adicionaElementoMonitorador(m, leSensorVazaoAgua(i));
        }
    }

    int numeroDeCiclos;
    scanf("%d", &numeroDeCiclos);

    iniciaMonitoramentotMonitorador(m, numeroDeCiclos);
    liberaMonitorador(m);

    return 0;
}