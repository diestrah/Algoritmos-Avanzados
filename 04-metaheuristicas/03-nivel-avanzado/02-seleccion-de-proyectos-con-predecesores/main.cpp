#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <ctime>
#include <cstdlib>
using namespace std;

#define PRESUPUESTO 400
#define ALFA 1.0
#define ITERACIONES 1000

struct Proyecto{
    int costo;
    int ganancia;
    vector<int> predecesores;
    double gananciaPorCosto;
};

struct Seleccion{
    vector<int> proyectosSeleccionados;
    int costoTotal;
    int gananciaTotal;
    int presupuestoRestante;
};


void calcularGananciaPorCosto(vector<Proyecto>& proyectos) {
    for (Proyecto& p : proyectos) {
        p.gananciaPorCosto = (double)p.ganancia / p.costo;
    }
}

bool cumplePredecesores(const Proyecto& proyecto, const Seleccion& seleccion) {
    const vector<int>& seleccionados = seleccion.proyectosSeleccionados;

    for (int predecesor : proyecto.predecesores) {
        if (find(seleccionados.begin(), seleccionados.end(),
                 predecesor) == seleccionados.end()) {
            return false;
        }
    }

    return true;
}


vector<int> construirRCL(const vector<Proyecto>& proyectos,
                         const vector<bool>& estados,
                         const Seleccion& seleccion) {
    double beta = INT_MIN;
    double tau = INT_MAX;
    vector<int> candidatosIniciales;

    for (int i = 0; i < proyectos.size(); i++) {
        if (!estados[i] &&
            cumplePredecesores(proyectos[i], seleccion) &&
            seleccion.presupuestoRestante >= proyectos[i].costo) {
            beta = max(beta, proyectos[i].gananciaPorCosto);
            tau = min(tau, proyectos[i].gananciaPorCosto);
            candidatosIniciales.push_back(i);
        }
    }

    double umbral = beta - ALFA * (beta - tau);
    vector<int> rcl; // Vector que almacenará los candidatos finales

    for (int i = 0; i < candidatosIniciales.size(); i++) {
        int indiceProyecto = candidatosIniciales[i];

        // Filtramos los candidatos que estén dentro del umbral
        if (umbral <= proyectos[indiceProyecto].gananciaPorCosto) {
            rcl.push_back(indiceProyecto);
        }
    }

    return rcl;
}

Seleccion construirSeleccion(const vector<Proyecto>& proyectos) {
    vector<bool> estados(proyectos.size(), false);
    Seleccion seleccion{{}, 0, 0, PRESUPUESTO};

    for (int i = 0; i < proyectos.size(); i++) {
        vector<int> rcl = construirRCL(proyectos, estados, seleccion);
        if (rcl.empty()) break;

        int posRCL = rand() % rcl.size();
        int indiceProyecto = rcl[posRCL];

        const Proyecto& proyecto = proyectos[indiceProyecto];
        estados[indiceProyecto] = true;

        // Actualizamos los valores de la seleccion
        seleccion.proyectosSeleccionados.push_back(indiceProyecto + 1);
        seleccion.presupuestoRestante -= proyecto.costo;
        seleccion.costoTotal += proyecto.costo;
        seleccion.gananciaTotal += proyecto.ganancia;
    }

    return seleccion;
}

Seleccion buscarMejorSeleccion(const vector<Proyecto>& proyectos) {
    Seleccion mejorSeleccion;
    mejorSeleccion.gananciaTotal = INT_MIN;

    for (int i = 0; i < ITERACIONES; i++) {
        Seleccion seleccion = construirSeleccion(proyectos);
        if (mejorSeleccion.gananciaTotal < seleccion.gananciaTotal) {
            mejorSeleccion = seleccion;
        }
    }

    return mejorSeleccion;
}


void imprimir(const Seleccion& seleccion) {
    cout << "Presupuesto inicial: " << PRESUPUESTO << endl;
    cout << "Alfa: " << ALFA << endl;
    cout << "Iteraciones: " << ITERACIONES << endl;

    cout << "\nProyectos seleccionados: [";
    for (int i = 0; i < seleccion.proyectosSeleccionados.size(); i++) {
        if (i != 0) cout << ", ";
        cout << seleccion.proyectosSeleccionados[i];
    }
    cout << "]\nCosto total: " << seleccion.costoTotal << endl;
    cout << "Ganancia total: " << seleccion.gananciaTotal << endl;
    cout << "Presupuesto restante: " << seleccion.presupuestoRestante << endl;
}


int main() {
    vector<Proyecto> proyectos{
        {100, 200},
        {50, 300, {1}},
        {150, 300, {1}},
        {50, 400},
        {50, 200, {4}},
        {150, 800, {2, 4}},
        {100, 250}
    };
    calcularGananciaPorCosto(proyectos);
    srand(time(nullptr));

    Seleccion seleccion = buscarMejorSeleccion(proyectos);
    imprimir(seleccion);

    return 0;
}
