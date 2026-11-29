#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
using namespace std;

#define CANT_GENES 6
#define TAM_POBLACION 5


int calcularFitness(const vector<int>& individuo) {
    int fitness = 0;
    for (int i = 0; i < individuo.size(); i++) {
        fitness += individuo[i];
    }
    return fitness;
}


bool esAberracion(const vector<int>& individuo){
    int fitness = calcularFitness(individuo);
    return fitness == 0;
}

vector<vector<int>> generarPoblacion() {
    vector<vector<int>> poblacion;

    while (poblacion.size() < TAM_POBLACION) {
        vector<int> individuo(CANT_GENES);

        // Generamos individuo
        for (int j = 0; j < CANT_GENES; j++) {
            individuo[j] = rand() % 2;
        }

        // Verificamos que sea un individuo válido
        if (!esAberracion(individuo)){
            // Agregamos el nuevo individuo a la poblacion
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

void imprimirPoblacion(const vector<vector<int>>& poblacion) {
    for (int i = 0; i < poblacion.size(); i++) {
        cout << "Individuo " << i + 1 << ": ";
        imprimirIndividuo(poblacion[i]);
        int fitness = calcularFitness(poblacion[i]);
        cout << "| Fitness: " << fitness << endl;
    }
}

void imprimirMejorIndividuo(const vector<vector<int>>& poblacion) {
    int mejorFitness = -1;
    int mejorIndividuo = -1;

    for (int i = 0; i < poblacion.size(); i++) {
        int fitness = calcularFitness(poblacion[i]);
        if (mejorFitness < fitness) {
            mejorFitness = fitness;
            mejorIndividuo = i;
        }
    }

    cout << "\nMejor individuo: " << mejorIndividuo + 1 << endl;
    cout << "Cromosoma: ";
    imprimirIndividuo(poblacion[mejorIndividuo]);
    cout << "\nFitness: " << mejorFitness << endl;
}

int main() {
    srand(time(nullptr));
    
    vector<vector<int>> poblacion = generarPoblacion();

    cout << "Poblacion inicial: " << endl;
    imprimirPoblacion(poblacion);
    imprimirMejorIndividuo(poblacion);

    return 0;
}
