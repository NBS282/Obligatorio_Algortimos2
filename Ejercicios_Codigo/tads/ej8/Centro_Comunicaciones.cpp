

/*#include <cmath>   // Para sqrt() y max()
#include <cstdlib> // Para abs()
#include <iostream>
#include <string>
using namespace std;
#include "./definiciones_ej8.cpp"

int max(int a, int b)
{
    return a > b ? a : b;
}

class Centro_Comunicaciones
{
private:
    int n; // Número de puntos

    Punto *puntos; // Arreglo de puntos

    // Función para ordenar los puntos por coordenada X y, en caso de empate, por Y
    void ordenarPuntos()
    {
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (puntos[i].x > puntos[j].x || (puntos[i].x == puntos[j].x && puntos[i].y > puntos[j].y))
                {
                    Punto temp = puntos[i];
                    puntos[i] = puntos[j];
                    puntos[j] = temp;
                }
            }
        }

        /*for (int i = 0; i < n; i++)
        {
            cout << "Punto ordenado: (" << puntos[i].x << ", " << puntos[i].y << ", " << puntos[i].poblacion << ")" << endl;
        }*/
    };

    // Función recursiva para encontrar las parejas más cercanaººs
    double encontrarParejaMasCercanaRec(int izquierda, int derecha, int *indices1, int *indices2)
    {
        if (derecha - izquierda < 2)
        {
            // Caso base: calcular la distancia entre los dos puntos
            double distancia = distanciaEfectiva(izquierda, derecha);
            indices1[0] = izquierda;
            indices1[1] = derecha;
            return distancia;
        }

        int medio = (izquierda + derecha) / 2;
        int *indicesIzquierda1 = new int[2];
        int *indicesDerecha1 = new int[2];
        int *indicesIzquierda2 = new int[2];
        int *indicesDerecha2 = new int[2];

        // Recursivamente encontrar la pareja más cercana en cada mitad
        double distanciaIzquierda = encontrarParejaMasCercanaRec(izquierda, medio, indicesIzquierda1, indicesIzquierda2);
        double distanciaDerecha = encontrarParejaMasCercanaRec(medio, derecha, indicesDerecha1, indicesDerecha2);

        double distanciaMinima = distanciaIzquierda < distanciaDerecha ? distanciaIzquierda : distanciaDerecha;

        // Combinación: Verificar la franja de puntos cercanos al eje divisorio
        int *indicesCercanos1 = new int[2];
        int *indicesCercanos2 = new int[2];
        double distanciaFranja = encontrarDistanciaEnFranja(izquierda, derecha, medio, distanciaMinima, indicesCercanos1, indicesCercanos2);

        // Determinar el mínimo entre la franja y las distancias de las mitades
        if (distanciaFranja < distanciaMinima)
        {
            indices1[0] = indicesCercanos1[0];
            indices1[1] = indicesCercanos1[1];
            indices2[0] = indicesCercanos2[0];
            indices2[1] = indicesCercanos2[1];
            return distanciaFranja;
        }
        else
        {
            indices1[0] = indicesIzquierda1[0];
            indices1[1] = indicesIzquierda1[1];
            indices2[0] = indicesIzquierda2[0];
            indices2[1] = indicesIzquierda2[1];
            return distanciaMinima;
        }
    };

    // Función para encontrar la distancia mínima en la franja (puntos cercanos a la línea divisoria)
    double encontrarDistanciaEnFranja(int izquierda, int derecha, int medio, double distanciaMinima, int *indices1, int *indices2)
    {
        double minDistancia = distanciaMinima;

        // Se recorren los puntos en la franja que está cerca de la línea divisoria
        for (int i = izquierda; i <= derecha; i++)
        {
            for (int j = i + 1; j <= derecha; j++)
            {
                // Calculamos la distancia entre los puntos i y j
                double distancia = distanciaEfectiva(i, j);
                cout << "Comparando puntos " << i << " y " << j << endl;
                cout << "Distancia calculada: " << distancia << endl;
                // Si encontramos una distancia menor que la distancia mínima
                if (distancia < minDistancia)
                {
                    minDistancia = distancia;

                    // Actualizamos los índices de los puntos más cercanos encontrados
                    indices1[0] = i; // El primer punto de la nueva pareja
                    indices1[1] = j; // El segundo punto de la nueva pareja

                    // Aquí también puedes actualizar los segundos índices si es necesario
                    // Este es un ejemplo básico, si el problema requiere más información, puedes hacerlo aquí
                    indices2[0] = i; // El primer punto del segundo par
                    indices2[1] = j; // El segundo punto del segundo par
                }
                cout << "Distancia mínima actual: " << minDistancia << endl;
            }
        }
        cout << "Puntos minimos " << indices1[0] << "  " << indices1[1] << " y " << indices2[0] << " " << indices2[1] << endl;

        return minDistancia;
    }
    double distanciaEfectiva(int pos1, int pos2)
    {
        {
            int dx = puntos[pos1].x - puntos[pos2].x;
            int dy = puntos[pos1].y - puntos[pos2].y;
            int diferenciaPoblacion = abs(puntos[pos1].poblacion - puntos[pos2].poblacion);
            int maxPoblacion = max(puntos[pos1].poblacion, puntos[pos2].poblacion);
            return sqrt(dx * dx + dy * dy) + diferenciaPoblacion / maxPoblacion;
        };
    }

    // Función para calcular la distancia efectiva entre dos puntos

public:
    // Constructor: recibe un arreglo de puntos y su tamaño
    Centro_Comunicaciones(Punto *puntos, int n)
    {
        this->n = n;
        this->puntos = new Punto[n]; // Se reserva memoria para el arreglo de puntos
        for (int i = 0; i < n; i++)
        {
            this->puntos[i] = puntos[i]; // Se copian los puntos
        }
        ordenarPuntos(); // Se ordenan los puntos
    };

    // Destructor: libera la memoria del arreglo de puntos
    ~Centro_Comunicaciones()
    {
        delete[] puntos;
    };

    // Función principal para encontrar las dos parejas más cercanas
    void encontrarParejasMasCercanas(int *indices1, int *indices2)
    {
        encontrarParejaMasCercanaRec(0, n - 1, indices1, indices2); // Llamada recursiva para encontrar las dos parejas más cercanas
    };

    void imprimirMejoresPares(int *indices1, int *indices2)
    {
        // Obtenemos las coordenadas y la población para el primer par (índices almacenados en indices1)
        int x1 = puntos[indices1[0]].x;
        int y1 = puntos[indices1[0]].y;
        int p1 = puntos[indices1[0]].poblacion;

        // Obtenemos las coordenadas y la población para el segundo par (índices almacenados en indices2)
        int x2 = puntos[indices2[0]].x;
        int y2 = puntos[indices2[0]].y;
        int p2 = puntos[indices2[0]].poblacion;

        // Imprimir los dos mejores puntos
        cout << "(" << x1 << ", " << y1 << ", " << p1 << ")" << endl;
        cout << "(" << x2 << ", " << y2 << ", " << p2 << ")" << endl;
    }
}; */

/*
int main()
{
    // Ejemplo de uso:
    Centro_Comunicaciones::Punto puntos[] = {
        {2, 3, 100},
        {12, 30, 150},
        {40, 50, 200},
        {5, 1, 80},
        {12, 10, 120},
        {3, 4, 90}};

    int tamano = sizeof(puntos) / sizeof(puntos[0]);
    Centro_Comunicaciones centro(puntos, tamano);

    int *pareja = centro.encontrarParejaMasCercana();
    std::cout << "La pareja más cercana está en los puntos: "
              << pareja[0] << " y " << pareja[1] << std::endl;

    delete[] pareja;
    return 0;
}*/

/*#include <iostream>
#include <cmath>
#include <climits>

using namespace std;

class Centro_Comunicaciones
{
private:
    struct mejorPar
    {
        int pos1;
        int pos2;
        int distancia;
    };

    struct NodoLista
    {
        int dato;
        NodoLista *sig;
        NodoLista(int p) : dato(p), sig(NULL) {}
    };

    int *coordX;
    int *coordY;
    int *poblaciones;
    int *indices;
    int cant;

    // Función de intercambio
    void swap(int &a, int &b)
    {
        int temp = a;
        a = b;
        b = temp;
    }

    int max(int a, int b)
    {
        a < b ? b : a;
    }

    // Ordena los vectores usando el criterio de coordX y desempate con coordY
    void bubbleSort()
    {
        for (int i = 0; i < cant - 1; i++)
        {
            for (int j = 0; j < cant - i - 1; j++)
            {
                if (coordX[indices[j]] > coordX[indices[j + 1]] ||
                    (coordX[indices[j]] == coordX[indices[j + 1]] && coordY[indices[j]] > coordY[indices[j + 1]]))
                {
                    swap(indices[j], indices[j + 1]);
                    swap(coordX[indices[j]], coordX[indices[j + 1]]);
                    swap(coordY[indices[j]], coordY[indices[j + 1]]);
                    swap(poblaciones[indices[j]], poblaciones[indices[j + 1]]);
                }
            }
        }
    }

    // Calcula la distancia efectiva entre dos posiciones
    int distanciaEfectiva(int pos1, int pos2)
    {
        int dx = coordX[pos1] - coordX[pos2];
        int dy = coordY[pos1] - coordY[pos2];
        int diferenciaPoblacion = abs(poblaciones[pos1] - poblaciones[pos2]);
        int maxPoblacion = max(poblaciones[pos1], poblaciones[pos2]);
        return sqrt(dx * dx + dy * dy) + diferenciaPoblacion / maxPoblacion;
    }

    bool esTrivial(int posA, int posB)
    {
        return (posB - posA <= 3);
    }

public:
    Centro_Comunicaciones(int *x, int *y, int *p, int cantidad)
    {
        coordX = x;
        coordY = y;
        poblaciones = p;
        cant = cantidad;

        indices = new int[cant];
        for (int i = 0; i < cant; i++)
        {
            indices[i] = i;
        }
    }

    ~Centro_Comunicaciones()
    {
        delete[] indices;
    }
    mejorPar *casoTrivial(int p1, int p2)
    {
        mejorPar *resultado = new mejorPar;
        resultado->pos1 = p1;
        resultado->pos2 = p2;
        resultado->distancia = distanciaEfectiva(p1, p2);
        return resultado;
    }

    mejorPar *ej8(int *&indices, int posA, int posB)
    {
        if (esTrivial(posA, posB)) // Caso base de recursión
        {
            return casoTrivial(posA, posB); // Busca el mejor par en el rango trivial
        }

        int mitad = (posA + posB) / 2;

        mejorPar *mejorIzquierda = ej8(indices, posA, mitad);   // Recursión para la mitad izquierda
        mejorPar *mejorDerecha = ej8(indices, mitad + 1, posB); // Recursión para la mitad derecha

        mejorPar *mejorParGlobal = (mejorIzquierda->distancia < mejorDerecha->distancia) ? mejorIzquierda : mejorDerecha;

        // Calcular el mejor par en la franja central
        NodoLista *enFranja = NULL;
        NodoLista *ultimo = NULL;

        for (int i = posA; i <= posB; ++i) // Cambié < a <= para asegurarme de cubrir todos los puntos
        {
            cout << "Comparando: " << coordX[indices[i]] << " con " << coordX[indices[mitad]] << endl;
            if (abs(coordX[indices[i]] - coordX[indices[mitad]]) < mejorParGlobal->distancia)
            {
                NodoLista *nuevoNodo = new NodoLista(indices[i]);
                if (enFranja == nullptr)
                {
                    enFranja = nuevoNodo;
                }
                else
                {
                    ultimo->sig = nuevoNodo;
                }
                ultimo = nuevoNodo;
            }
        }

        cout << "Lista enFranja: ";

        // Ordenar nodos enFranja por coordY
        for (NodoLista *nodoI = enFranja; nodoI != nullptr; nodoI = nodoI->sig)
        {
            for (NodoLista *nodoJ = nodoI->sig; nodoJ != nullptr; nodoJ = nodoJ->sig)
            {
                if (coordY[nodoI->dato] > coordY[nodoJ->dato])
                {
                    swap(nodoI->dato, nodoJ->dato);
                }
            }
        }

        // Calcular la mejor distancia en la franja
        for (NodoLista *nodoI = enFranja; nodoI != nullptr; nodoI = nodoI->sig)
        {
            for (NodoLista *nodoJ = nodoI->sig; nodoJ != nullptr && (coordY[nodoJ->dato] - coordY[nodoI->dato]) < mejorParGlobal->distancia; nodoJ = nodoJ->sig)
            {
                int dist = distanciaEfectiva(nodoI->dato, nodoJ->dato);
                cout << "Distancia entre " << nodoI->dato << " y " << nodoJ->dato << ": " << dist << endl;
                if (dist < mejorParGlobal->distancia)
                {
                    mejorParGlobal->distancia = dist;
                    mejorParGlobal->pos1 = nodoI->dato;
                    mejorParGlobal->pos2 = nodoJ->dato;
                }
            }
        }

        // Liberar memoria de la lista enlazada enFranja
        NodoLista *nodo = enFranja;
        /*while (nodo != nullptr)
        {
            NodoLista *temp = nodo;
            nodo = nodo->sig;
            delete temp;
        }

        delete mejorIzquierda;
        delete mejorDerecha;*/
/*
return mejorParGlobal;
}

void imprimirMejorPar()
{
    bubbleSort();
    mejorPar *resultado = ej8(indices, 0, cant - 1);
    cout << resultado->pos1 << endl;
    cout << coordX[resultado->pos1] << " " << coordY[resultado->pos1] << " " << poblaciones[resultado->pos1] << endl;
    cout << coordX[resultado->pos2] << " " << coordY[resultado->pos2] << " " << poblaciones[resultado->pos2] << endl;
    delete resultado;
};
}
;
*/
