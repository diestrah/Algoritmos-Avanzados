#include <iostream>
#include <vector>
#include <ctime>
#include <cmath>
#include <cstdlib>
using namespace std;

#define PROB_MUTAR 0.1
#define PUNTO_CORTE 0.5

void imprimirIndividuo(const vector<int>& individuo) {
    for (int i = 0; i < individuo.size(); i++)
        cout << individuo[i] << " ";
    cout << endl;
}

void mutarIndividuo(vector<int>& hijo) {
    // Si hay una probabilidad para mutar...
    if (rand() % 100 < PROB_MUTAR * 100) {
        // altera un bit en (0; hijo.size()-1)
        int i = rand() % hijo.size();
        hijo[i] = !hijo[i];
    }
}

void invertirIndividuo(vector<int>& individuo) {
    // Invertimos todos los bits del individuo
    for (int i = 0; i < individuo.size(); i++) {
        individuo[i] = !individuo[i];
    }
}

// Genera un hijo intercambiando los segmentos finales de los padres
vector<int> cruceDeUnPunto(const vector<int>& padre,
                           const vector<int>& madre) {
    // Calculamos el punto de corte
    int puntoDeCorte = (int)round(PUNTO_CORTE * padre.size());
    cout << "Punto de corte: " << puntoDeCorte << endl;

    vector<int> hijo;
    // Llenamos la primera mitad del hijo con los genes del padre
    for (int i = 0; i < puntoDeCorte; i++) {
        hijo.push_back(padre[i]);
    }
    // Lenamos la otra mitad del hijo con los genes de la madre
    for (int i = puntoDeCorte; i < madre.size(); i++) {
        hijo.push_back(madre[i]);
    }

    return hijo;
}

// Genera un hijo eligiendo el origen de cada gen aleatoriamente
vector<int> cruceUniforme(const vector<int>& padre,
                          const vector<int>& madre) {
    vector<int> hijo;
    int cantidadGenes = padre.size();

    for (int i = 0; i < cantidadGenes; i++) {
        int gen = rand() % 2 ? padre[i] : madre[i];
        hijo.push_back(gen);
    }

    return hijo;
}

int main() {
    srand(time(nullptr));
    vector<int> padre{1, 1, 0, 0, 1, 0};
    vector<int> madre{0, 0, 1, 1, 0, 1};
    vector<int> hijo;

    cout << "Padre: ";
    imprimirIndividuo(padre);
    cout << "Madre: ";
    imprimirIndividuo(madre);

    // Cruce de un punto
    cout << "\nCruce de un punto:" << endl;
    hijo = cruceDeUnPunto(padre, madre);

    cout << "\nAntes de mutar:" << endl;
    imprimirIndividuo(hijo);

    mutarIndividuo(hijo);
    cout << "\nDespues de mutar:" << endl;
    imprimirIndividuo(hijo);


    // Cruce uniforme
    cout << "\nCruce uniforme:" << endl;
    hijo = cruceUniforme(padre, madre);

    cout << "\nAntes de mutar:" << endl;
    imprimirIndividuo(hijo);

    mutarIndividuo(hijo);
    cout << "\nDespues de mutar:" << endl;
    imprimirIndividuo(hijo);


    // Ver inversión
    cout << "\nEjemplo de inversion:" << endl;
    hijo = cruceDeUnPunto(padre, madre);
    cout << "\nAntes de invertir:" << endl;
    imprimirIndividuo(hijo);

    invertirIndividuo(hijo);
    cout << "\nDespues de invertir:" << endl;
    imprimirIndividuo(hijo);

    return 0;
}
