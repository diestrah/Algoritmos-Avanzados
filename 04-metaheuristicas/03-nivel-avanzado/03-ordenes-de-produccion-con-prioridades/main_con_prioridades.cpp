/*
 *  NOTA:
 *  Lo unico diferente en el código es que se agregó el modulo
 *  "calcularPrioridad(.., ..)" y la validación extra en  generarRCL.
 */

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
    double llenadora = 0.0;
    double gasificadora = 0.0;
    double tapadora = 0.0;
    double etiquetadora = 0.0;
    vector<double> tiempos;
    vector<char> ordenes;
};

struct Solucion{
    vector<LineaProduccion> lineas;
    vector<char> ordenSeleccion;
    double tiempoMaximo;
};

void imprimirTiempos(const vector<double>& lista) {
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

void imprimir(const Solucion& solucion) {
    const auto& asignaciones = solucion.lineas;
    cout << "Variante: con prioridades" << endl;
    cout << "Lineas de produccion: " << LINEAS_DE_PRODUCCION << endl;
    cout << "Alfa: " << ALFA << endl;
    cout << "Iteraciones: " << ITERACIONES << endl;

    cout << "\nOrden de seleccion: [";
    imprimirNombres(solucion.ordenSeleccion);
    cout << "]\n";

    for (int i = 0; i < LINEAS_DE_PRODUCCION; i++) {
        cout << "\nLinea: " << i + 1 << ":" << endl;
        cout << "Ordenes: [";
        imprimirNombres(asignaciones[i].ordenes);
        cout << "]" << endl;
        cout << "Finalizacion de cada orden: [";
        imprimirTiempos(asignaciones[i].tiempos);
        cout << "] min" << endl;
        cout << "Tiempo de finalizacion: " << asignaciones[i].etiquetadora << " min" << endl;
    }

    cout << "\nTiempo para completar todas las ordenes: " << solucion.tiempoMaximo << " min" << endl;
}

/*-----------------------------------------------------------------------*/
/* Módulo que se agregó para validar la prioridad */
/*-----------------------------------------------------------------------*/
int calcularPrioridad(const vector<Orden>& ordenes,
                      const vector<bool>& estados) {
    int prioridad = INT_MAX;
    // Si no se procesó la orden, seleccionamos la prioridad más alta
    for (int i = 0; i < ordenes.size(); i++) {
        if (!estados[i]) {
            prioridad = min(prioridad, ordenes[i].prioridad);
        }
    }
    return prioridad;
}

/*-----------------------------------------------------------------------*/


vector<int> generarRCL(const vector<Orden>& ordenes,
                       const vector<bool>& estados) {
    int beta = INT_MIN;
    int tau = INT_MAX;
    vector<int> candidatosIniciales;
    int prioridad = calcularPrioridad(ordenes, estados);

    for (int i = 0; i < ordenes.size(); i++) {
        if (!estados[i] && prioridad == ordenes[i].prioridad) { // solo varia esta linea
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

    programacion.tapadora = cantBotellas * 1.5 +
        max(programacion.tapadora, programacion.gasificadora);

    programacion.etiquetadora = cantBotellas * 1.5 +
        max(programacion.etiquetadora, programacion.tapadora);

    programacion.tiempos.push_back(programacion.etiquetadora);
    programacion.ordenes.push_back(ordenSeleccionada.nombre);
}

LineaProduccion& seleccionarMenorLineaProduccion(vector<LineaProduccion>& asignaciones) {
    int indice = 0;

    for (int i = 0; i < asignaciones.size(); i++) {
        if (asignaciones[i].etiquetadora <
            asignaciones[indice].etiquetadora) {
            indice = i;
        }
    }

    return asignaciones[indice];
}

Solucion construir(const vector<Orden>& ordenes) {
    vector<LineaProduccion> asignaciones(LINEAS_DE_PRODUCCION);
    vector<char> ordenAsignaciones;
    vector<bool> estados(ordenes.size(), false);
    double tiempoMax = 0.0;

    for (int i = 0; i < ordenes.size(); i++) {
        vector<int> rcl = generarRCL(ordenes, estados);
        if (rcl.empty()) break;

        LineaProduccion& programacion = seleccionarMenorLineaProduccion(asignaciones);

        int posRCL = rand() % rcl.size();
        int indiceOrden = rcl[posRCL];

        const Orden& ordenSeleccionada = ordenes[indiceOrden];
        actualizarProduccion(programacion, ordenSeleccionada);
        ordenAsignaciones.push_back(ordenes[indiceOrden].nombre);
        tiempoMax = max(tiempoMax, programacion.etiquetadora);
        estados[indiceOrden] = true;
    }

    return {asignaciones, ordenAsignaciones, tiempoMax};
}

Solucion buscarMejorAsignacion(const vector<Orden>& ordenes) {
    Solucion mejorSolucion;
    mejorSolucion.tiempoMaximo = INT_MAX;

    for (int i = 0; i < ITERACIONES; i++) {
        Solucion candidata = construir(ordenes);

        if (mejorSolucion.tiempoMaximo > candidata.tiempoMaximo) {
            mejorSolucion = candidata;
        }
    }

    return mejorSolucion;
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

    Solucion solucion = buscarMejorAsignacion(ordenes);
    imprimir(solucion);

    return 0;
}
