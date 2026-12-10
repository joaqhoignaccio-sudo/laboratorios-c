// ===================================================================
// Задача 4.2.1 - Класс Маршрут. Полный перебор с алгоритмом Дейкстры
// Tarea 4.2.1 - Clase Route. Fuerza bruta con algoritmo de Dijkstra
// (basado en AlgDS_L1.pdf)
// ===================================================================

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MAX = 20;

int n;
int dist[MAX][MAX];

// --- Класс Маршрут / Clase Route ---
struct Route
{
    vector<int> cities; // 0-indexado internamente

    double totalDistance()
    {
        double total = 0;
        for (int i = 0; i < (int)cities.size() - 1; i++)
        {
            total += dist[cities[i]][cities[i + 1]];
        }
        total += dist[cities[cities.size() - 1]][cities[0]];
        return total;
    }

    void print()
    {
        // +1 para mostrar los nombres de ciudad en base 1 (1,2,3,4...)
        for (int i = 0; i < (int)cities.size(); i++)
        {
            cout << cities[i] + 1 << " -> ";
        }
        cout << cities[0] + 1 << endl;
    }
};

// --- Алгоритм Дейкстры построения очередной перестановки ---
// --- Algoritmo de Dijkstra para la siguiente permutacion ---
bool nextPermutationDijkstra(vector<int> &P)
{
    int m = P.size();

    // Paso 1: mayor indice i tal que P[i] < P[i+1]
    int i = -1;
    for (int k = 0; k < m - 1; k++)
    {
        if (P[k] < P[k + 1])
            i = k;
    }
    if (i == -1)
        return false; // no hay siguiente permutacion

    // Paso 2: mayor indice j > i tal que P[i] < P[j]
    int j = -1;
    for (int k = i + 1; k < m; k++)
    {
        if (P[i] < P[k])
            j = k;
    }

    // Paso 3: intercambiar P[i] y P[j]
    swap(P[i], P[j]);

    // Paso 4: ordenar ascendente la cola desde i+1 hasta el final
    sort(P.begin() + i + 1, P.end());

    return true;
}

// --- 4.2.1 Полный перебор / Fuerza bruta ---
Route bruteForce()
{
    vector<int> rest;
    for (int i = 1; i < n; i++)
        rest.push_back(i);

    Route best;
    best.cities.push_back(0);
    for (int i = 0; i < (int)rest.size(); i++)
        best.cities.push_back(rest[i]);
    double bestDist = best.totalDistance();

    while (nextPermutationDijkstra(rest))
    {
        Route r;
        r.cities.push_back(0);
        for (int i = 0; i < (int)rest.size(); i++)
            r.cities.push_back(rest[i]);
        double d = r.totalDistance();
        if (d < bestDist)
        {
            bestDist = d;
            best = r;
        }
    }

    return best;
}

int main()
{
    cout << "Numero de ciudades: ";
    cin >> n;

    cout << "Ingrese la matriz de distancias (" << n << "x" << n << "):" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> dist[i][j];
        }
    }

    cout << endl
         << "--- Fuerza bruta (con algoritmo de Dijkstra) ---" << endl;
    Route best = bruteForce();
    best.print();
    cout << "Distancia total: " << best.totalDistance() << endl;

    return 0;
}