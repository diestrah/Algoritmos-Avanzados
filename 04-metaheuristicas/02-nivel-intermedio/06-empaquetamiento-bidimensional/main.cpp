#include <iostream>
#include <algorithm>
#include <vector>
#include <ctime>
#include <climits>
#include <cstdlib>
using namespace std;

#define ALFA 1.0
#define ITERACIONES 1000

struct Trabajo{
    char nombre;
    int duracion;
    int fechaLimite;
    int ganancia;
    double gananciaPorDuracion;
};

struct Seleccion{
    vector<int> fechaFinalizacion;
    vector<char> seleccionados;
    vector<char> noSeleccionados;
    int gananciaTotal = 0;
};


void imprimirTrabajos(const vector<char>& trabajos) {
    for (int i = 0; i < trabajos.size(); i++) {
        if (i != 0) cout << ", ";
        cout << trabajos[i];
    }
}

void imprimirTiempos(const vector<int>& tiempos) {
    for (int i = 0; i < tiempos.size(); i++) {
        if (i != 0) cout << ", ";
        cout << tiempos[i];
    }
}

void imprimir(const Seleccion& seleccion) {
    cout << "Alfa: " << ALFA << endl;
    cout << "Iteraciones: " << ITERACIONES << endl;

    cout << "\nTrabajos seleccionados: [";
    imprimirTrabajos(seleccion.seleccionados);
    cout << "]\nFinalizacion de cada trabajo: [";
    imprimirTiempos(seleccion.fechaFinalizacion);
    cout << "] h" << endl;

    cout << "\nTiempo total de uso de la maquina: "
        << seleccion.fechaFinalizacion.back() << "h" << endl;
    cout << "Ganancia total: " << seleccion.gananciaTotal << endl;
    cout << "Trabajos no seleccionados: [";
    imprimirTrabajos(seleccion.noSeleccionados);
    cout << "]\n";
}

void calcularGananciaPorDuracion(vector<Trabajo>& trabajos) {
    for (int i = 0; i < trabajos.size(); i++) {
        trabajos[i].gananciaPorDuracion =
            (double)trabajos[i].ganancia / trabajos[i].duracion;
    }
}

vector<int> generarRCL(const vector<Trabajo>& trabajos,
                       const vector<bool>& estados,
                       int fecha) {
    vector<int> candidatosIniciales;
    double tau = INT_MAX;
    double beta = INT_MIN;

    for (int i = 0; i < trabajos.size(); i++) {
        if (!estados[i] &&
            trabajos[i].fechaLimite >= fecha + trabajos[i].duracion) {
            tau = min(tau, trabajos[i].gananciaPorDuracion);
            beta = max(beta, trabajos[i].gananciaPorDuracion);
            candidatosIniciales.push_back(i);
        }
    }

    if (candidatosIniciales.empty()) return {};
    double umbral = beta - ALFA * (beta - tau);
    vector<int> rcl;

    for (int i = 0; i < candidatosIniciales.size(); i++) {
        int indice = candidatosIniciales[i];
        if (trabajos[indice].gananciaPorDuracion >= umbral) {
            rcl.push_back(indice);
        }
    }

    return rcl;
}

Seleccion construirSeleccion(const vector<Trabajo>& trabajos) {
    vector<bool> estados(trabajos.size(), false);
    Seleccion seleccion;
    int fecha = 0;

    for (int i = 0; i < trabajos.size(); i++) {
        vector<int> rcl = generarRCL(trabajos, estados, fecha);
        if (rcl.empty()) break;

        int posRCL = rand() % rcl.size();
        int indice = rcl[posRCL];

        seleccion.gananciaTotal += trabajos[indice].ganancia;
        fecha += trabajos[indice].duracion;
        seleccion.fechaFinalizacion.push_back(fecha);
        seleccion.seleccionados.push_back(trabajos[indice].nombre);
        estados[indice] = true;
    }

    for (int i = 0; i < trabajos.size(); i++) {
        if (!estados[i]) {
            seleccion.noSeleccionados.push_back(trabajos[i].nombre);
        }
    }

    return seleccion;
}


Seleccion buscarMejorSeleccion(const vector<Trabajo>& trabajos) {
    Seleccion mejorSeleccion;
    mejorSeleccion.gananciaTotal = 0;

    for (int i = 0; i < ITERACIONES; i++) {
        Seleccion candidato = construirSeleccion(trabajos);
        if (mejorSeleccion.gananciaTotal < candidato.gananciaTotal) {
            mejorSeleccion = candidato;
        }
    }

    return mejorSeleccion;
}


int main() {
    vector<Trabajo> trabajos{
        {'A', 3, 8, 50},
        {'B', 2, 4, 40},
        {'C', 4, 6, 65},
        {'D', 1, 5, 25},
        {'E', 3, 9, 55},
        {'F', 2, 10, 45},
        {'G', 5, 12, 80},
        {'H', 1, 12, 20}
    };
    calcularGananciaPorDuracion(trabajos);
    srand(time(nullptr));

    Seleccion seleccion = buscarMejorSeleccion(trabajos);
    imprimir(seleccion);

    return 0;
}
