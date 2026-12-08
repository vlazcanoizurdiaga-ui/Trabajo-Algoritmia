#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "dataset.h"
#include <stddef.h>

int predecir_knn(const Dataset *ds, const Ejemplo *objetivo, size_t k, const Nodo *excluir);
long aplicar_enn(Dataset *ds, size_t k);
long depurar_marcados_enn(Dataset *ds);
double evaluar_loo(const Dataset *ds, size_t k);
double evaluar_test(const Dataset *ds_train, const Dataset *ds_test, size_t k);

#endif
