#include <iostream>
#include "definciones.cpp"
using namespace std;

class GrafoLista
{
private:
    Arista **vertices;
    int cantidadV;
    bool dirigido;
    bool ponderado;

public:
    GrafoLista(int cantV, bool esDirigido, bool esPonderado)
    {
        vertices = new Arista *[cantV + 1]();
        cantidadV = cantV;
        dirigido = esDirigido;
        ponderado = esPonderado;
    }

    ~GrafoLista()
    {
        delete[] vertices;
    }

    void agregarArista(int origen, int destino, int peso = 1)
    {
        Arista *nuevaArista = new Arista();
        nuevaArista->destino = destino;
        nuevaArista->peso = peso;
        nuevaArista->sig = vertices[origen];
        vertices[origen] = nuevaArista;
        if (!dirigido)
        {
            Arista *inversa = new Arista();
            inversa->destino = origen;
            inversa->peso = peso;
            inversa->sig = vertices[destino];
            vertices[destino] = inversa;
        }
    }

    void imprimir()
    {
        cout << endl
             << "Lista de adyacencia:" << endl;
        for (int i = 1; i <= cantidadV; i++)
        {
            cout << i << ": ";
            Arista *actual = vertices[i];
            while (actual)
            {
                cout << actual->destino;
                if (ponderado)
                {
                    cout << " (" << actual->peso << ")";
                }
                actual = actual->sig; // Avanza al siguiente
                if (actual)
                { // Si hay más elementos, imprime la flecha
                    cout << " -> ";
                }
            }
            cout << endl; // Salto de línea después de cada lista
        }
    }

    Arista *adyacentes(int vertice)
    {
        return vertices[vertice];
    }

    int cantidadVertices()
    {
        return cantidadV;
    }

    void duplicarCostoArista(int origen, int destino)
    {
        Arista *ady = vertices[origen];
        while (ady)
        {
            if (ady->destino == destino)
            {
                ady->peso = ady->peso * 2;
                return;
            }
            ady = ady->sig;
        }
    }

    // int dist(int adyacente, Arista* ady)
    //{

    //  if(!ady) return -1;

    // if(ady->destino == adyacente ) return ady->peso;

    // dist(adyacente,ady->sig);
    // }
};