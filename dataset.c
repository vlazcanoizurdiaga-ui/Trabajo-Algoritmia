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
    ds->min_attr = malloc((size_t)num_atributos * sizeof(double));
    ds->max_attr = malloc((size_t)num_atributos * sizeof(double));

    if (ds->min_attr == NULL || ds->max_attr == NULL) {
        free(ds->min_attr);
        free(ds->max_attr);
        free(ds);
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

    /* Insertamos al final para mantener el orden del CSV */
    if (ds->cabeza == NULL) {
        ds->cabeza = nuevo;
    } else {
        Nodo *actual = ds->cabeza;
        while (actual->sig != NULL) {
            actual = actual->sig;
        }
        actual->sig = nuevo;
    }

    ds->tam++;
    return 1;
}

void liberar_dataset(Dataset *ds) {
    if (ds == NULL) {
        return;
    }

    Nodo *actual = ds->cabeza;
    while (actual != NULL) {
        Nodo *siguiente = actual->sig;
        free(actual->dato.atributos);
        free(actual->dato.norm);
        free(actual);
        actual = siguiente;
    }

    free(ds->min_attr);
    free(ds->max_attr);
    free(ds);
}


int eliminar_nodo(Dataset *ds, Nodo *objetivo) {
    if (ds == NULL || ds->cabeza == NULL || objetivo == NULL) {
        return 0;
    }

    Nodo *anterior = NULL;
    Nodo *actual = ds->cabeza;

    while (actual != NULL && actual != objetivo) {
        anterior = actual;
        actual = actual->sig;
    }

    if (actual == NULL) {
        return 0; /* El nodo no estaba en la lista */
    }

    if (anterior == NULL) {
        ds->cabeza = actual->sig;
    } else {
        anterior->sig = actual->sig;
    }

    free(actual->dato.atributos);
    free(actual->dato.norm);
    free(actual);
    ds->tam--;
    return 1;
}

int cargar_csv(Dataset *ds, const char *ruta, int descartar_vacios) {
    if (ds == NULL || ruta == NULL) {
        return 0;
    }

    FILE *f = fopen(ruta, "r");
    if (f == NULL) {
        return 0;
    }

    char linea[2048];
    double *valores = malloc((size_t)ds->num_atributos * sizeof(double));
    if (valores == NULL) {
        fclose(f);
        return 0;
    }

    /* Saltar la primera línea (nombres de columnas) */
    if (fgets(linea, sizeof(linea), f) == NULL) {
        free(valores);
        fclose(f);
        return 0;
    }

    while (fgets(linea, sizeof(linea), f) != NULL) {
        /* Quitar salto de línea al final */
        linea[strcspn(linea, "\r\n")] = '\0';
        if (linea[0] == '\0') {
            continue;
        }

        int fila_valida = 1;
        int col = 0;
        char *cursor = linea;

        while (1) {
            char *coma = strchr(cursor, ',');
            if (coma != NULL) {
                *coma = '\0';
            }

            /* Campo vacío o no numérico (por ejemplo NaN en el CSV) */
            if (*cursor == '\0') {
                if (descartar_vacios) {
                    fila_valida = 0;
                    break;
                }
                if (col < ds->num_atributos) {
                    valores[col] = 0.0;
                }
            } else {
                char *fin_num = NULL;
                double num = strtod(cursor, &fin_num);
                if (fin_num == cursor || (*fin_num != '\0' && *fin_num != ' ')) {
                    if (descartar_vacios) {
                        fila_valida = 0;
                        break;
                    }
                    if (col < ds->num_atributos) {
                        valores[col] = 0.0;
                    }
                } else if (col < ds->num_atributos) {
                    valores[col] = num;
                } else if (col == ds->num_atributos) {
                    /* Última columna: clase (Potability) */
                    int clase = (int)strtol(cursor, NULL, 10);
                    if (fila_valida) {
                        insertar_ejemplo(ds, valores, clase);
                    }
                }
            }

            col++;
            if (coma == NULL) {
                break;
            }
            cursor = coma + 1;
        }

        /* Si no llegó a tener atributos + clase completos */
        if (col < ds->num_atributos + 1 && fila_valida) {
            /* No insertamos fila incompleta */
        }
    }

    free(valores);
    fclose(f);
    return 1;
}

int calcular_minmax(Dataset *ds) {
    if (ds == NULL || ds->cabeza == NULL) {
        return 0;
    }

    for (int j = 0; j < ds->num_atributos; j++) {
        ds->min_attr[j] = ds->cabeza->dato.atributos[j];
        ds->max_attr[j] = ds->cabeza->dato.atributos[j];
    }

    Nodo *actual = ds->cabeza->sig;
    while (actual != NULL) {
        for (int j = 0; j < ds->num_atributos; j++) {
            double v = actual->dato.atributos[j];
            if (v < ds->min_attr[j]) {
                ds->min_attr[j] = v;
            }
            if (v > ds->max_attr[j]) {
                ds->max_attr[j] = v;
            }
        }
        actual = actual->sig;
    }

    return 1;
}

int normalizar_ejemplo(const Dataset *ds, Ejemplo *ej) {
    if (ds == NULL || ej == NULL) {
        return 0;
    }

    for (int j = 0; j < ds->num_atributos; j++) {
        double min_v = ds->min_attr[j];
        double max_v = ds->max_attr[j];
        double rango = max_v - min_v;

        if (rango == 0.0) {
            ej->norm[j] = 0.0;
        } else {
            ej->norm[j] = (ej->atributos[j] - min_v) / rango;
        }
    }

    return 1;
}

int normalizar_dataset(Dataset *ds) {
    if (ds == NULL) {
        return 0;
    }

    if (!calcular_minmax(ds)) {
        return 0;
    }

    Nodo *actual = ds->cabeza;
    while (actual != NULL) {
        if (!normalizar_ejemplo(ds, &actual->dato)) {
            return 0;
        }
        actual = actual->sig;
    }

    return 1;
}



double distancia_euclidea(const Ejemplo *a, const Ejemplo *b) {
    if (a == NULL || b == NULL || a->norm == NULL || b->norm == NULL) {
        return -1.0;
    }
    if (a->num_atributos != b->num_atributos || a->num_atributos <= 0) {
        return -1.0;
    }

    double suma = 0.0;
    for (int j = 0; j < a->num_atributos; j++) {
        double diff = a->norm[j] - b->norm[j];
        suma += diff * diff;
    }
    return sqrt(suma);
}
