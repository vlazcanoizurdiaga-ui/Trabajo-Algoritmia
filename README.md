
```markdown
# Práctica de Algoritmia: K-NN y ENN

Hecho por Victoria Lazcano y Lucía Gaztelu.

## ¿De qué trata el proyecto?
Clasificamos muestras de agua como potables (`1`) o no potables (`0`) usando el archivo `water_potability.csv` (2011 ejemplos válidos sin vacíos y 9 atributos numéricos), mediante una lista enlazada dinámica, partición 80/20 (semilla 42: 1619 en train y 392 en test) y los algoritmos K-NN y ENN.

## Archivos del proyecto
- `dataset.h` y `dataset.c`: cargan el CSV en una lista enlazada, dividen en train y test, calculan mínimos y máximos en train, normalizan los datos entre `0` y `1`, calculan la distancia euclídea y liberan la memoria.
- `algoritmos.h` y `algoritmos.c`: implementan K-NN (con desempate hacia clase `0`), el marcado y eliminación en dos fases con ENN sobre train, la evaluación Leave-One-Out (LOO) y la evaluación sobre test.
- `main.c`: ejecuta el flujo completo de carga, partición 80/20, normalización, prueba valores impares de `k` (`1, 3, 5, 7, 9, 11`), aplica ENN en train con el mejor `k` de LOO y muestra los resultados.
- `water_potability.csv`: dataset de potabilidad del agua.

## Cómo compilar y ejecutar
```bash
gcc -Wall -Wextra -std=c11 main.c dataset.c algoritmos.c -lm -o knn
./knn

```

## Resultados (semilla 42, train 1619 / test 392)

| k | LOO train sin ENN | Test sin ENN | LOO train tras ENN (k=11) | Test tras ENN (k=11) |
| --- | --- | --- | --- | --- |
| 1 | 60.22% | 59.18% | - | - |
| 3 | 62.38% | 60.71% | - | - |
| 5 | 63.87% | 61.22% | - | - |
| 7 | 63.37% | 61.48% | - | - |
| 9 | 63.37% | 64.29% | - | - |
| 11 | 64.61% | 63.78% | 90.52% | 59.18% |

Con ENN (`k = 11` en train) se marcan y eliminan 585 ejemplos, quedando 1034 en train.

## Comentarios

* Normalizar ayuda a que ningún atributo domine por tener números más grandes que otros, calculando min y max solo en train para no filtrar información de test.


* En LOO no se compara un ejemplo consigo mismo para no falsear el acierto, y al subir `k` antes de ENN el LOO en train mejora hasta el `64.61%` en `k = 11` (y en test llega al `64.29%` en `k = 9`).


* Después de aplicar ENN en train, el LOO interno sube al `90.52%` porque se quitan ejemplos conflictivos del entrenamiento, mientras que en test baja al `59.18%` al evaluarse sobre datos nuevos sin limpiar.


```

```
