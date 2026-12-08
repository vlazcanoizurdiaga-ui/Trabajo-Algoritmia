#ifndef DATASET_H
#define DATASET_H

#include <stddef.h>

/* Una fila del CSV (una muestra de agua) */
typedef struct {
    double *atributos;     /* Valores originales de las columnas numéricas */
    double *norm;          /* Valores normalizados entre 0 y 1 */
    int num_atributos;     /* Cuántos atributos tiene cada fila */
    int clase;             /* Potability: 0 o 1 */
    int eliminar;          /* 1 si ENN/Wilson marca esta fila para quitar */
} Ejemplo;

/* Nodo de la lista dinámica */
typedef struct Nodo {
    Ejemplo dato;
    struct Nodo *sig;
} Nodo;

/* Lista dinámica completa */
typedef struct {
    Nodo *cabeza;
    size_t tam;
    int num_atributos;
    double *min_attr;      /* Mínimos calculados en entrenamiento */
    double *max_attr;      /* Máximos calculados en entrenamiento */
} Dataset;

/* Operaciones básicas de la lista dinámica */
Dataset *crear_dataset(int num_atributos);
int insertar_ejemplo(Dataset *ds, const double *atributos, int clase);
int eliminar_nodo(Dataset *ds, Nodo *objetivo);
void liberar_dataset(Dataset *ds);

/* Carga del CSV y normalización min-max */
int cargar_csv(Dataset *ds, const char *ruta, int descartar_vacios);
int calcular_minmax(Dataset *ds);
int normalizar_ejemplo(const Dataset *ds, Ejemplo *ej);
int normalizar_dataset(Dataset *ds);

#endif
