#include <iostream>
#include <string>
using namespace std;
#include "Dijkstra_Ej.cpp"
#include "Pila.cpp"
class Misiones
{
private:
    struct nodoPosterior
    {
        int dato;
        nodoPosterior *sig;
        nodoPosterior(int i) : dato(i), sig(nullptr) {}
    };

    struct nodoMision
    {
        int idCiudad;
        string nombreMision;
        nodoMision(int i, string nM) : idCiudad(i), nombreMision(nM) {}
    };

    bool grafoInicializado;
    int cantidadMisiones;

    Dijkstra *dij;
    salidaDijkstra *salida;
    string *nombresCiudades;

    // vectores para misiones
    nodoMision **infoMision;          // indice idMision, tiene el id de la ciudad en la que esta, y el nombre de la mision
    int *anteriores;                  // indice idMision, cantidad misiones anteriores a completar (-1 significa mision ya completada)
    nodoPosterior **grafoPosteriores; // indice idMision, lista de misiones posteriores

public:
    Misiones(int cantMisiones)
    {
        // nombresCiudades = new string[51]();
        infoMision = new nodoMision *[cantMisiones + 1]();
        anteriores = new int[cantMisiones + 1]();
        grafoPosteriores = new nodoPosterior *[cantMisiones + 1]();
        grafoInicializado = false;
        cantidadMisiones = cantMisiones;
    }

    void inicializarGrafo(GrafoLista *g)
    {
        dij = new Dijkstra(g);
        nombresCiudades = new string[g->cantidadVertices() + 1]();
        grafoInicializado = true;
    }

    void agregarMision(int idMision, string nomMision, int idciudad)
    {
        nodoMision *nuevo = new nodoMision(idciudad, nomMision);
        infoMision[idMision] = nuevo;
    }

    void agregarPosterior(int idMision, int intPosterior) // idMision es a que mision se le agrega el posterior
    {
        nodoPosterior *nuevo = new nodoPosterior(intPosterior);
        nuevo->sig = grafoPosteriores[idMision];
        grafoPosteriores[idMision] = nuevo;
    }

    void agregarNombreCiudad(int idCiudad, string nombreCiudad)
    {
        // cout<<"a"<<endl;
        nombresCiudades[idCiudad] = nombreCiudad;
        // cout<<"a"<<endl;
    }

    int misionMasCercana(int ciudadActual)
    {
        int mision;
        int tiempoMenor = INT_MAX;
        int idCiudadMasPequeno = INT_MAX;
        // cout<<cantidadMisiones<<endl;
        for (int i = 1; i < cantidadMisiones + 1; i++)
        {
            int tiempoQueEstoyViendo = salida->costos[infoMision[i]->idCiudad];
            // cout<<(tiempoMenor > tiempoQueEstoyViendo ? "a" : "b" )<<endl;
            // cout<<anteriores[i]<<endl;
            if (anteriores[i] == 0)
            {
                // cout << infoMision[i]->idCiudad << endl;
                if (tiempoQueEstoyViendo == tiempoMenor && infoMision[i]->idCiudad < idCiudadMasPequeno)
                {
                    idCiudadMasPequeno = infoMision[i]->idCiudad;
                    // cout << idCiudadMasPequeno << endl;
                    mision = i;
                    // cout<<mision<<endl;
                }
                else if (tiempoQueEstoyViendo < tiempoMenor)
                {
                    idCiudadMasPequeno = infoMision[i]->idCiudad;
                    // cout << idCiudadMasPequeno << endl;
                    mision = i;
                    tiempoMenor = tiempoQueEstoyViendo;
                }
            }
        }
        // cout << mision << endl;
        return mision;
    }

    void cargarAnteriores()
    {
        for (int i = 1; i < cantidadMisiones + 1; i++)
        {
            nodoPosterior *ady = grafoPosteriores[i];
            while (ady)
            {
                anteriores[ady->dato]++;
                ady = ady->sig;
            }
        }
    }

    void completarMision(int idMision)
    {
        anteriores[idMision] = -1;
        nodoPosterior *aux = grafoPosteriores[idMision];
        while (aux)
        {
            anteriores[aux->dato]--;
            aux = aux->sig;
        }
    }

    void ejercicio(int ciudadComienzo)
    {

        if (!grafoInicializado)
        {
            cout << "el grafo no fue inicializado" << endl;
            return;
        }

        int origen = ciudadComienzo;
        string camino;
        int tiempoTotal = 0;
        Pila *p = new Pila();
        
        string nombreCiudadInicio = nombresCiudades[origen];
        cout << "Ciudad inicial: " << nombreCiudadInicio << endl;
        for (int i = 1; i < cantidadMisiones + 1; i++)
        {
            salida = dij->procesar(origen);
            int laMisionMasCercana = misionMasCercana(origen);
            int ciudadMisionMasCercana = infoMision[laMisionMasCercana]->idCiudad;

            while (ciudadMisionMasCercana != origen)
            {
                p->push(" " + nombresCiudades[ciudadMisionMasCercana]);
                ciudadMisionMasCercana = salida->vengo[ciudadMisionMasCercana];
            }

            p->push(nombresCiudades[origen]);
            string camino = "";

            while (!p->esVacia())
            {
                camino += p->top() + " ->";

                p->pop();
            }

            camino += " Mision: " + infoMision[laMisionMasCercana]->nombreMision;
            camino += " - " + nombresCiudades[infoMision[laMisionMasCercana]->idCiudad];
            camino += " - Tiempo de viaje: ";
            cout << camino << salida->costos[infoMision[laMisionMasCercana]->idCiudad] << endl;
            tiempoTotal += salida->costos[infoMision[laMisionMasCercana]->idCiudad];
            origen = infoMision[laMisionMasCercana]->idCiudad;

            completarMision(laMisionMasCercana);
        }

        cout << "Misiones ejecutadas con exito." << endl;
        cout << "Tiempo total de viaje: " << tiempoTotal << endl;
    }
};