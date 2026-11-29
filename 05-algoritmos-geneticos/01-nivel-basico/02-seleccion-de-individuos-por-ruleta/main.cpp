#include <iostream>
#include <vector>
#include <ctime>
#include <cmath>
#include <cstdlib>
using namespace std;

#define TAM_POBLACION 5
#define CANT_GENES 6
#define TASA_SELECCION 0.6

/*----------------------------------------------------------------------------*/
/* Inicio seccion reciclada del ejercicio anterior */
/*----------------------------------------------------------------------------*/

int calcularFitness(const vector<int>& individuo) {
    int fitness = 0;
    for (int i = 0; i < individuo.size(); i++) {
        fitness += individuo[i];
    }
    return fitness;
}


bool esAberracion(const vector<int>& individuo) {
    int fitness = calcularFitness(individuo);
    return fitness == 0;
}

vector<vector<int>> generarPoblacion() {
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

void imprimirIndividuo(const vector<int>& individuo) {
    for (int i = 0; i < individuo.size(); i++) {
        cout << individuo[i] << " ";
    }
}

void    imprimirPoblacion(const vector<vector<int>>& poblacion) {
    for (int i = 0; i < poblacion.size(); i++) {
        cout << "Individuo " << i + 1 << ": ";
        imprimirIndividuo(poblacion[i]);
        int fitness = calcularFitness(poblacion[i]);
        cout << "| Fitness: " << fitness << endl;
    }
}

/*----------------------------------------------------------------------------*/
/* Fin seccion reciclada del ejercicio anterior /*
/*----------------------------------------------------------------------------*/

vector<int> calcularSupervivencia(const vector<vector<int>>& poblacion) {
    // Calculamos los acumulados y los almacenaremos en supervivencia
    vector<int> supervivencia;
    int acumulado = 0;

    // supervivencia[i] contiene la suma de fitness desde el individuo 0 hasta i
    for (int i = 0; i < poblacion.size(); i++) {
        acumulado += calcularFitness(poblacion[i]);
        supervivencia.push_back(acumulado);
    }
    // El ultimo acumulado es igual al fitness total
    return supervivencia;
}

vector<vector<int>> seleccionPorRuleta(const vector<vector<int>>& poblacion) {
    vector<vector<int>> padres;
    vector<int> supervivencia = calcularSupervivencia(poblacion);

    // supervivencia.back() contiene el fitness total
    int sumaFitness = supervivencia.back();

    cout << "Fitness acumulados: ";
    for (int acumulado : supervivencia) {
        cout << acumulado << " ";
    }
    cout << "\nFitness total: " << sumaFitness << endl;

    // TASA_SELECCION indica la proporcion que utilizaremos como padres
    int cantidadPadres = (int)round(poblacion.size() * TASA_SELECCION);

    // Generamos la poblacion de padres
    for (int i = 0; i < cantidadPadres; i++) {
        int ticket = rand() % sumaFitness;
        int indice = 0;

        // Buscamos hasta encontrar el primer cuantil mayor al ticket
        while (ticket >= supervivencia[indice]) {
            /* El indice avanzará hasta encontrar el primer acumulado mayor al ticket
             * Ejemplo de representacion grafica de como funciona la eleccion del padre:

             *  Individuo  fitness  Acumulado  Probabilidad  Tickets
             *      0         3         3          3/9       0, 1, 2
             *      1         2         5          2/9       3, 4
             *      2         4         9          4/9       5, 6, 7, 8
             */

            indice++;
        }
        cout << "Ticket: " << ticket
             << " -> Individuo " << indice + 1 << endl;
        // Agregamos el individuo elegido como padre
        padres.push_back(poblacion[indice]);
    }

    return padres;
}

int main() {
    srand(time(nullptr));

    vector<vector<int>> poblacion = generarPoblacion();
    cout << "Poblacion inicial:\n" << endl;
    imprimirPoblacion(poblacion);

    vector<vector<int>> ruleta = seleccionPorRuleta(poblacion);
    cout << "\nSeleccion por ruleta:\n" << endl;
    imprimirPoblacion(ruleta);

    return 0;
}
