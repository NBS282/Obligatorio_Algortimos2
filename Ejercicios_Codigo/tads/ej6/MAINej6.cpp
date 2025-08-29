
#include <iostream>
#include <string>
using namespace std;
#include "Dijkstra_Ej.cpp"
#include "Pila.cpp"

class ejercicio6
{

private:
    string *nombresCiudades;
    Pila *p;

    Dijkstra *dijABC;
    salidaDijkstra *salidaABC;
    Dijkstra *dijBAC;
    salidaDijkstra *salidaBAC;

    int origen;
    int posA;
    int posB;
    int posC;

public:
    ejercicio6(int cantCiudades)
    {
        nombresCiudades = new string[cantCiudades + 1]();
    }

    void agregarIdCiudad(int id, string nombreCiudad)
    {
        nombresCiudades[id] = nombreCiudad;
    }

    void cargarPuntos(int ori, int entidad, int equipo, int destino)
    {
        origen = ori;
        posA = entidad;
        posB = equipo;
        posC = destino;
    }
    void agregarGrafo(GrafoLista *grafo, string cualGrafoEs)
    {
        if (cualGrafoEs == "ABC")
        {
            dijABC = new Dijkstra(grafo);
        }
        else // cualGrafoEs == "BAC"
        {
            dijBAC = new Dijkstra(grafo);
        }
    }

    void ejercicio()
    {
        // inicializo costos totales
        int costoTotalABC = 0;
        int costoTotalBAC = 0;

        // ambos grafos empiezan su procesamiento igual
        salidaABC = dijABC->procesar(origen);
        salidaBAC = dijBAC->procesar(origen);

        // acumulo costos
        costoTotalABC += salidaABC->costos[posA];
        costoTotalBAC += salidaBAC->costos[posB];

        // Inicializo el primer paso
        string paso1ABC = "Paso 1:";
        string paso1BAC = "Paso 1:";

        p = new Pila();

        int posCiudad = posA;

        //PASO1: va cargando el camino de origen a "A" en ABC
        while (posCiudad != origen)
        {
            p->push(" " + nombresCiudades[posCiudad]);
            posCiudad = salidaABC->vengo[posCiudad];
        }
        p->push(" " + nombresCiudades[origen]);

        while (!p->esVacia())
        {
            paso1ABC += p->top() + " ->";
            p->pop();
        }

        paso1ABC += " Desactivar la Entidad";

        posCiudad = posB;

        //PASO1: va cargando el camino de origen a "B" en BAC
        while (posCiudad != origen)
        {
            p->push(" " + nombresCiudades[posCiudad]);
            posCiudad = salidaBAC->vengo[posCiudad];
            //cout << posCiudad << endl;
        }
        p->push(" " + nombresCiudades[origen]);

        while (!p->esVacia())
        {
            paso1BAC += p->top() + " ->";
            p->pop();
        }

        paso1BAC += " Buscar equipo";

        // duplico los costos del camino que tomo cada grafo
        dijABC->duplicarCostosCamino(origen, posA);
        dijBAC->duplicarCostosCamino(origen, posB);

        // proceso desde donde cada grafo esta parado
        salidaABC = dijABC->procesar(posA);
        salidaBAC = dijBAC->procesar(posB);

        // cargo costos a siguiente posicion
        costoTotalABC += salidaABC->costos[posB];
        costoTotalBAC += salidaBAC->costos[posA];

        // Inicializo el segundo paso
        string paso2ABC = "Paso 2:";
        string paso2BAC = "Paso 2:";

        posCiudad = posB;

        //PASO2: va cargando el camino de "A" a "B" en ABC
        while (posCiudad != posA)
        {
            p->push(" " + nombresCiudades[posCiudad]);
            posCiudad = salidaABC->vengo[posCiudad];
        }
        p->push(" " + nombresCiudades[posA]);

        while (!p->esVacia())
        {
            paso2ABC += p->top() + " ->";
            p->pop();
        }
        paso2ABC += " Buscar equipo";

        posCiudad = posA;

        //PASO2: va cargando el camino de "B" a "A" en BAC
        while (posCiudad != posB)
        {
            p->push(" " + nombresCiudades[posCiudad]);
            posCiudad = salidaBAC->vengo[posCiudad];
        }
        p->push(" " + nombresCiudades[posB]);

        while (!p->esVacia())
        {
            paso2BAC += p->top() + " ->";
            p->pop();
        }

        paso2BAC += " Desactivar la Entidad";

        // duplico los costos del camino que tomo cada grafo (nuevamente)
        dijABC->duplicarCostosCamino(posA, posB);
        dijBAC->duplicarCostosCamino(posB, posA);

        // proceso desde donde cada grafo esta parado hasta el punto final
        salidaABC = dijABC->procesar(posB);
        salidaBAC = dijBAC->procesar(posA);

        // cargo costos al final
        costoTotalABC += salidaABC->costos[posC];
        costoTotalBAC += salidaBAC->costos[posC];

        // Inicializo el tercer paso
        string paso3ABC = "Paso 3:";
        string paso3BAC = "Paso 3:";

        posCiudad = posC;

        //PASO3: va cargando el camino de "B" a "C" en ABC
        while (posCiudad != posB)
        {
            p->push(" " + nombresCiudades[posCiudad]);
            posCiudad = salidaABC->vengo[posCiudad];
        }
        p->push(" " + nombresCiudades[posB]);

        while (!p->esVacia())
        {
            paso3ABC += p->top() + " ->";
            p->pop();
        }

        paso3ABC += " Ir a Punto de extraccion ";

        posCiudad = posC;

        //PASO3: va cargando el camino de "A" a "C" en BAC
        while (posCiudad != posA)
        {
            p->push(" " + nombresCiudades[posCiudad]);
            posCiudad = salidaBAC->vengo[posCiudad];
        }
        p->push(" " + nombresCiudades[posA]);

        while (!p->esVacia())
        {
            paso3BAC += p->top() + " ->";
            p->pop();
        }
        paso3BAC += " Ir a Punto de extraccion ";

        // ahora que tengo todo cargado solo queda comparar el costo de ambos y tener como salida el mas barato
        if (costoTotalABC <= costoTotalBAC)
        {
            cout << "BE11, la mejor ruta es Desactivar la Entidad, buscar equipo y punto de extraccion con un costo de " << costoTotalABC << endl;
            cout << "La otra opcion tiene un costo de " << costoTotalBAC << endl;
            cout << paso1ABC << endl;
            cout << paso2ABC << endl;
            cout << paso3ABC << endl;
        }
        else
        {
            cout << "BE11, la mejor ruta es buscar equipo, Desactivar la Entidad y punto de extraccion con un costo de " << costoTotalBAC << endl;
            cout << "La otra opcion tiene un costo de " << costoTotalABC << endl;
            cout << paso1BAC << endl;
            cout << paso2BAC << endl;
            cout << paso3BAC << endl;
        }
    };
};