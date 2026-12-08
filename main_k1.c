#include <stdio.h>
#include "dataset.h"
#include "algoritmos.h"

#define NUM_ATRIBUTOS 9
#define K 1

int main(void) {
    Dataset *ds = crear_dataset(NUM_ATRIBUTOS);
    if (ds == NULL) {
        printf("Error al crear el dataset\n");
        return 1;
    }

    if (!cargar_csv(ds, "water_potability.csv", 1)) {
        printf("Error al cargar el CSV\n");
        liberar_dataset(ds);
        return 1;
    }

    if (!normalizar_dataset(ds)) {
        printf("Error al normalizar\n");
        liberar_dataset(ds);
        return 1;
    }

    double antes = evaluar_loo(ds, K);
    long eliminados = aplicar_enn(ds, K);
    double despues = evaluar_loo(ds, K);

    printf("--- Prueba con k = %d ---\n", K);
    printf("Acierto LOO antes de ENN: %.2f%%\n", antes);
    printf("Ejemplos marcados por ENN: %ld\n", eliminados);
    printf("Acierto LOO despues de ENN: %.2f%%\n", despues);

    liberar_dataset(ds);
    return 0;
}
