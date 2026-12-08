# Práctica de Algoritmia: K-NN y ENN

Hecho por Victoria Lazcano y Lucía Gaztelu.

## ¿De qué trata el proyecto?
Clasificamos muestras de agua como potables (`1`) o no potables (`0`) usando el archivo `water_potability.csv` (2011 ejemplos y 9 atributos numéricos), mediante una lista enlazada dinámica y los algoritmos K-NN y ENN.

## Archivos del proyecto
- `dataset.h` y `dataset.c`: cargan el CSV en una lista enlazada, calculan mínimos y máximos, normalizan los datos entre `0` y `1`, calculan la distancia euclídea y liberan la memoria.
- `algoritmos.h` y `algoritmos.c`: implementan K-NN, el marcado de ejemplos ruidosos con ENN y la evaluación Leave-One-Out (LOO).
- `main_k1.c`, `main_k3.c`, `main_k5.c`, `main_k7.c`, `main_k9.c`, `main_k11.c`: programas para probar distintos valores de `k`.
- `water_potability.csv`: dataset de potabilidad del agua.

## Cómo compilar y ejecutar
Ejemplo con `k = 1`:

```bash
gcc -Wall -Wextra main_k1.c dataset.c algoritmos.c -o knn_k1 -lm
./knn_k1
```

Para otros valores de `k`, se cambia `main_k1.c` y el nombre del ejecutable por el que corresponda (`k3`, `k5`, `k7`, `k9` o `k11`).

## Resultados
| k | LOO antes de ENN | Marcados por ENN | LOO después de ENN |
| --- | --- | --- | --- |
| 1 | 60.47% | 691 | 96.74% |
| 3 | 62.41% | 705 | 93.03% |
| 5 | 62.51% | 698 | 92.00% |
| 7 | 63.35% | 734 | 92.56% |
| 9 | 64.40% | 718 | 90.87% |
| 11 | 64.20% | 726 | 90.82% |

## Comentarios
- Normalizar ayuda a que ningún atributo domine por tener números más grandes que otros.
- En LOO no se compara un ejemplo consigo mismo para no falsear el acierto, y al subir `k` antes de ENN el acierto mejora poco a poco (hasta el `64.40%` en `k = 9`).
- Después de marcar con ENN, el acierto sube por encima del `90%` porque se apartan ejemplos que molestaban en la frontera, aunque hay que tener en cuenta que se evalúa sobre el conjunto ya filtrado (en datos nuevos sin limpiar sería más bajo).
- Como mejora pendiente queda separar en entrenamiento y prueba (80%/20%) evaluando el test sin limpiar y añadir la matriz de confusión.


