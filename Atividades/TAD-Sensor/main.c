#include <stdio.h>
#include "sensor.h"

int main(void) {
    Sensor* s1 = sensor_criar("SN-01", "Temperatura", "C");
    
    sensor_registrar_medicao(s1, 31.5);
    sensor_consultar(s1);
    
    // Se você tentar fazer: s1->ultima_medicao = 10; -> Dará erro de compilação!
    
    sensor_liberar(s1);
    return 0;
}