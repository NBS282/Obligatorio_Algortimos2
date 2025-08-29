#include <iostream>
#include <cmath>
using namespace std;

const int MAX_N = 1000000;

struct Ciudad
{
    int x, y, poblacion;
};

double distanciaEfectiva(Ciudad &c1, Ciudad &c2)
{
    return sqrt(pow(c1.x - c2.x, 2) + pow(c1.y - c2.y, 2)) +
           abs(c1.poblacion - c2.poblacion) / (double)max(c1.poblacion, c2.poblacion);
}

void quicksortPorX(Ciudad ciudades[], int inicio, int fin)
{
    if (inicio >= fin)
        return;
    int pivote = ciudades[(inicio + fin) / 2].x;
    int i = inicio, j = fin;
    while (i <= j)
    {
        while (ciudades[i].x < pivote)
            i++;
        while (ciudades[j].x > pivote)
            j--;
        if (i <= j)
        {
            Ciudad temp = ciudades[i];
            ciudades[i] = ciudades[j];
            ciudades[j] = temp;
            i++;
            j--;
        }
    }
    quicksortPorX(ciudades, inicio, j);
    quicksortPorX(ciudades, i, fin);
}

void quicksortPorY(Ciudad ciudades[], int inicio, int fin)
{
    if (inicio >= fin)
        return;
    int pivote = ciudades[(inicio + fin) / 2].y;
    int i = inicio, j = fin;
    while (i <= j)
    {
        while (ciudades[i].y < pivote)
            i++;
        while (ciudades[j].y > pivote)
            j--;
        if (i <= j)
        {
            Ciudad temp = ciudades[i];
            ciudades[i] = ciudades[j];
            ciudades[j] = temp;
            i++;
            j--;
        }
    }
    quicksortPorY(ciudades, inicio, j);
    quicksortPorY(ciudades, i, fin);
}

double dividirYConquistar(Ciudad ciudades[], Ciudad aux[], int inicio, int fin, Ciudad &ciudad1, Ciudad &ciudad2)
{
    if (fin - inicio <= 3)
    {
        double minDistancia = MAX_N;
        for (int i = inicio; i < fin; i++)
        {
            for (int j = i + 1; j <= fin; j++)
            {
                double distancia = distanciaEfectiva(ciudades[i], ciudades[j]);
                if (distancia < minDistancia)
                {
                    minDistancia = distancia;
                    ciudad1 = ciudades[i];
                    ciudad2 = ciudades[j];
                }
            }
        }
        return minDistancia;
    }

    int medio = (inicio + fin) / 2;
    Ciudad puntoMedio = ciudades[medio];

    Ciudad ciudadIzq1, ciudadIzq2, ciudadDer1, ciudadDer2;
    double distanciaIzq = dividirYConquistar(ciudades, aux, inicio, medio, ciudadIzq1, ciudadIzq2);
    double distanciaDer = dividirYConquistar(ciudades, aux, medio + 1, fin, ciudadDer1, ciudadDer2);

    quicksortPorY(ciudades, inicio, fin);

    double minDistancia = distanciaIzq;
    if (distanciaDer < minDistancia)
    {
        minDistancia = distanciaDer;
        ciudad1 = ciudadDer1;
        ciudad2 = ciudadDer2;
    }
    else
    {
        ciudad1 = ciudadIzq1;
        ciudad2 = ciudadIzq2;
    }

    // ciudades dentro de la franja
    int j = 0;
    for (int i = inicio; i <= fin; i++)
    {
        if (abs(ciudades[i].x - puntoMedio.x) < minDistancia)
        {
            aux[j++] = ciudades[i];
        }
    }

    for (int i = 0; i < j; i++)
    {
        for (int k = i + 1; k < j && (aux[k].y - aux[i].y) < minDistancia; k++)
        {
            double distancia = distanciaEfectiva(aux[i], aux[k]);
            if (distancia < minDistancia)
            {
                minDistancia = distancia;
                ciudad1 = aux[i];
                ciudad2 = aux[k];
            }
        }
    }
    return minDistancia;
}

int main()
{
    int n;
    cin >> n;

    Ciudad *ciudades = new Ciudad[n];
    Ciudad *aux = new Ciudad[n];

    for (int i = 0; i < n; i++)
    {
        cin >> ciudades[i].x >> ciudades[i].y >> ciudades[i].poblacion;
    }

    quicksortPorX(ciudades, 0, n - 1);
    Ciudad ciudad1, ciudad2;

    double distanciaMinima = dividirYConquistar(ciudades, aux, 0, n - 1, ciudad1, ciudad2);

    // Imprimir los resultados
    if (ciudad1.x < ciudad2.x || (ciudad1.x == ciudad2.x && ciudad1.y < ciudad2.y))
    {
        cout << ciudad1.x << " " << ciudad1.y << " " << ciudad1.poblacion << endl;
        cout << ciudad2.x << " " << ciudad2.y << " " << ciudad2.poblacion << endl;
    }
    else
    {
        cout << ciudad2.x << " " << ciudad2.y << " " << ciudad2.poblacion << endl;
        cout << ciudad1.x << " " << ciudad1.y << " " << ciudad1.poblacion << endl;
    }

    delete[] ciudades;
    delete[] aux;

    return 0;
}
