#include "dataset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

Dataset *crear_dataset(int num_atributos) {
    if (num_atributos <= 0) {
        return NULL;
    }

    Dataset *ds = malloc(sizeof(Dataset));
    if (ds == NULL) {
        return NULL;
    }

    ds->cabeza = NULL;
    ds->tam = 0;
    ds->num_atributos = num_atributos;
    ds->min_attr = calloc((size_t)num_atributos, sizeof(double));
    ds->max_attr = calloc((size_t)num_atributos, sizeof(double));

    if (ds->min_attr == NULL || ds->max_attr == NULL) {
        liberar_dataset(ds);
        return NULL;
    }

    return ds;
}

int insertar_ejemplo(Dataset *ds, const double *atributos, int clase) {
    if (ds == NULL || atributos == NULL) {
        return 0;
    }

    Nodo *nuevo = malloc(sizeof(Nodo));
    if (nuevo == NULL) {
        return 0;
    }

    nuevo->dato.num_atributos = ds->num_atributos;
    nuevo->dato.clase = clase;
    nuevo->dato.eliminar = 0;
    nuevo->dato.atributos = malloc((size_t)ds->num_atributos * sizeof(double));
    nuevo->dato.norm = malloc((size_t)ds->num_atributos * sizeof(double));

    if (nuevo->dato.atributos == NULL || nuevo->dato.norm == NULL) {
        free(nuevo->dato.atributos);
        free(nuevo->dato.norm);
        free(nuevo);
        return 0;
    }

    for (int i = 0; i < ds->num_atributos; i++) {
        nuevo->dato.atributos[i] = atributos[i];
        nuevo->dato.norm[i] = 0.0;
    }
    nuevo->sig = NULL;

    if (ds->cabeza == NULL) {
        ds->cabeza = nuevo;
    } else {
        Nodo *act = ds->cabeza;
        while (act->sig != NULL) {
            act = act->sig;
        }
        act->sig = nuevo;
    }

    ds->tam++;
    return 1;
}

int eliminar_nodo(Dataset *ds, Nodo *objetivo) {
    if (ds == NULL || ds->cabeza == NULL || objetivo == NULL) {
        return 0;
    }

    Nodo *ant = NULL;
    Nodo *act = ds->cabeza;

    while (act != NULL && act != objetivo) {
        ant = act;
        act = act->sig;
    }

    if (act == NULL) {
        return 0;
    }

    if (ant == NULL) {
        ds->cabeza = act->sig;
    } else {
        ant->sig = act->sig;
    }

    free(act->dato.atributos);
    free(act->dato.norm);
    free(act);
    ds->tam--;
    return 1;
}

void liberar_dataset(Dataset *ds) {
    if (ds == NULL) {
        return;
    }

    Nodo *act = ds->cabeza;
    while (act != NULL) {
        Nodo *sig = act->sig;
        free(act->dato.atributos);
        free(act->dato.norm);
        free(act);
        act = sig;
    }

    free(ds->min_attr);
    free(ds->max_attr);
    free(ds);
}

int cargar_csv(Dataset *ds, const char *ruta, int descartar_vacios) {
    if (ds == NULL || ruta == NULL) {
        return 0;
    }

    FILE *f = fopen(ruta, "r");
    if (f == NULL) {
        return 0;
    }

    double *valores = malloc((size_t)ds->num_atributos * sizeof(double));
    if (valores == NULL) {
        fclose(f);
        return 0;
    }

    char linea[2048];
    if (fgets(linea, sizeof(linea), f) == NULL) {
        free(valores);
        fclose(f);
        return 0;
    }

    while (fgets(linea, sizeof(linea), f) != NULL) {
        linea[strcspn(linea, "\r\n")] = '\0';
        if (linea[0] == '\0') {
            continue;
        }

        int valida = 1;
        int clase = 0;
        int col = 0;
        char *ptr = linea;

        while (1) {
            char *coma = strchr(ptr, ',');
            if (coma != NULL) {
                *coma = '\0';
            }

            if (*ptr == '\0') {
                if (descartar_vacios) {
                    valida = 0;
                    break;
                }
                if (col < ds->num_atributos) {
                    valores[col] = 0.0;
                }
            } else if (col < ds->num_atributos) {
                char *fin = NULL;
                double v = strtod(ptr, &fin);
                if (fin == ptr || *fin != '\0' || isnan(v)) {
                    if (descartar_vacios) {
                        valida = 0;
                        break;
                    }
                    valores[col] = 0.0;
                } else {
                    valores[col] = v;
                }
            } else if (col == ds->num_atributos) {
                clase = (int)strtol(ptr, NULL, 10);
            }

            col++;
            if (coma == NULL) {
                break;
            }
            ptr = coma + 1;
        }

        if (valida && col >= ds->num_atributos + 1) {
            insertar_ejemplo(ds, valores, clase);
        }
    }

    free(valores);
    fclose(f);
    return 1;
}

int dividir_train_test(const Dataset *origen, Dataset *train, Dataset *test,
                       double prop_train, unsigned int semilla) {
    if (origen == NULL || train == NULL || test == NULL || origen->cabeza == NULL) {
        return 0;
    }

    srand(semilla);

    for (const Nodo *act = origen->cabeza; act != NULL; act = act->sig) {
        double r = (double)rand() / ((double)RAND_MAX + 1.0);
        if (r < prop_train) {
            if (!insertar_ejemplo(train, act->dato.atributos, act->dato.clase)) {
                return 0;
            }
        } else {
            if (!insertar_ejemplo(test, act->dato.atributos, act->dato.clase)) {
                return 0;
            }
        }
    }

    return (train->cabeza != NULL && test->cabeza != NULL) ? 1 : 0;
}

static void normalizar_uno(const Dataset *ref, Ejemplo *ej) {
    for (int j = 0; j < ref->num_atributos; j++) {
        double rango = ref->max_attr[j] - ref->min_attr[j];
        if (rango == 0.0) {
            ej->norm[j] = 0.0;
        } else {
            ej->norm[j] = (ej->atributos[j] - ref->min_attr[j]) / rango;
        }
    }
}

int normalizar_dataset(Dataset *ds) {
    if (ds == NULL || ds->cabeza == NULL) {
        return 0;
    }

    for (int j = 0; j < ds->num_atributos; j++) {
        ds->min_attr[j] = ds->cabeza->dato.atributos[j];
        ds->max_attr[j] = ds->cabeza->dato.atributos[j];
    }

    for (Nodo *act = ds->cabeza->sig; act != NULL; act = act->sig) {
        for (int j = 0; j < ds->num_atributos; j++) {
            double v = act->dato.atributos[j];
            if (v < ds->min_attr[j]) ds->min_attr[j] = v;
            if (v > ds->max_attr[j]) ds->max_attr[j] = v;
        }
    }

    for (Nodo *act = ds->cabeza; act != NULL; act = act->sig) {
        normalizar_uno(ds, &act->dato);
    }

    return 1;
}

int normalizar_con_referencia(const Dataset *ref, Dataset *objetivo) {
    if (ref == NULL || objetivo == NULL || objetivo->cabeza == NULL) {
        return 0;
    }

    for (Nodo *act = objetivo->cabeza; act != NULL; act = act->sig) {
        normalizar_uno(ref, &act->dato);
    }

    return 1;
}

double distancia_euclidea(const Ejemplo *a, const Ejemplo *b) {
    if (a == NULL || b == NULL || a->norm == NULL || b->norm == NULL) {
        return -1.0;
    }

    double suma = 0.0;
    for (int j = 0; j < a->num_atributos; j++) {
        double diff = a->norm[j] - b->norm[j];
        suma += diff * diff;
    }
    return sqrt(suma);
}
