#ifndef SENSOR_H
#define SENSOR_H

// Declaração opaca (esconde os campos internos)
typedef struct sensor Sensor;

// Funções do TAD
Sensor* sensor_criar(const char* id, const char* tipo, const char* unidade);
void sensor_registrar_medicao(Sensor* s, float valor);
void sensor_consultar(const Sensor* s);
void sensor_liberar(Sensor* s); // Boa prática para evitar memory leak

#endif