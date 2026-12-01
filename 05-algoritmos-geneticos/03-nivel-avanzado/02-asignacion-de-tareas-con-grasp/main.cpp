#include <algorithm>
#include <iostream>
#include <vector>
#include <map>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

#define TAM_POBLACION 10
#define GENERACIONES 100
#define ITERACIONES 600
#define ALFA 0.3
#define TASA_SELECCION 0.8
#define TASA_MUTACION 0.3

struct Asignacion{
    int costo;
    int ganancia;
    double gananciaPorCosto;
};

struct Agente{
    int numero;
    vector<Asignacion> asignaciones;
};

struct Candidato{
    int indiceTarea;
    int indiceAgente;
    double gananciaPorCosto;
};

void calcularGananciaPorCosto(vector<Agente>& agentes) {
    for (auto& agente : agentes) {
        for (auto& asignacion : agente.asignaciones) {
            asignacion.gananciaPorCosto =
                (double)asignacion.ganancia / asignacion.costo;
        }
    }
}

vector<Candidato> construirRCL(const vector<Agente>& agentes,
                               const vector<int>& individuo,
                               const vector<int>& presupuestosRestantes) {
    vector<Candidato> candidatos;
    double tau = INT_MAX;
    double beta = INT_MIN;

    for (int i = 0; i < agentes.size(); i++) {
        for (int j = 0; j < individuo.size(); j++) {
            // Una tarea asignada ya no puede ser candidata.
            if (individuo[j] != 0) continue;
            const Asignacion& asignacion = agentes[i].asignaciones[j];

            if (asignacion.costo <= presupuestosRestantes[i]) {
                tau = min(tau, asignacion.gananciaPorCosto);
                beta = max(beta, asignacion.gananciaPorCosto);
                candidatos.push_back(
                    {j, i, asignacion.gananciaPorCosto});
            }
        }
    }

    if (candidatos.empty()) return {};

    // Favorecemos las asignaciones con mayor ganancia por costo
    double umbral = beta - ALFA * (beta - tau);
    vector<Candidato> rcl;

    for (const Candidato& candidato : candidatos) {
        if (candidato.gananciaPorCosto >= umbral) {
            rcl.push_back(candidato);
        }
    }

    return rcl;
}

vector<int> construirIndividuo(const vector<Agente>& agentes,
                               vector<int> presupuestosRestantes) {
    int cantidadTareas = agentes[0].asignaciones.size();
    vector<int> individuo(cantidadTareas, 0);

    while (true) {
        // Reconstruimos la RCL con las tareas y presupuestos actuales.
        vector<Candidato> rcl = construirRCL(agentes, individuo, presupuestosRestantes);

        if (rcl.empty()) break;

        int posicion = rand() % rcl.size();
        Candidato elegido = rcl[posicion];

        int indiceTarea = elegido.indiceTarea;
        int indiceAgente = elegido.indiceAgente;

        // El cromosoma almacena identificadores desde 1
        individuo[indiceTarea] = indiceAgente + 1;

        presupuestosRestantes[indiceAgente] -=
            agentes[indiceAgente].asignaciones[indiceTarea].costo;
    }

    return individuo;
}

void mataclon(vector<vector<int>>& poblacion) {
    map<vector<int>, bool> unicos;
    for (const auto& individuo : poblacion) {
        unicos[individuo] = true;
    }
    poblacion.clear();
    for (const auto& elemento : unicos) {
        poblacion.push_back(elemento.first);
    }
}

int calcularFitness(const vector<Agente>& agentes,
                    const vector<int>& individuo) {
    int fitness = 0;
    for (int i = 0; i < individuo.size(); i++) {
        int indiceAgente = individuo[i];

        if (indiceAgente > 0) {
            fitness += agentes[indiceAgente - 1].asignaciones[i].ganancia;
        }
    }
    return fitness;
}

vector<int> calcularFitnessAcumulados(const vector<Agente>& agentes,
                                      const vector<vector<int>>& poblacion) {
    vector<int> fitnessAcumulados;
    int acumulado = 0;
    for (int i = 0; i < poblacion.size(); i++) {
        acumulado += calcularFitness(agentes, poblacion[i]);
        fitnessAcumulados.push_back(acumulado);
    }
    return fitnessAcumulados;
}

vector<vector<int>> seleccionarPadres(const vector<Agente>& agentes,
                                      const vector<vector<int>>& poblacion) {
    vector<vector<int>> padres;
    vector<int> fitnessAcumulados = calcularFitnessAcumulados(agentes, poblacion);

    int cantPadres = (int)round(poblacion.size() * TASA_SELECCION);
    for (int i = 0; i < cantPadres; i++) {
        int indice = 0;
        int ticket = rand() % fitnessAcumulados.back();

        while (ticket >= fitnessAcumulados[indice]) {
            indice++;
        }
        padres.push_back(poblacion[indice]);
    }
    return padres;
}

vector<int> generarHijo(const vector<int>& padre,
                        const vector<int>& madre) {
    vector<int> hijo(padre.size());
    for (int i = 0; i < padre.size(); i++) {
        hijo[i] = rand() % 2 ? madre[i] : padre[i];
    }
    return hijo;
}

bool esAberracion(const vector<Agente>& agentes,
                  const vector<int>& presupuestos,
                  const vector<int>& individuo) {
    vector<int> costos(presupuestos.size(), 0);
    for (int i = 0; i < individuo.size(); i++) {
        int iAgentes = individuo[i];
        if (iAgentes > 0) {
            iAgentes--;
            costos[iAgentes] += agentes[iAgentes].asignaciones[i].costo;
            if (costos[iAgentes] > presupuestos[iAgentes]) {
                return true;
            }
        }
    }
    return false;
}

void casamiento(const vector<Agente>& agentes,
                const vector<int>& presupuestos,
                vector<vector<int>>& poblacion,
                const vector<vector<int>>& padres) {
    for (int i = 0; i < padres.size(); i++) {
        for (int j = 0; j < padres.size(); j++) {
            if (i != j) {
                vector<int> hijo = generarHijo(padres[i], padres[j]);

                if (!esAberracion(agentes, presupuestos, hijo)) {
                    poblacion.push_back(hijo);
                }
            }
        }
    }
}

void mutacion(const vector<Agente>& agentes,
              const vector<int>& presupuestos,
              vector<vector<int>>& poblacion,
              vector<vector<int>> padres) {
    int cantMutaciones = (int)round(TASA_MUTACION * padres[0].size());

    for (auto& padre : padres) {
        for (int i = 0; i < cantMutaciones; i++) {
            int gen = rand() % padre.size();

            // Generamos una nueva asignacion a ese objeto
            int nuevaAsignacion;
            do {
                nuevaAsignacion = rand() % (presupuestos.size() + 1);
            }
            while (padre[gen] == nuevaAsignacion);

            padre[gen] = nuevaAsignacion;
        }

        if (!esAberracion(agentes, presupuestos, padre)) {
            poblacion.push_back(padre);
        }
    }
}

void regenerarPoblacion(const vector<Agente>& agentes,
                        vector<vector<int>>& poblacion) {
    mataclon(poblacion);

    sort(poblacion.begin(), poblacion.end(),
         [agentes](const vector<int>& a, const vector<int>& b) {
             int fA = calcularFitness(agentes, a);
             int fB = calcularFitness(agentes, b);
             return fA > fB;
         });

    if (poblacion.size() > TAM_POBLACION) {
        poblacion.erase(poblacion.begin() + TAM_POBLACION,
                        poblacion.end());
    }
}

vector<vector<int>> generarPoblacion(vector<Agente>& agentes,
                                     const vector<int>& presupuestos) {
    calcularGananciaPorCosto(agentes);
    vector<vector<int>> poblacion;
    srand(time(nullptr));
    int intentos = 0;

    while (poblacion.size() < TAM_POBLACION && intentos < ITERACIONES) {
        vector<int> individuo = construirIndividuo(agentes, presupuestos);
        poblacion.push_back(individuo);
        mataclon(poblacion);
        intentos++;
    }
    return poblacion;
}

void imprimir(const vector<Agente>& agentes,
              const vector<int>& presupuestos,
              const vector<int>& individuo) {
    cout << "Cromosoma: ";
    for (int gen : individuo) cout << gen << " ";

    cout << "\n\n Asignaciones: " << endl;
    vector<int> costos(presupuestos.size(), 0);

    for (int i = 0; i < individuo.size(); i++) {
        int agente = individuo[i];
        cout << "Tarea: " << i + 1 << " -> Agente " << agente << endl;
        if (agente > 0) {
            agente--; // Restamos 1 para no acceder a memoria no reservada
            costos[agente] += agentes[agente].asignaciones[i].costo;
        }
    }

    cout << "\nPresupuestos:" << endl;
    for (int i = 0; i < presupuestos.size(); i++) {
        cout << "Agente " << i + 1 << ": usado " << costos[i] << " de "
            << presupuestos[i] << " | Restante: " << presupuestos[i] - costos[i] << endl;
    }

    int sinAsignar = 0;
    cout << "\nTareas sin asignar: ";
    for (int i = 0; i < individuo.size(); i++) {
        if (individuo[i] == 0) {
            cout << i + 1 << " ";
            sinAsignar++;
        }
    }
    if (sinAsignar == 0) cout << "Ninguna";

    cout << "\nGanancia total: " << calcularFitness(agentes, individuo) << endl;
}


int main() {
    vector<Agente> agentes{
        {
            1, {
                {4, 12}, {6, 15}, {5, 10},
                {3, 9}, {7, 14}, {4, 8}
            }
        },
        {
            2, {
                {5, 10}, {4, 12}, {6, 15},
                {5, 10}, {3, 12}, {6, 11}
            }
        },
        {
            3, {
                {6, 11}, {5, 10}, {3, 12},
                {4, 11}, {5, 10}, {2, 8}
            }
        }
    };

    vector<int> presupuestos{8, 7, 6};

    vector<vector<int>> poblacion = generarPoblacion(agentes, presupuestos);
    if (poblacion.size() < TAM_POBLACION) {
        cout << "No se pudo completar la poblacion inicial." << endl;
        return 1;
    }

    for (int i = 0; i < GENERACIONES; i++) {
        vector<vector<int>> padres = seleccionarPadres(agentes, poblacion);
        casamiento(agentes, presupuestos, poblacion, padres);
        mutacion(agentes, presupuestos, poblacion, padres);
        regenerarPoblacion(agentes, poblacion);
    }
    imprimir(agentes, presupuestos, poblacion.front());

    return 0;
}
