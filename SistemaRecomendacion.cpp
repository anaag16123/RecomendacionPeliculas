#include <iostream>
#include <iomanip>
#include <cstdlib> // Para rand()
#include <ctime>   // Para time()
#include "SistemaRecomendacion.h"
using namespace std;

// Funcion auxiliar: pide un numero y no deja continuar
// hasta que este entre 1 y 10 (rango valido segun el enunciado)
int pedirValorValido() {
    int valor;
    cin >> valor;

    while (valor < 1 || valor > 10) {
        cout << "  Valor invalido, debe estar entre 1 y 10. Intenta de nuevo: ";
        cin >> valor;
    }

    return valor;
}

void SistemaRecomendacion::definirDimensiones(int u, int g, int p) {
    usuarios = u;
    generos = g;
    peliculas = p;
}

// Le pone nombres reales a los generos, y nombres genericos
// numerados a las peliculas, para que la salida se vea con sentido
void SistemaRecomendacion::asignarNombresPorDefecto() {

    string listaGeneros[5] = {"Accion", "Comedia", "Drama", "Terror", "Romance"};
    for (int j = 0; j < generos; j++) {
        nombresGeneros[j] = listaGeneros[j];
    }

    for (int k = 0; k < peliculas; k++) {
        nombresPeliculas[k] = "Pelicula " + to_string(k + 1);
    }
}

// ---------- Ingreso manual ----------

void SistemaRecomendacion::llenarMatrizU() {
    cout << "\nAhora vamos a calificar, del 1 al 10, que tanto le gusta\n";
    cout << "a cada usuario cada genero de pelicula.\n";
    cout << "Ejemplo: si a un usuario casi no le gusta el Terror, pon un numero bajo (1-3).\n";
    cout << "Si le encanta la Comedia, pon un numero alto (8-10).\n\n";

    for (int i = 0; i < usuarios; i++) {
        cout << "-- Usuario " << i << " --\n";
        for (int j = 0; j < generos; j++) {
            cout << "  Que tanto le gusta " << nombresGeneros[j] << " (1-10)? ";
            U[i][j] = pedirValorValido();
        }
    }
}

void SistemaRecomendacion::llenarMatrizG() {
    cout << "\nAhora vamos a calificar, del 1 al 10, que tanto pertenece\n";
    cout << "cada pelicula a cada genero (una pelicula puede ser un poco de varios generos).\n";
    cout << "Ejemplo: una pelicula de accion pura tendria Accion=10, Comedia=1.\n\n";

    for (int j = 0; j < generos; j++) {
        cout << "-- Genero: " << nombresGeneros[j] << " --\n";
        for (int k = 0; k < peliculas; k++) {
            cout << "  Que tanto pertenece " << nombresPeliculas[k]
                 << " a este genero (1-10)? ";
            G[j][k] = pedirValorValido();
        }
    }
}

// ---------- Ingreso aleatorio ----------

void SistemaRecomendacion::llenarMatrizUAleatoria() {
    for (int i = 0; i < usuarios; i++) {
        for (int j = 0; j < generos; j++) {
            U[i][j] = (rand() % 10) + 1;
        }
    }
}

void SistemaRecomendacion::llenarMatrizGAleatoria() {
    for (int j = 0; j < generos; j++) {
        for (int k = 0; k < peliculas; k++) {
            G[j][k] = (rand() % 10) + 1;
        }
    }
}

// ---------- Calculo de R (por capas de genero) ----------

void SistemaRecomendacion::calcularR() {
    for (int i = 0; i < usuarios; i++)
        for (int k = 0; k < peliculas; k++)
            R[i][k] = 0;

    for (int j = 0; j < generos; j++)
        for (int i = 0; i < usuarios; i++)
            for (int k = 0; k < peliculas; k++)
                R[i][k] = R[i][k] + U[i][j] * G[j][k];
}

// ---------- Mostrar resultados ----------

void SistemaRecomendacion::mostrarMatrizR() {
    cout << "\n=======================================\n";
    cout << "   MATRIZ DE RECOMENDACIONES (R)\n";
    cout << "=======================================\n\n";

    cout << setw(12) << " ";
    for (int k = 0; k < peliculas; k++)
        cout << setw(6) << nombresPeliculas[k].substr(0, 5);
    cout << "\n";

    for (int i = 0; i < usuarios; i++) {
        cout << "Usuario" << i << setw(4) << " ";
        for (int k = 0; k < peliculas; k++)
            cout << setw(6) << R[i][k];
        cout << "\n";
    }
    cout << "\n";
}

void SistemaRecomendacion::recomendarMejorPelicula(int usuario) {
    int mejorPelicula = 0;
    int mejorAfinidad = R[usuario][0];

    for (int k = 1; k < peliculas; k++) {
        if (R[usuario][k] > mejorAfinidad) {
            mejorAfinidad = R[usuario][k];
            mejorPelicula = k;
        }
    }

    int generoFavorito = 0;
    int mejorGustoGenero = U[usuario][0];
    for (int j = 1; j < generos; j++) {
        if (U[usuario][j] > mejorGustoGenero) {
            mejorGustoGenero = U[usuario][j];
            generoFavorito = j;
        }
    }

    cout << "\n--> Para el Usuario" << usuario << " la mejor recomendacion es: "
         << nombresPeliculas[mejorPelicula]
         << " (afinidad: " << mejorAfinidad << ")\n";
    cout << "    Su genero favorito es " << nombresGeneros[generoFavorito]
         << " (le puso " << mejorGustoGenero << "/10)\n";
}

int SistemaRecomendacion::getUsuarios() {
    return usuarios;
}