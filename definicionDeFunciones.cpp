//
// Created by thian on 12/11/25.
//



// definicion de funciones

#include "declaracionDeFunciones.h"

// Librerías necesarias para el funcionamiento interno de las funciones
#include <iostream>
#include <algorithm>
#include <map>
#include <cstdlib> // Para rand()
#include <vector>

using namespace std;

// retorna el valor de la venta de llaves o el valor base del tesoro
int obtenerValor(int dado) {
    if (dado == 1) return 10;
    if (dado == 2) return 20;
    if (dado == 3) return 30;
    if (dado == 4) return 40;
    if (dado == 5) return 50;
    if (dado == 6) return 60;
    return 0;
}

// Verifica si un dado existe en la tirada
bool dadoExiste(const int dados[], int cantidad, int valor) {
    for (int i = 0; i < cantidad; i++) {
        if (dados[i] == valor) {
            return true;
        }
    }
    return false;
}

void tirarDados(int dados[], int cantidad) {
    for(int i = 0; i < cantidad; i++) {
        dados[i] = rand() % 6 + 1;
    }
}

// Usa llaveExtra para contar la llave guardada
int calcularVentaCofreAbierto(const int dados[], int cantidad, int llaveRequerida, int tesoroRequerido, int llaveExtra) {

    int contadorLlaves = 0;
    int contadorTesoros = 0;

    // 1. verifica la cantidad de llaves y tesoro salieon
    for(int i = 0; i < cantidad; i++) {
        if (dados[i] == llaveRequerida) {
            contadorLlaves++;
        }
        if (dados[i] == tesoroRequerido) {
            contadorTesoros++;
        }
    }

    // SE AÑADE LA LLAVE GUARDADA (llaveExtra) a las llaves disponibles.
    contadorLlaves += llaveExtra;

    // 2. Determina el número de cofres que realmente se abren.
    int cofresAbiertos = min(contadorLlaves, contadorTesoros);

    // 3. Calcular el puntaje
    int valorUnitarioTesoro = obtenerValor(tesoroRequerido);
    int puntaje = cofresAbiertos * valorUnitarioTesoro;

    return puntaje;
}

// Esta función maneja la venta de llaves o el guardado
int manejarLlaves(const int dados[], int cantidad, int &llaveGuardada) {
    map<int, int> inventarioLlaves;
    int puntajeVenta = 0;

    // 1. Crea el inventario de llaves (Dados 1, 2, 3)
    for(int i = 0; i < cantidad; i++) {
        if(dados[i] >= 1 && dados[i] <= 3) {
            inventarioLlaves[dados[i]]++;
        }
    }

    // 2. Muestra llaves disponibles
    cout << "--- Llaves Obtenidas ---" << endl;
    for (auto const& [llave, count] : inventarioLlaves) {
        if (count > 0) {
            cout << count << "x Llave tipo " << llave << " (Valor: " << obtenerValor(llave) << " monedas)" << endl;
        }
    }
    cout << "------------------------" << endl;

    if (inventarioLlaves.empty()) {
        cout << "No obtuviste llaves para vender o guardar." << endl;
        return 0;
    }

    // 3. Pregunta al usuario qué quiere hacer
    int opcion = 0;
    while (opcion < 1 || opcion > 2) {
        cout << "¿Qué deseas hacer?" << endl;
        cout << "1. Vender todas las llaves obtenidas" << endl;
        cout << "2. Guardar una llave para la siguiente ronda" << endl;
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            opcion = 0;
        }
    }

    if(opcion == 1) {
        // Vender todas las llaves
        for (auto const& [llave, count] : inventarioLlaves) {
            puntajeVenta += count * obtenerValor(llave);
        }
        cout << "Vendiste todas las llaves por " << puntajeVenta << " monedas de oro." << endl;
    } else if(opcion == 2) {
        // Guardar una llave
        int llaveElegida = 0;
        bool llaveDisponible = false;

        while (!llaveDisponible) {
            cout << "¿Qué llave quieres guardar? (1-Madera, 2-Piedra, 3-Metal): ";
            if (!(cin >> llaveElegida)) {
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            if (llaveElegida >= 1 && llaveElegida <= 3 && inventarioLlaves[llaveElegida] > 0) {
                llaveGuardada = llaveElegida;
                llaveDisponible = true;
                cout << "Has guardado la Llave tipo " << llaveElegida << ". El resto de las llaves se descarta." << endl;
            } else {
                cout << "¡No tienes esa llave disponible! Intenta de nuevo." << endl;
            }
        }

        puntajeVenta = 0; // El puntaje es CERO si elige guardar
    }

    return puntajeVenta;
}