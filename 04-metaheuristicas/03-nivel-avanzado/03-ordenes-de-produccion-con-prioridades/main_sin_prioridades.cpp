#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <climits>
#include <ctime>
#include <cmath>
using namespace std;

#define LINEAS_DE_PRODUCCION 2
#define ALFA 0.3
#define ITERACIONES 1000

struct Orden{
    char nombre;
    int cantBotellas;
    int prioridad;
};

struct LineaProduccion{
    int llenadora = 0;
    int gasificadora = 0;
    int tapadora = 0;
    int etiquetadora = 0;
    vector<int> tiempos;
    vector<char> ordenes;
};

void imprimirTiempos(const vector<int>& lista) {
    for (int i = 0; i < lista.size(); i++) {
        if (i > 0) cout << ", ";
        cout << lista[i];
    }
}

void imprimirNombres(const vector<char>& lista) {
    for (int i = 0; i < lista.size(); i++) {
        if (i > 0) cout << ", ";
        cout << lista[i];
    }
}

void imprimir(const vector<LineaProduccion>& asignaciones) {
    cout << "Variante: con prioridades" << endl;
    cout << "Lineas de produccion: " << LINEAS_DE_PRODUCCION << endl;
    cout << "Alfa: " << ALFA << endl;
    cout << "Iteraciones: " << ITERACIONES << endl;

    cout << "\nOrden de seleccion: ";
    int tiempoTotal = INT_MIN;
    for (int i = 0; i < LINEAS_DE_PRODUCCION; i++) {
        cout << "\nLinea: " << i + 1 << ":" << endl;
        cout << "Ordenes: [";
        imprimirNombres(asignaciones[i].ordenes);
        cout << "]" << endl;
        cout << "Finalizacion de cada orden: [";
        imprimirTiempos(asignaciones[i].tiempos);
        cout << "] min" << endl;
        int tiempo = asignaciones[i].etiquetadora;
        cout << "Tiempo de finalizacion: " << tiempo << " min" << endl;
        tiempoTotal = max(tiempoTotal, tiempo);
    }
    cout << "\nTiempo para completar todas las ordenes: " << tiempoTotal << " min" << endl;
}

vector<int> generarRCL(const vector<Orden>& ordenes,
                       const vector<bool>& estados) {
    int beta = INT_MIN;
    int tau = INT_MAX;
    vector<int> candidatosIniciales;

    for (int i = 0; i < ordenes.size(); i++) {
        if (!estados[i]) {
            beta = max(beta, ordenes[i].cantBotellas);
            tau = min(tau, ordenes[i].cantBotellas);
            candidatosIniciales.push_back(i);
        }
    }

    if (candidatosIniciales.empty()) return {};
    vector<int> rcl;
    double umbral = beta - ALFA * (beta - tau);

    for (int i = 0; i < candidatosIniciales.size(); i++) {
        int indice = candidatosIniciales[i];

        if (umbral <= ordenes[indice].cantBotellas) {
            rcl.push_back(indice);
        }
    }

    return rcl;
}

void actualizarProduccion(LineaProduccion& programacion,
                          const Orden& ordenSeleccionada) {
    int cantBotellas = ordenSeleccionada.cantBotellas;
    programacion.llenadora += cantBotellas * 2;

    programacion.gasificadora = cantBotellas +
        max(programacion.gasificadora, programacion.llenadora);

    programacion.tapadora = (int)round(cantBotellas * 1.5) +
        max(programacion.tapadora, programacion.gasificadora);

    programacion.etiquetadora = (int)round(cantBotellas * 1.5) +
        max(programacion.etiquetadora, programacion.tapadora);

    programacion.tiempos.push_back(programacion.etiquetadora);
    programacion.ordenes.push_back(ordenSeleccionada.nombre);
}

int seleccionarMenorLineaProduccion(vector<LineaProduccion>& asignaciones) {
    int indice = 0;

    for (int i = 0; i < asignaciones.size(); i++) {
        if (asignaciones[i].etiquetadora <
            asignaciones[indice].etiquetadora) {
            indice = i;
        }
    }

    return indice;
}


vector<LineaProduccion> construir(const vector<Orden>& ordenes) {
    vector<LineaProduccion> asignaciones(LINEAS_DE_PRODUCCION);
    vector<bool> estados(ordenes.size(), false);

    for (int i = 0; i < ordenes.size(); i++) {
        vector<int> rcl = generarRCL(ordenes, estados);
        if (rcl.empty()) break;

        int indiceProgramacion = seleccionarMenorLineaProduccion(asignaciones);

        int posRCL = rand() % rcl.size();
        int indiceOrden = rcl[posRCL];

        const Orden& ordenSeleccionada = ordenes[indiceOrden];
        actualizarProduccion(asignaciones[indiceProgramacion], ordenSeleccionada);
        estados[indiceOrden] = true;
    }

    return asignaciones;
}

int calcularTiempoMaximo(const vector<LineaProduccion>& produccion) {
    int tiempoMax = INT_MIN;
    for (const auto& linea : produccion) {
        tiempoMax = max(tiempoMax, linea.etiquetadora);
    }
    return tiempoMax;
}

vector<LineaProduccion> buscarMejorAsignacion(const vector<Orden>& ordenes) {
    int tiempoMin = INT_MAX;
    vector<LineaProduccion> asignacion(LINEAS_DE_PRODUCCION);

    for (int i = 0; i < ITERACIONES; i++) {
        vector<LineaProduccion> produccion = construir(ordenes);
        int tiempoMaximo = calcularTiempoMaximo(produccion);

        if (tiempoMin > tiempoMaximo) {
            tiempoMin = tiempoMaximo;
            asignacion = produccion;
        }
    }

    return asignacion;
}

int main() {
    const vector<Orden> ordenes{
        {'A', 20, 1},
        {'B', 18, 1},
        {'C', 12, 1},
        {'D', 16, 2},
        {'E', 14, 2},
        {'F', 8, 2},
        {'G', 10, 3},
        {'H', 6, 3}
    };
    srand(time(nullptr));

    vector<LineaProduccion> asignaciones = buscarMejorAsignacion(ordenes);
    imprimir(asignaciones);

    return 0;
}
