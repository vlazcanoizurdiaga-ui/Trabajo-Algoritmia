#include "dataset.h"
#include "algoritmos.h"
#include <stdio.h>

#define NUM_ATRIBUTOS 9

static void contar_clases_activas(const Dataset *ds, size_t *clase0, size_t *clase1) {
    *clase0 = 0;
    *clase1 = 0;
    for (const Nodo *actual = ds->cabeza; actual != NULL; actual = actual->sig) {
        if (actual->dato.eliminar != 0) {
            continue;
        }
        if (actual->dato.clase == 0) {
            (*clase0)++;
        } else if (actual->dato.clase == 1) {
            (*clase1)++;
        }
    }
}

int main(void) {
    Dataset *ds = crear_dataset(NUM_ATRIBUTOS);
    if (ds == NULL) {
        printf("Error al crear la estructura de datos.\n");
        return 1;
    }

    /* 1 = descartar filas con valores vacíos o no numéricos */
    if (!cargar_csv(ds, "water_potability.csv", 1)) {
        printf("No se pudo abrir o leer water_potability.csv\n");
        liberar_dataset(ds);
        return 1;
    }

    if (!normalizar_dataset(ds)) {
        printf("Error al normalizar el dataset.\n");
        liberar_dataset(ds);
        return 1;
    }

    size_t c0 = 0, c1 = 0;
    contar_clases_activas(ds, &c0, &c1);
    printf("Ejemplos cargados (sin vacíos): %zu\n", ds->tam);
    printf("Atributos por ejemplo: %d\n", ds->num_atributos);
    printf("Distribución inicial -> Clase 0: %zu | Clase 1: %zu\n\n", c0, c1);

    size_t k = 5;
    double acc_antes = evaluar_loo(ds, k);
    printf("=== Evaluación K-NN (k = %zu) ANTES de ENN ===\n", k);
    printf("Acierto Leave-One-Out: %.2f%%\n\n", acc_antes);

    long eliminados = aplicar_enn(ds, k);
    if (eliminados < 0) {
        printf("Error al aplicar ENN.\n");
        liberar_dataset(ds);
        return 1;
    }

    contar_clases_activas(ds, &c0, &c1);
    double acc_despues = evaluar_loo(ds, k);
    printf("=== Evaluación K-NN (k = %zu) DESPUÉS de ENN ===\n", k);
    printf("Ejemplos marcados por ENN: %ld | Activos restantes: %zu\n", eliminados, c0 + c1);
    printf("Distribución tras ENN -> Clase 0: %zu | Clase 1: %zu\n", c0, c1);
    printf("Acierto Leave-One-Out: %.2f%%\n", acc_despues);

    liberar_dataset(ds);
    return 0;
}
