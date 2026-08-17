#ifndef SISTEMA_RECOMENDACION_H
#define SISTEMA_RECOMENDACION_H

#include <string>
using namespace std;

// Estos topes coinciden con lo que pide el problema:
// U es 100x5, G es 5x50, entonces R queda en 100x50
const int MAX_USUARIOS = 100;
const int MAX_GENEROS = 5;
const int MAX_PELICULAS = 50;

// Esta clase agrupa todo el sistema de recomendacion:
// las matrices, los nombres, y las funciones que las manejan
class SistemaRecomendacion {
private:
    int U[MAX_USUARIOS][MAX_GENEROS];
    int G[MAX_GENEROS][MAX_PELICULAS];
    int R[MAX_USUARIOS][MAX_PELICULAS];
    int usuarios, generos, peliculas;

    // Aqui guardamos los nombres para que la salida tenga sentido
    string nombresGeneros[MAX_GENEROS];
    string nombresPeliculas[MAX_PELICULAS];

public:
    void definirDimensiones(int u, int g, int p);

    // Le pone nombres por defecto a generos y peliculas
    void asignarNombresPorDefecto();

    // Ingreso manual, celda por celda (util para matrices pequeñas de prueba)
    void llenarMatrizU();
    void llenarMatrizG();

    // Ingreso automatico con valores aleatorios entre 1 y 10
    void llenarMatrizUAleatoria();
    void llenarMatrizGAleatoria();

    void calcularR();
    void mostrarMatrizR();
    void recomendarMejorPelicula(int usuario);
    int getUsuarios();
};

#endif