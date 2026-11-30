#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>
#include <cmath>
using namespace std;

#define CANT_GENES 8
#define TAM_POBLACION 6
#define GENERACIONES 5
#define TASA_SELECCION 0.8
#define TASA_MUTACION 0.1
#define PUNTO_CORTE 0.5

int calcularFitness(const vector<int>& individuo) {
    int fitness = 0;
    for (int gen : individuo) fitness += gen;
    return fitness;
}

// En este ejercicio, un cromosoma binario es una aberracion
// si no contiene ningun uno.
bool esAberracion(const vector<int>& individuo) {
    int fitness = calcularFitness(individuo);
    return fitness == 0;
}

vector<vector<int>> generarPoblacionInicial() {
    vector<vector<int>> poblacion;

    while (poblacion.size() < TAM_POBLACION) {
        vector<int> individuo(CANT_GENES);
        for (int j = 0; j < CANT_GENES; j++) {
            individuo[j] = rand() % 2;
        }
        if (!esAberracion(individuo)) {
            poblacion.push_back(individuo);
        }
    }
    return poblacion;
}

vector<int> calcularFitnessAcumulados(const vector<vector<int>>& poblacion) {
    vector<int> fitnessAcumulados;
    int acumulado = 0;
    for (const vector<int>& individuo : poblacion) {
        acumulado += calcularFitness(individuo);
        fitnessAcumulados.push_back(acumulado);
    }
    return fitnessAcumulados;
}

// Seleccionamos padres con seleccion por ruleta.
vector<vector<int>> seleccion(const vector<vector<int>>& poblacion) {
    vector<int> fitnessAcumulados = calcularFitnessAcumulados(poblacion);
    int fitnessTotal = fitnessAcumulados.back();
    int cantidadPadres = (int)round(poblacion.size() * TASA_SELECCION);

    vector<vector<int>> padres;

    for (int i = 0; i < cantidadPadres; i++) {
        int ticket = rand() % fitnessTotal;
        int indice = 0;

        // Busca el primer acumulado estrictamente mayor que el ticket
        while (ticket >= fitnessAcumulados[indice]) {
            indice++;
        }
        padres.push_back(poblacion[indice]);
    }

    return padres;
}

vector<int> generarHijo(const vector<int>& padre,
                        const vector<int>& madre) {
    int puntoDeCorte = (int)round(PUNTO_CORTE * padre.size());
    vector<int> hijo;
    for (int i = 0; i < puntoDeCorte; i++) {
        hijo.push_back(padre[i]);
    }
    for (int i = puntoDeCorte; i < madre.size(); i++) {
        hijo.push_back(madre[i]);
    }
    return hijo;
}


// Genera un hijo por cada pareja ordenada de indices distintos.
// Los individuos originales permanecen disponibles para el reemplazo.
void casamiento(vector<vector<int>>& poblacion,
                const vector<vector<int>>& padres) {
    for (int i = 0; i < padres.size(); i++) {
        for (int j = 0; j < padres.size(); j++) {
            if (i != j) {
                vector<int> hijo =
                    generarHijo(padres[i], padres[j]);

                if (!esAberracion(hijo)) {
                    poblacion.push_back(hijo);
                }
            }
        }
    }
}

void mutarIndividuo(vector<int>& individuo) {
    int cantidadMutaciones = (int)round(individuo.size() * TASA_MUTACION);

    // Cada intento elige una posicion y niega su bit.
    // Una posicion puede repetirse y volver a cambiar.
    for (int i = 0; i < cantidadMutaciones; i++) {
        int posicion = rand() % individuo.size();
        individuo[posicion] = !individuo[posicion];
    }
}

// Genera una version mutada de cada padre de forma independiente
// del casamiento, sin modificar los padres originales.
void mutacion(vector<vector<int>>& poblacion,
              const vector<vector<int>>& padres) {
    for (int i = 0; i < padres.size(); i++) {
        vector<int> individuoMutado = padres[i];
        mutarIndividuo(individuoMutado);

        if (!esAberracion(individuoMutado)) {
            poblacion.push_back(individuoMutado);
        }
    }
}

// Conserva los TAM_POBLACION mejores entre la poblacion actual,
// los hijos y las versiones mutadas de los padres.
// (se permiten cromosomas repetidos)
void regenerarPoblacion(vector<vector<int>>& poblacion) {
    sort(poblacion.begin(), poblacion.end(),
         [](const vector<int>& a, const vector<int>& b) {
             return calcularFitness(a) > calcularFitness(b);
         });

    if (poblacion.size() > TAM_POBLACION) {
        poblacion.erase(poblacion.begin() + TAM_POBLACION,
                        poblacion.end());
    }
}

void imprimirIndividuo(const vector<int>& individuo) {
    for (int gen : individuo) cout << gen << " ";
    cout << endl;
}

int main() {
    srand(time(nullptr));

    vector<vector<int>> poblacion = generarPoblacionInicial();
    regenerarPoblacion(poblacion);

    vector<int> mejorIndividuo = poblacion.front();
    int mejorFitness = calcularFitness(mejorIndividuo);
    cout << "Generacion 0 | Mejor fitness: " << mejorFitness << endl;

    for (int i = 1; i <= GENERACIONES; i++) {
        vector<vector<int>> padres = seleccion(poblacion);

        casamiento(poblacion, padres);
        mutacion(poblacion, padres);
        regenerarPoblacion(poblacion);

        int fitnessActual = calcularFitness(poblacion.front());
        cout << "Generacion " << i << " | Mejor fitness: " << fitnessActual << endl;

        // Conserva el primer mejor individuo encontrado en caso de empate.
        if (fitnessActual > mejorFitness) {
            mejorFitness = fitnessActual;
            mejorIndividuo = poblacion.front();
        }
    }

    cout << "\nMejor cromosoma encontrado: ";
    imprimirIndividuo(mejorIndividuo);
    cout << "Mejor fitness encontrado: " << mejorFitness << endl;

    return 0;
}
