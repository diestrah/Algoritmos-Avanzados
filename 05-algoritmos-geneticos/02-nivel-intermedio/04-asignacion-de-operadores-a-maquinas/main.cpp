#include <algorithm>
#include <iostream>
#include <map>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <vector>
using namespace std;

#define TAM_POBLACION 6
#define GENERACIONES 100
#define TASA_SELECCION 0.8
#define TASA_MUTACION 0.1

bool esAberracion(const vector<int>& maquinas,
                  const vector<int>& individuo) {
    vector<int> ocupaciones(maquinas.size(), 0);

    // Verificamos cuantas operaciones tiene cada maquina
    for (int gen : individuo) {
        if (gen == 0) continue;
        int indice = gen - 1;
        ocupaciones[indice]++;

        if (ocupaciones[indice] > maquinas[indice]) {
            return true;
        }
    }

    // Verificamos que cada maquina tiene al menos un operador
    for (int ocupacion : ocupaciones) {
        if (ocupacion == 0) return true;
    }

    return false;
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

vector<vector<int>> generarPoblacion(int cantOperadores,
                                     const vector<int>& maquinas) {
    vector<vector<int>> poblacion;
    srand(time(nullptr));

    while (poblacion.size() < TAM_POBLACION) {
        vector<int> individuo(cantOperadores);
        for (int i = 0; i < cantOperadores; i++) {
            individuo[i] = rand() % (maquinas.size() + 1);
        }
        if (!esAberracion(maquinas, individuo)) {
            poblacion.push_back(individuo);
        }
        mataclon(poblacion);
    }

    return poblacion;
}

int calcularFitness(const vector<vector<int>>& operadores,
                    const vector<int>& individuo) {
    int fitness = 0;
    for (int i = 0; i < individuo.size(); i++) {
        int maquina = individuo[i];
        if (maquina > 0) {
            fitness += operadores[i][maquina - 1];
        }
    }
    return fitness;
}

vector<int> calcularFitnessAcumulados(const vector<vector<int>>& operadores,
                                      const vector<vector<int>>& poblacion) {
    vector<int> fitnessAcumulados;
    int acumulado = 0;
    for (int i = 0; i < poblacion.size(); i++) {
        acumulado += calcularFitness(operadores, poblacion[i]);
        fitnessAcumulados.push_back(acumulado);
    }
    return fitnessAcumulados;
}

vector<vector<int>> seleccionarPadres(const vector<vector<int>>& operadores,
                                      const vector<vector<int>>& poblacion) {
    vector<vector<int>> padres;
    vector<int> fitnessAcumulados =
        calcularFitnessAcumulados(operadores, poblacion);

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

void casamiento(const vector<int>& maquinas,
                vector<vector<int>>& poblacion,
                const vector<vector<int>>& padres) {
    for (int i = 0; i < padres.size(); i++) {
        for (int j = 0; j < padres.size(); j++) {
            if (i != j) {
                vector<int> hijo = generarHijo(padres[i], padres[j]);

                if (!esAberracion(maquinas, hijo)) {
                    poblacion.push_back(hijo);
                }
            }
        }
    }
}

void mutacion(const vector<int>& maquinas,
              vector<vector<int>>& poblacion,
              vector<vector<int>> padres) {
    int cantMutaciones = (int)round(TASA_MUTACION * padres[0].size());

    for (auto& padre : padres) {
        for (int i = 0; i < cantMutaciones; i++) {
            int gen = rand() % padre.size();
            padre[gen] = rand() % (maquinas.size() + 1);
        }

        if (!esAberracion(maquinas, padre)) {
            poblacion.push_back(padre);
        }
    }
}

void regenerarPoblacion(const vector<vector<int>>& operadores,
                        vector<vector<int>>& poblacion) {
    mataclon(poblacion);

    sort(poblacion.begin(), poblacion.end(),
         [operadores](const vector<int>& a, const vector<int>& b) {
             int fA = calcularFitness(operadores, a);
             int fB = calcularFitness(operadores, b);
             return fA > fB;
         });

    if (poblacion.size() > TAM_POBLACION) {
        poblacion.erase(poblacion.begin() + TAM_POBLACION,
                        poblacion.end());
    }
}

void imprimir(const vector<vector<int>>& operadores,
              const vector<int>& maquinas,
              const vector<int>& individuo) {
    cout << "Mejor cromosoma encontrado: ";
    for (int gen : individuo) cout << gen << " ";

    cout << "\n\nAsignaciones:" << endl;
    vector<int> ocupaciones(maquinas.size(), 0);
    int gananciaTotal = 0;
    for (int i = 0; i < individuo.size(); i++) {
        int maquina = individuo[i];
        cout << "Operador: " << i + 1;
        if (maquina == 0) {
            cout << " -> Sin asignar | Ganancia: 0" << endl;
            continue;
        }

        int ganancia = operadores[i][maquina - 1];
        cout << " -> Maquina " << maquina << " | Ganancia: " << ganancia << endl;
        gananciaTotal += ganancia;
        ocupaciones[maquina - 1]++;
    }

    cout << "\nOcupacion por maquina: " << endl;
    for (int i = 0; i < maquinas.size(); i++) {
        cout << "Maquina " << i + 1 << ": " << ocupaciones[i]
            << " de " << maquinas[i] << " operadores" << endl;
    }

    cout << "\nGanancia total: " << gananciaTotal << endl;
}

void asignarOperadoresAMaquinas(
    const vector<vector<int>>& operadores,
    const vector<int>& maquinas) {
    vector<vector<int>> poblacion =
        generarPoblacion(operadores.size(), maquinas);

    for (int i = 0; i < GENERACIONES; i++) {
        vector<vector<int>> padres =
            seleccionarPadres(operadores, poblacion);

        casamiento(maquinas, poblacion, padres);
        mutacion(maquinas, poblacion, padres);
        regenerarPoblacion(operadores, poblacion);
    }

    imprimir(operadores, maquinas, poblacion.front());
}

int main() {
    vector<vector<int>> operadores{
        {9, 4, 6},
        {5, 8, 3},
        {7, 6, 9},
        {8, 5, 4},
        {3, 7, 8},
    };
    vector<int> maquinas{2, 2, 2};

    asignarOperadoresAMaquinas(operadores, maquinas);

    return 0;
}
