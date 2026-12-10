#include <iostream>
#include <vector>
using namespace std;

const int MAX = 20; // maximo de ciudades permitido

int n;              // numero de ciudades
int dist[MAX][MAX]; // matriz de distancias

struct Route
{
    vector<int> cities; // orden en que se visitan las ciudades

    double totalDistance()
    {
        double total = 0;
        for (int i = 0; i < (int)cities.size() - 1; i++)
        {
            total += dist[cities[i]][cities[i + 1]];
        }
        // regresar a la ciudad inicial (ciclo cerrado)
        total += dist[cities[cities.size() - 1]][cities[0]];
        return total;
    }

    void print()
    {
        for (int i = 0; i < (int)cities.size(); i++)
        {
            cout << cities[i] << " ";
        }
        cout << "-> " << cities[0] << endl;
    }
};

// 4.2.2 Vecino mas cercano (nearest neighbor)
Route nearestNeighbor()
{
    vector<bool> visited(n, false);
    Route r;

    int current = 0;
    r.cities.push_back(current);
    visited[current] = true;

    for (int step = 1; step < n; step++)
    {
        int nearest = -1;
        int nearestDist = -1;

        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
            {
                if (nearest == -1 || dist[current][i] < nearestDist)
                {
                    nearest = i;
                    nearestDist = dist[current][i];
                }
            }
        }

        r.cities.push_back(nearest);
        visited[nearest] = true;
        current = nearest;
    }

    return r;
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
         << "--- Vecino mas cercano (nearest neighbor) ---" << endl;
    Route r = nearestNeighbor();
    r.print();
    cout << "Distancia total: " << r.totalDistance() << endl;

    return 0;
}