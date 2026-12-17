#include <stdio.h>
#include <stdlib.h>
#include "tSensorPresenca.h"


struct _tSensorPresenca
{
    int id;
    int tempLimite;
    int primeiraVerificacao;
    int ultimaNotificacao;
};

/// @brief Le as configuracoes de um sensor de presenca da entrada padrao e retorna um sensor valido
/// @param id - id do sensor
/// @return Um ponteiro para o sensor de presença lido. Ver especificação do EA para mais detalhes
tSensorPresenca *leSensorPresenca(int id)
{
    tSensorPresenca *t = (tSensorPresenca*)malloc(sizeof(tSensorPresenca));

    t->id = id;
    t->tempLimite = 0;
    t->primeiraVerificacao = 1;
    t->ultimaNotificacao = 0;
    scanf("%d", &t->tempLimite);

    return t;
}


/// @brief Dado um sensor de presenca valido, libera sua memoria
/// @param s - ponteiro para o sensor a ser liberado
void liberaSensorPresenca(void *s)
{
    if(s!=NULL)
        free(s);
}



/// @brief Dado um sensor de presenca valido, faz a leitura do sensor de presenca fisico e 
/// envia uma notificacao de presenca (ver comentários abaixo e/ou especificação)
/// @param s - ponteiro genérico para o sensor.
void processaSensorPresenca(void *s)
{
    tSensorPresenca *t = (tSensorPresenca*)s;
    int minuto, presenca;
    scanf("%d %d", &presenca,&minuto);
    if(presenca==1)
    {
        if(t->primeiraVerificacao)
        {
            printf("SENSOR(%d)[%d] processando PRESENCA:%d e %d(NOTIFICA)\n",t->id, t->tempLimite, presenca, minuto);
            t->ultimaNotificacao = minuto;
        }
        else if((minuto-t->ultimaNotificacao)>t->tempLimite)
        {
            printf("SENSOR(%d)[%d] processando PRESENCA:%d e %d(NOTIFICA)\n",t->id, t->tempLimite, presenca, minuto);
            t->ultimaNotificacao = minuto;
        }
        else if(!((minuto-t->ultimaNotificacao)>t->tempLimite))
        {
            printf("SENSOR(%d)[%d] processando PRESENCA:%d e %d(AGUARDA)\n",t->id, t->tempLimite, presenca, minuto);
        }
    }
    else
    {
        printf("SENSOR(%d)[%d] processando PRESENCA:%d e %d(AGUARDA)\n",t->id, t->tempLimite, presenca, minuto);
    }
    
}

/***
A leitura do sensor de presenca sera simulada aqui por uma leitura de dois inteiros da entrada padrao
    O primeiro sendo 0 ou 1 para indicar respectivamente a ausencia e presenca de algum na regiao do sensor.
    O segundo sera o tempo atual em minutos desde o inicio do monitoramento.
A notificacao sera simulada aqui com uma impressao em uma linha da saida padrao sendo
    "SENSOR(#ID)[#TEMPO] processando PRESENCA:#P e #TDECOR\n" em que #ID eh o id do sensor,
    #TEMPO eh conforme definido acima e #P eh a presenca ou nao (1 ou 0) lida do sensor fisico e
    #TDECOR eh o tempo decorrido desde o inicio tambem lido do sensor fisico, seguida de
    "(NOTIFICA)" para representar que alguem deve ser notificado da presenca quando ocorreu um nova presenca e
    o tempo decorrido entre a ultima notificacao eh maior que #TEMPO
    "(AGUARDA)" caso contrario
*/
