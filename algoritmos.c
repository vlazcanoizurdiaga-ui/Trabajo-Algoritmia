#include "algoritmos.h"
#include <math.h>
#include <stdlib.h>

/* Declarada en dataset.c con la distancia euclídea sobre norm */
double distancia_euclidea(const Ejemplo *a, const Ejemplo *b);

typedef struct {
    double dist;
    int clase;
} Vecino;

int predecir_knn(const Dataset *ds, const Ejemplo *objetivo, size_t k, const Nodo *excluir) {
    if (ds == NULL || ds->cabeza == NULL || objetivo == NULL || objetivo->norm == NULL || k == 0) {
        return -1;
    }

    Vecino *vecinos = malloc(k * sizeof(Vecino));
    if (vecinos == NULL) {
        return -1;
    }

    for (size_t i = 0; i < k; i++) {
        vecinos[i].dist = INFINITY;
        vecinos[i].clase = -1;
    }

    size_t encontrados = 0;

    for (const Nodo *act = ds->cabeza; act != NULL; act = act->sig) {
        if (act == excluir || act->dato.eliminar != 0 || act->dato.norm == NULL) {
            continue;
        }

        double d = distancia_euclidea(&act->dato, objetivo);
        if (d < 0.0 || isnan(d)) {
            continue;
        }

        /* Buscar el vecino actualmente más lejano dentro del top-k */
        size_t idx_max = 0;
        for (size_t i = 1; i < k; i++) {
            if (vecinos[i].dist > vecinos[idx_max].dist) {
                idx_max = i;
            }
        }

        if (d < vecinos[idx_max].dist) {
            vecinos[idx_max].dist = d;
            vecinos[idx_max].clase = act->dato.clase;
            if (encontrados < k) {
                encontrados++;
            }
        }
    }

    if (encontrados == 0) {
        free(vecinos);
        return -1;
    }

    size_t votos0 = 0;
    size_t votos1 = 0;

    for (size_t i = 0; i < k; i++) {
        if (vecinos[i].clase == 0) {
            votos0++;
        } else if (vecinos[i].clase == 1) {
            votos1++;
        }
    }

    free(vecinos);

    /* Desempate determinista hacia clase 0 */
    return (votos1 > votos0) ? 1 : 0;
}




long aplicar_enn(Dataset *ds, size_t k) {
    if (ds == NULL || ds->cabeza == NULL || k == 0) {
        return -1;
    }

    /* Primero aseguramos que todos los nodos activos parten limpios */
    for (Nodo *act = ds->cabeza; act != NULL; act = act->sig) {
        act->dato.eliminar = 0;
    }

    long marcados = 0;

    for (Nodo *act = ds->cabeza; act != NULL; act = act->sig) {
        int pred = predecir_knn(ds, &act->dato, k, act);
        if (pred != -1 && pred != act->dato.clase) {
            act->dato.eliminar = 1;
            marcados++;
        }
    }

    return marcados;
}

double evaluar_loo(const Dataset *ds, size_t k) {
    if (ds == NULL || ds->cabeza == NULL || k == 0) {
        return -1.0;
    }

    size_t total_validos = 0;
    size_t aciertos = 0;

    for (const Nodo *act = ds->cabeza; act != NULL; act = act->sig) {
        if (act->dato.eliminar != 0) {
            continue;
        }
        int pred = predecir_knn(ds, &act->dato, k, act);
        if (pred != -1) {
            total_validos++;
            if (pred == act->dato.clase) {
                aciertos++;
            }
        }
    }

    if (total_validos == 0) {
        return 0.0;
    }

    return (100.0 * (double)aciertos) / (double)total_validos;
}
