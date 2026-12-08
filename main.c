#include "dataset.h"
#include "algoritmos.h"
#include <stdio.h>

#define NUM_ATRIBUTOS 9
#define PROP_TRAIN 0.80
#define SEMILLA 42U

int main(void) {
    Dataset *completo = crear_dataset(NUM_ATRIBUTOS);
    if (!completo || !cargar_csv(completo, "water_potability.csv", 1)) {
        printf("Error al cargar water_potability.csv\n");
        liberar_dataset(completo);
        return 1;
    }

    Dataset *train = crear_dataset(NUM_ATRIBUTOS);
    Dataset *test = crear_dataset(NUM_ATRIBUTOS);
    if (!train || !test || !dividir_train_test(completo, train, test, PROP_TRAIN, SEMILLA)) {
        printf("Error al dividir en train y test\n");
        liberar_dataset(completo);
        liberar_dataset(train);
        liberar_dataset(test);
        return 1;
    }

    printf("Total sin vacios: %zu | Train: %zu | Test: %zu\n\n",
           completo->tam, train->tam, test->tam);
    liberar_dataset(completo);

    if (!normalizar_dataset(train) || !normalizar_con_referencia(train, test)) {
        printf("Error al normalizar\n");
        liberar_dataset(train);
        liberar_dataset(test);
        return 1;
    }

    size_t ks[] = {1, 3, 5, 7, 9, 11};
    size_t mejor_k = ks[0];
    double mejor_loo = -1.0;

    printf("--- SIN ENN ---\n");
    for (size_t i = 0; i < 6; i++) {
        size_t k = ks[i];
        double loo = evaluar_loo(train, k);
        double acc_test = evaluar_test(train, test, k);
        printf("k=%2zu -> LOO train: %6.2f%% | Test: %6.2f%%\n", k, loo, acc_test);
        if (loo > mejor_loo) {
            mejor_loo = loo;
            mejor_k = k;
        }
    }

    long marcados = aplicar_enn(train, mejor_k);
    long eliminados = depurar_marcados_enn(train);
    printf("\n--- CON ENN en train (k=%zu) ---\n", mejor_k);
    printf("Marcados: %ld | Eliminados: %ld | Train restante: %zu\n",
           marcados, eliminados, train->tam);
    printf("LOO train tras ENN: %.2f%% | Test tras ENN: %.2f%%\n",
           evaluar_loo(train, mejor_k), evaluar_test(train, test, mejor_k));

    liberar_dataset(train);
    liberar_dataset(test);
    return 0;
}
