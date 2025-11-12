//
// Created by thian on 12/11/25.
//


// declaracion de funciones

#ifndef JUEGO_TESORO_H
#define JUEGO_TESORO_H

// funcion que controla el lanzamiento de dados
void tirarDados(int dados[], int cantidad);

// Comprueba si un dado (valor) existe en el array.
bool dadoExiste(const int dados[], int cantidad, int valor);

// calcula la venta del cofre abierto (cofre* la cantidad de llaves).
// Se añade 'llaveExtra' para la corrección de puntuación si se usa la llave guardada.
int calcularVentaCofreAbierto(const int dados[], int cantidad, int llaveRequerida, int tesoroRequerido, int llaveExtra);

// si el cofre no se abrio, vende las llaves o se guarda uno
int manejarLlaves(const int dados[], int cantidad, int &llaveGuardada);

#endif