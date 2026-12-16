#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <ctime>
using namespace std;

#define ALFA 1
#define ITERACIONES 1000
#define ZONAS 8

struct Antena{
    char nombre;
    int costo;
    vector<int> zonas;
};

void imprimir() {
    cout << "Zonas por cubrir: " << ZONAS << endl;
    cout << " Alfa: " << ALFA << endl;
    cout << "Iteraciones: " << ITERACIONES << endl;

    cout << "Antenas seleccionadas: [";
    // For
    cout << "]\n";

    cout << "Aportes de cobertura:" << endl;
    // for

    cout << "Zonas cubiertas: [";
    // for
    cout << "]\nCosto total: " << endl;
    cout << "Cantidad de antenas: " << endl;
}

int main() {
    const vector<Antena> antenas{
        {'A', 8, {1, 2, 3}},
        {'B', 7, {2, 3, 5}},
        {'C', 9, {3, 4, 5, 6}},
        {'D', 6, {4, 6, 7}},
        {'E', 8, {6, 7, 8}},
        {'F', 4, {1, 5, 8}},
        {'G', 5, {2, 4}},
        {'H', 7, {1, 7, 8}}
    };
    srand(time(nullptr));


    return 0;
}
