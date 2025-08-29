#include <iostream>
#include "ColaPrioridadExtendidaCiudades.cpp"
#include "GrafoLista.cpp"

using namespace std;

class Dijkstra
{

private:
    GrafoLista *grafo;
    bool *visitados;
    int *costos;
    int *vengo;
    ColaPrioExtendida *cola;

    void initVisitados()
    {
        for (int i = 1; i < grafo->cantidadVertices() + 1; i++)
        {
            visitados[i] = false;
        }
    }

    void initCostos(int origen)
    {
        for (int i = 1; i < grafo->cantidadVertices() + 1; i++)
        {
            costos[i] = INT_MAX;
        }
        costos[origen] = 0;
    }

    void initVengo(int origen)
    {
        for (int i = 1; i < grafo->cantidadVertices() + 1; i++)
        {
            vengo[i] = 0;
        }
        vengo[origen] = origen;
    }

    void initCola()
    {
        delete cola;
        ColaPrioExtendida *nueva = new ColaPrioExtendida(grafo->cantidadVertices() + 1);
        cola = nueva;
    }

public:
    Dijkstra(GrafoLista *Grafo)
    {
        grafo = Grafo;
        int cantV = grafo->cantidadVertices();
        visitados = new bool[cantV + 1]();
        costos = new int[cantV + 1]();
        vengo = new int[cantV + 1]();
        cola = new ColaPrioExtendida(cantV + 1);
    }

    ~Dijkstra()
    {

        delete grafo;
        delete[] visitados;
        delete[] costos;
        delete[] vengo;
        delete[] cola;
    }

    void duplicarCostosCamino(int origen, int fin)
    {
        while (fin != origen)
        {
            grafo->duplicarCostoArista(vengo[fin], fin);
            grafo->duplicarCostoArista(fin, vengo[fin]);
            fin = vengo[fin];
        }
    }

    salidaDijkstra *procesar(int origen)
    {
        // Inicializa la cola de prioridad
        initCola();

        // Inicializa los costos y los nodos de los que provienen los caminos
        initCostos(origen);
        initVengo(origen);
        initVisitados();

        cola->encolar(origen, 0);

        while (!cola->estaVacia())
        {
            // Desencola el nodo con menor costo
            int v = cola->desencolar();
            // Marca el nodo como visitado
            visitados[v] = true;

            // Obtiene la lista de aristas adyacentes al nodo
            Arista *w = grafo->adyacentes(v);
            while (w)
            {
                // Verifica el peso de la arista

                // Si el nodo adyacente no ha sido visitado y el costo a ese nodo es mayor que el costo hasta v más el peso de la arista
                if (!visitados[w->destino] && costos[w->destino] > costos[v] + w->peso)
                {
                    // Actualiza el costo y el nodo de procedencia
                    costos[w->destino] = costos[v] + w->peso;
                    vengo[w->destino] = v;

                    // Encola el nodo adyacente con el nuevo costo
                    cola->encolar(w->destino, costos[w->destino]);
                }
                w = w->sig; // Avanza al siguiente nodo adyacente
            }
        }
        // Crea la salida con los nodos de procedencia y los costos
        salidaDijkstra *ret = new salidaDijkstra(vengo, costos);
        return ret;
    }
};