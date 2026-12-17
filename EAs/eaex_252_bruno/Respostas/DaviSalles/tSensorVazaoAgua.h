#ifndef _TSENSORVAZAOAGUA
#define _TSENSORVAZAOAGUA


typedef struct _tSensorVazaoAgua tSensorVazaoAgua;

tSensorVazaoAgua *leSensorVazaoAgua(int id);

void liberaSensorVazaoAgua(void *s);

void processaSensorVazaoAgua(void *s);

#endif
