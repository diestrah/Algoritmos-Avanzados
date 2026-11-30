#include <algorithm>
#include <iostream>
#include <vector>
#include <map>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

#define GENERACIONES 100
#define TAM_POBLACION 6
#define TASA_SELECCION 0.8
#define TASA_MUTACION 0.1
#define PUNTO_CORTE 0.5

#define CAPACIDAD 15
#define CANT_CAMIONES 3


bool camionInvalido(const vector<int>& individuo) {
    for (int i = 0; i < individuo.size(); i += 2) {
        int indiceCamion = 2 * individuo[i] + individuo[i + 1];
        if (indiceCamion == 3) return true;
    }
    return false;
}

vector<int> calcularCarga(const vector<int>& paquetes,
                          const vector<int>& individuo) {
    vector<int> carga(CANT_CAMIONES, 0);
    for (int i = 0; i < individuo.size(); i += 2) {
        // 2 bits del individuo representan el camión asignado:
        int indiceCamion = 2 * individuo[i] + individuo[i + 1];
        carga[indiceCamion] += paquetes[i / 2];
    }
    return carga;
}

bool excedeCarga(const vector<int>& carga) {
    for (int c : carga) {
        if (c > CAPACIDAD) return true;
    }
    return false;
}

bool esAberracion(const vector<int>& paquetes,
                  const vector<int>& individuo) {
    if (camionInvalido(individuo)) return true;
    vector<int> carga = calcularCarga(paquetes, individuo);
    return excedeCarga(carga);
}

void mataclon(vector<vector<int>>& poblacion) {
    map<vector<int>, bool> unicos;
    for (const auto& e : poblacion) {
        unicos[e] = true;
    }
    poblacion.clear();
    for (const auto& e : unicos) {
        poblacion.push_back(e.first);
    }
}


vector<vector<int>> generarPoblacion(const vector<int>& paquetes) {
    vector<vector<int>> poblacion;
    srand(time(nullptr));

    while (poblacion.size() < TAM_POBLACION) {
        vector<int> individuo;
        for (int i = 0; i < paquetes.size(); i++) {
            individuo.push_back(rand() % 2);
            individuo.push_back(rand() % 2);
        }
        if (!esAberracion(paquetes, individuo)) {
            poblacion.push_back(individuo);
        }
        mataclon(poblacion);
    }
    return poblacion;
}


int calcularFitness(const vector<int>& individuo) {
    int fitness = CANT_CAMIONES;
    map<int, bool> camionesUsados;

    for (int i = 0; i < individuo.size(); i += 2) {
        int indiceCamion = 2 * individuo[i] + individuo[i + 1];
        camionesUsados[indiceCamion] = true;
    }

    return fitness - (int)camionesUsados.size() + 1;
}

vector<int> generarFitnessAcumulados(const vector<vector<int>>& poblacion) {
    vector<int> fitnessAcumulados;
    int acumulado = 0;

    for (int i = 0; i < poblacion.size(); i++) {
        acumulado += calcularFitness(poblacion[i]);
        fitnessAcumulados.push_back(acumulado);
    }

    return fitnessAcumulados;
}

vector<vector<int>> generarPadres(const vector<int>& paquetes,
                                  const vector<vector<int>>& poblacion) {
    vector<vector<int>> padres;
    int cantPadres = (int)round(TASA_SELECCION * poblacion.size());
    vector<int> fitnessAcumulados = generarFitnessAcumulados(poblacion);

    for (int i = 0; i < cantPadres; i++) {
        int ticket = rand() % fitnessAcumulados.back();
        int indice = 0;
        while (ticket >= fitnessAcumulados[indice]) {
            indice++;
        }
        padres.push_back(poblacion[indice]);
    }
    return padres;
}


vector<int> generarHijo(const vector<int>& padre,
                        const vector<int>& madre) {
    int paquetesDelPadre = (int)round(PUNTO_CORTE * padre.size() / 2);
    int puntoCorte = paquetesDelPadre * 2;

    vector<int> hijo;

    for (int i = 0; i < puntoCorte; i++)
        hijo.push_back(padre[i]);
    for (int i = puntoCorte; i < madre.size(); i++)
        hijo.push_back(madre[i]);
    return hijo;
}

void casamiento(const vector<int>& paquetes,
                vector<vector<int>>& poblacion,
                const vector<vector<int>>& padres) {
    for (int i = 0; i < padres.size(); i++) {
        for (int j = 0; j < padres.size(); j++) {
            if (i != j) {
                vector<int> hijo =
                    generarHijo(padres[i], padres[j]);

                if (!esAberracion(paquetes, hijo)) {
                    poblacion.push_back(hijo);
                }
            }
        }
    }
}

void mutacion(const vector<int>& paquetes,
              vector<vector<int>>& poblacion,
              vector<vector<int>> padres) {
    int cantMutaciones =
        (int)round(TASA_MUTACION * padres[0].size());

    for (auto& padre : padres) {
        for (int i = 0; i < cantMutaciones; i++) {
            int gen = rand() % padres[0].size();
            padre[gen] = !padre[gen];
        }
        if (!esAberracion(paquetes, padre)) {
            poblacion.push_back(padre);
        }
    }
}

void regenerarPoblacion(vector<vector<int>>& poblacion) {
    mataclon(poblacion);

    sort(poblacion.begin(), poblacion.end(),
         [](const vector<int>& a, const vector<int>& b) {
             int fA = calcularFitness(a);
             int fB = calcularFitness(b);
             return fA > fB;
         });

    if (poblacion.size() > TAM_POBLACION) {
        poblacion.erase(poblacion.begin() + TAM_POBLACION,
                        poblacion.end());
    }
}

void imprimirPaquetes(const vector<int>& paquetes,
                      const vector<int>& individuo,
                      int camion, int& carga) {
    carga = 0;
    for (int i = 0; i < individuo.size(); i += 2) {
        int indice = individuo[i] * 2 + individuo[i + 1];
        if (indice == camion) {
            cout << i / 2 + 1 << " ";
            carga += paquetes[i / 2];
        }
    }
    if (carga == 0) cout << "Ninguno";
}


void imprimir(const vector<int>& paquetes,
              const vector<int>& individuo) {
    cout << "Mejor cromosoma encontrado: ";
    for (int i = 0; i < individuo.size(); i += 2) {
        if (i != 0) cout << " | ";
        cout << individuo[i] << individuo[i + 1];
    }

    for (int i = 0; i < CANT_CAMIONES; i++) {
        cout << "\nCamion: " << i + 1 << endl;

        int carga;
        cout << "Paquetes: ";
        imprimirPaquetes(paquetes, individuo, i, carga);

        cout << "\nCarga: " << carga << endl;
        cout << "Capacidad restante: " << CAPACIDAD - carga << endl;
    }
}

void distribuirPaquetes(const vector<int>& paquetes) {
    vector<vector<int>> poblacion = generarPoblacion(paquetes);
    for (int i = 0; i < GENERACIONES; i++) {
        vector<vector<int>> padres = generarPadres(paquetes, poblacion);
        casamiento(paquetes, poblacion, padres);
        mutacion(paquetes, poblacion, padres);
        regenerarPoblacion(poblacion);
    }

    imprimir(paquetes, poblacion.front());
}


int main() {
    const vector<int> paquetes{4, 6, 3, 5, 2, 4};
    distribuirPaquetes(paquetes);

    return 0;
}
