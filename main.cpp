

#include "declaracionDeFunciones.h"

#include <iostream>
#include <string>
#include <ctime>   // Para time(0)
#include <cstdlib> // Para srand()

using namespace std;

int main() {
    // variables para el ingreso de nombres, para guardar los puntos y llaves
    string jugadores[2];
    int puntajes[2] = {0, 0};
    int llavesGuardadas[2] = {0, 0};

    // necesario para los números aleatorios
    srand(time(0));

    // Ingreso de nombres
    cout << "Ingrese nombre del jugador 1: ";
    cin >> jugadores[0];
    cout << "Ingrese nombre del jugador 2: ";
    cin >> jugadores[1];

    // Ciclo de las tres rondas
    for(int ronda = 1; ronda <= 3; ronda++) {

        // define la ronda para calcular la llave y cofre
        int llaveRequerida = ronda;
        int tesoroRequerido = ronda + 3;

        cout << "\n=== Ronda " << ronda << " ===" << endl;
        cout << "Necesitas Llave " << llaveRequerida << " Y Tesoro " << tesoroRequerido << " para abrir el cofre." << endl;

        // Turno de cada jugador
        for(int jugadorActual = 0; jugadorActual < 2; jugadorActual++) {
            cout << "\nTurno de " << jugadores[jugadorActual] << endl;

            // Tirar dados
            int dados[5];
            tirarDados(dados, 5);

            // Muestra el resultado
            cout << "Resultados de los dados: ";
            for(int i = 0; i < 5; i++) {
                cout << dados[i] << " ";
            }
            cout << endl;


            int puntajeRonda = 0;
            int llaveExtraParaPuntuar = 0;

            bool tieneLlaveTirada = dadoExiste(dados, 5, llaveRequerida);
            bool tieneTesoroTirado = dadoExiste(dados, 5, tesoroRequerido);

            // 1. Apertura por Tirada: Llave y Tesoro ambos en la tirada
            bool cofreAbiertoPorTirada = tieneLlaveTirada && tieneTesoroTirado;

            // 2. abre el cofre con la llave guardada si lo tiene.
            bool puedeUsarLlaveGuardada = (llavesGuardadas[jugadorActual] == llaveRequerida) && tieneTesoroTirado;

            bool cofreAbierto = cofreAbiertoPorTirada || puedeUsarLlaveGuardada;

            // procesa los turnos y acumula los puntos

            if(cofreAbierto) {
                // El cofre se abre
                if (puedeUsarLlaveGuardada) {
                    cout << "¡COFRE ABIERTO! " << jugadores[jugadorActual] << " usa la llave guardada de ronda "
                         << llaveRequerida << endl;
                    llavesGuardadas[jugadorActual] = 0; // si usa la llave guardada se pone en cero
                    llaveExtraParaPuntuar = 1;         // se suma una llave mas con la nueva tirada de dados

                } else {
                    cout << "¡COFRE ABIERTO! Tienes la Llave " << llaveRequerida
                         << " y el Tesoro " << tesoroRequerido << "." << endl;
                }

                // Se llama a la función de puntuación
                puntajeRonda = calcularVentaCofreAbierto(dados, 5, llaveRequerida, tesoroRequerido, llaveExtraParaPuntuar);

            } else {
                // El cofre NO se pudo abrir
                cout << "El cofre no se pudo abrir." << endl;
                // Se llama a la función para vender o guardar llaves
                puntajeRonda = manejarLlaves(dados, 5, llavesGuardadas[jugadorActual]);
            }

            puntajes[jugadorActual] += puntajeRonda;
            cout << "Puntaje de la ronda: " << puntajeRonda << endl;
            cout << "Puntaje total de " << jugadores[jugadorActual] << ": "
                 << puntajes[jugadorActual] << endl;
        }
    }

    // muestra el resultado final
    cout << "\n=== Fin del Juego ===" << endl;
    cout << jugadores[0] << ": " << puntajes[0] << " monedas" << endl;
    cout << jugadores[1] << ": " << puntajes[1] << " monedas" << endl;

    // Determinar ganador
    if(puntajes[0] > puntajes[1]) {
        cout << "¡" << jugadores[0] << " es el ganador!" << endl;
    } else if(puntajes[1] > puntajes[0]) {
        cout << "¡" << jugadores[1] << " es el ganador!" << endl;
    } else {
        cout << "¡Empate!" << endl;
    }

    return 0;
}