#include <iostream>
#include <cstdlib>
#include <ctime>
#include "SistemaRecomendacion.h"
using namespace std;

// Funcion auxiliar: pide una dimension y no deja continuar
// hasta que este entre 1 y el maximo permitido
int pedirDimensionValida(string nombreCosa, int maximo) {
    int valor;
    cout << "Cuantos " << nombreCosa << " vas a ingresar? (max " << maximo << "): ";
    cin >> valor;

    while (valor < 1 || valor > maximo) {
        cout << "  Numero invalido, debe estar entre 1 y " << maximo << ". Intenta de nuevo: ";
        cin >> valor;
    }

    return valor;
}

int main() {

    // Semilla para que los numeros aleatorios cambien cada vez que se corre
    srand(time(0));

    SistemaRecomendacion sistema;

    cout << "=======================================\n";
    cout << "  SISTEMA DE RECOMENDACION DE PELICULAS\n";
    cout << "=======================================\n\n";

    int usuarios = pedirDimensionValida("usuarios", MAX_USUARIOS);
    int generos = pedirDimensionValida("generos", MAX_GENEROS);
    int peliculas = pedirDimensionValida("peliculas", MAX_PELICULAS);

    sistema.definirDimensiones(usuarios, generos, peliculas);
    sistema.asignarNombresPorDefecto();

    // Le preguntamos al usuario como quiere llenar las matrices
    int modoIngreso;
    cout << "\nComo quieres ingresar los datos?\n";
    cout << "1 = Manual (recomendado para matrices pequeñas de prueba)\n";
    cout << "2 = Aleatorio (recomendado para matrices grandes, ej: 100x5 y 5x50)\n";
    cout << "Opcion: ";
    cin >> modoIngreso;

    while (modoIngreso != 1 && modoIngreso != 2) {
        cout << "Opcion invalida, escribe 1 o 2: ";
        cin >> modoIngreso;
    }

    if (modoIngreso == 1) {
        cout << "\n--- Ingreso de la matriz U (usuarios x generos) ---\n";
        sistema.llenarMatrizU();

        cout << "\n--- Ingreso de la matriz G (generos x peliculas) ---\n";
        sistema.llenarMatrizG();
    } else {
        sistema.llenarMatrizUAleatoria();
        sistema.llenarMatrizGAleatoria();
        cout << "\nMatrices generadas aleatoriamente con exito.\n";
    }

    // Calculamos R usando el algoritmo por capas de genero
    sistema.calcularR();
    sistema.mostrarMatrizR();

    // Menu para consultar recomendaciones de usuarios especificos
    int opcion;
    do {
        cout << "Quieres ver la mejor recomendacion de algun usuario? (1 = si, 0 = no): ";
        cin >> opcion;

        if (opcion == 1) {
            int usuarioConsulta;
            cout << "Ingresa el numero de usuario (0 a " << sistema.getUsuarios() - 1 << "): ";
            cin >> usuarioConsulta;

            // Validamos que el usuario exista antes de buscar su recomendacion
            if (usuarioConsulta < 0 || usuarioConsulta >= sistema.getUsuarios()) {
                cout << "Ese usuario no existe, intenta con un numero valido.\n";
            } else {
                sistema.recomendarMejorPelicula(usuarioConsulta);
            }
        }
    } while (opcion == 1);

    cout << "\nGracias por usar el sistema de recomendaciones!\n";
    return 0;
}