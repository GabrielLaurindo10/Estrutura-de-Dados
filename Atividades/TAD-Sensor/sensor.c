#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sensor.h"

// Definição real da estrutura (visível apenas aqui)
struct sensor {
    char id[50];
    char tipo[50];
    char unidade[20];
    float ultima_medicao;
};

Sensor* sensor_criar(const char* id, const char* tipo, const char* unidade) {
    Sensor* s = (Sensor*) malloc(sizeof(Sensor));
    if (s == NULL) {
        return NULL;
    }
    strcpy(s->id, id);
    strcpy(s->tipo, tipo);
    strcpy(s->unidade, unidade);
    s->ultima_medicao = 0.0f;
    return s;
}

void sensor_registrar_medicao(Sensor* s, float valor) {
    if (s != NULL) {
        s->ultima_medicao = valor;
    }
}

void sensor_consultar(const Sensor* s) {
    if (s != NULL) {
        printf("ID: %s | Tipo: %s | Medicao: %.2f %s\n", 
               s->id, s->tipo, s->ultima_medicao, s->unidade);
    }
}

void sensor_liberar(Sensor* s) {
    free(s);
}