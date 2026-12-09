#include "algoritmos.h"
#include <math.h>
#include <stdlib.h>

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
        if (act == excluir || act->dato.eliminar != 0) {
            continue;
        }

        double d = distancia_euclidea(&act->dato, objetivo);
        if (d < 0.0 || isnan(d)) {
            continue;
        }

        size_t max_i = 0;
        for (size_t i = 1; i < k; i++) {
            if (vecinos[i].dist > vecinos[max_i].dist) {
                max_i = i;
            }
        }

        if (d < vecinos[max_i].dist) {
            vecinos[max_i].dist = d;
            vecinos[max_i].clase = act->dato.clase;
            encontrados++;
        }
    }

    if (encontrados == 0) {
        free(vecinos);
        return -1;
    }

    size_t votos0 = 0, votos1 = 0;
    double min_dist0 = INFINITY, min_dist1 = INFINITY;

    for (size_t i = 0; i < k; i++) {
        if (vecinos[i].clase == 0) {
            votos0++;
            if (vecinos[i].dist < min_dist0) {
                min_dist0 = vecinos[i].dist;
            }
        } else if (vecinos[i].clase == 1) {
            votos1++;
            if (vecinos[i].dist < min_dist1) {
                min_dist1 = vecinos[i].dist;
            }
        }
    }

    free(vecinos);

    if (votos1 > votos0) {
        return 1;
    }
    if (votos0 > votos1) {
        return 0;
    }

    /* En caso de empate de votos, gana la clase con menor distancia */
    if (min_dist1 < min_dist0) {
        return 1;
    }
    return 0;
}

long aplicar_enn(Dataset *ds, size_t k) {
    if (ds == NULL || ds->cabeza == NULL || k == 0) {
        return -1;
    }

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

long depurar_marcados_enn(Dataset *ds) {
    if (ds == NULL) {
        return -1;
    }

    long eliminados = 0;
    Nodo *act = ds->cabeza;
    while (act != NULL) {
        Nodo *sig = act->sig;
        if (act->dato.eliminar != 0 && eliminar_nodo(ds, act)) {
            eliminados++;
        }
        act = sig;
    }

    return eliminados;
}

double evaluar_loo(const Dataset *ds, size_t k) {
    if (ds == NULL || ds->cabeza == NULL || k == 0) {
        return -1.0;
    }

    size_t total = 0, aciertos = 0;
    for (const Nodo *act = ds->cabeza; act != NULL; act = act->sig) {
        if (act->dato.eliminar != 0) {
            continue;
        }
        int pred = predecir_knn(ds, &act->dato, k, act);
        if (pred != -1) {
            total++;
            if (pred == act->dato.clase) {
                aciertos++;
            }
        }
    }

    return (total == 0) ? 0.0 : (100.0 * (double)aciertos) / (double)total;
}

double evaluar_test(const Dataset *ds_train, const Dataset *ds_test, size_t k) {
    if (ds_train == NULL || ds_test == NULL || ds_train->cabeza == NULL ||
        ds_test->cabeza == NULL || k == 0) {
        return -1.0;
    }

    size_t total = 0, aciertos = 0;
    for (const Nodo *act = ds_test->cabeza; act != NULL; act = act->sig) {
        int pred = predecir_knn(ds_train, &act->dato, k, NULL);
        if (pred != -1) {
            total++;
            if (pred == act->dato.clase) {
                aciertos++;
            }
        }
    }

    return (total == 0) ? 0.0 : (100.0 * (double)aciertos) / (double)total;
}
