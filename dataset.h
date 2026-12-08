#ifndef DATASET_H
#define DATASET_H

#include <stddef.h>

typedef struct {
    double *atributos;
    double *norm;
    int num_atributos;
    int clase;
    int eliminar;
} Ejemplo;

typedef struct Nodo {
    Ejemplo dato;
    struct Nodo *sig;
} Nodo;

typedef struct {
    Nodo *cabeza;
    size_t tam;
    int num_atributos;
    double *min_attr;
    double *max_attr;
} Dataset;

Dataset *crear_dataset(int num_atributos);
int insertar_ejemplo(Dataset *ds, const double *atributos, int clase);
int eliminar_nodo(Dataset *ds, Nodo *objetivo);
void liberar_dataset(Dataset *ds);

int cargar_csv(Dataset *ds, const char *ruta, int descartar_vacios);
int dividir_train_test(const Dataset *origen, Dataset *train, Dataset *test,
                       double prop_train, unsigned int semilla);
int normalizar_dataset(Dataset *ds);
int normalizar_con_referencia(const Dataset *ref, Dataset *objetivo);
double distancia_euclidea(const Ejemplo *a, const Ejemplo *b);

#endif
