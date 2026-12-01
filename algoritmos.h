#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "dataset.h"
#include <stddef.h>

/* Clasifica 'objetivo' usando hasta 'k' vecinos de 'ds'.
 * Si 'excluir' != NULL, ignora ese nodo concreto (útil para leave-one-out y ENN).
 * Ignora nodos con eliminar != 0.
 * Devuelve 0 o 1, o -1 si hay error. */
int predecir_knn(const Dataset *ds, const Ejemplo *objetivo, size_t k, const Nodo *excluir);

/* Marca con eliminar = 1 los ejemplos de 'ds' cuya predicción con 'k' vecinos
 * (excluyendo el propio nodo) no coincida con su clase real.
 * Devuelve cuántos ejemplos se han marcado, o -1 si hay error. */
long aplicar_enn(Dataset *ds, size_t k);

/* Calcula el porcentaje de acierto (0.0 a 100.0) usando leave-one-out
 * sobre los ejemplos activos (eliminar == 0). */
double evaluar_loo(const Dataset *ds, size_t k);

#endif
