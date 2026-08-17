# Sistema de Recomendación de Películas

Programa en C++ que calcula una matriz de recomendaciones personalizadas para usuarios de una plataforma de streaming, combinando sus preferencias de género con el índice de coincidencia de cada película.

## El problema

Se tienen dos matrices:
- **U (usuarios x géneros):** qué tanto le gusta a cada usuario cada género, del 1 al 10.
- **G (géneros x películas):** qué tanto pertenece cada película a cada género, del 1 al 10.

El objetivo es calcular **R (usuarios x películas)**, que representa la afinidad de cada usuario con cada película, multiplicando U y G.

## Qué hace diferente esta solución

La forma típica de resolver esto es la multiplicación de matrices "de libro": por cada usuario y cada película, sumar el aporte de los géneros uno por uno.

Acá se usa un enfoque distinto: **se recorre por género en vez de por usuario-película**. Como solo hay 5 géneros (mucho menos que los 100 usuarios o las 50 películas), el algoritmo calcula, género por género, cuánto le aporta ese género a *toda* la matriz de recomendaciones, y va acumulando esas capas hasta completar el resultado final.

Es matemáticamente equivalente a la multiplicación normal, pero cambia el orden en que se construye la solución: en vez de llenar celda por celda, se arma por capas superpuestas, una por cada género.

## Cosas que se le agregaron más allá del diseño inicial

- **Ingreso manual o aleatorio:** se puede llenar las matrices celda por celda (útil para probar con pocos datos) o generarlas automáticamente con valores aleatorios entre 1 y 10, pensado para el tamaño real del problema (100x5 y 5x50), donde llenar todo a mano sería poco práctico.
- **Nombres reales en vez de solo números:** los géneros tienen nombre (Acción, Comedia, Drama, Terror, Romance) y las películas también, para que el resultado se entienda sin tener que adivinar qué representa cada posición.
- **Validaciones de entrada:** el programa no deja ingresar valores fuera del rango 1-10, ni cantidades de usuarios/géneros/películas por fuera de los máximos permitidos, ni consultar un usuario que no existe.
- **Consulta interactiva:** después de calcular la matriz completa, se puede preguntar por la mejor recomendación de un usuario específico, y el programa indica también cuál es su género favorito para dar contexto sobre por qué se recomendó esa película.
- **Organización en varios archivos:** la lógica está separada en una clase (`SistemaRecomendacion.h` / `.cpp`), dejando el `main.cpp` solo con el flujo del programa.

## Cómo compilar y correr

```bash
g++ main.cpp SistemaRecomendacion.cpp -o programa
./programa
```


