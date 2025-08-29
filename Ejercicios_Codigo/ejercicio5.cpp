#include <iostream>
#include <string>
#include "tads/ej5/Misiones.cpp"

int main()
{

    int M = 0;
    cin >> M;

    Misiones *misiones = new Misiones(M);
    int idMision = 0;
    string Nombre_mision = "";
    int idCiudad = 0;
    int idMisiones_post = 0;

    for (int i = 0; i < M; i++)
    {

        cin >> idMision;
        cin >> Nombre_mision;
        cin >> idCiudad;

        misiones->agregarMision(idMision, Nombre_mision, idCiudad);
        // cout << "m" << endl;
        cin >> idMisiones_post;
        while (idMisiones_post != 0)
        {
            misiones->agregarPosterior(idMision, idMisiones_post);
            // cout << "b" << endl;
            cin >> idMisiones_post;
        }
    }

    misiones->cargarAnteriores();

    int C = 0;
    cin >> C;
    int O = 0;
    cin >> O;
    int ciudad = 0;
    string Nombre_Ciudad = "";
    GrafoLista *grafoCiudades = new GrafoLista(C, false, true); // ponderado y no dirigido
    misiones->inicializarGrafo(grafoCiudades);

    for (int i = 0; i < C; i++)
    {
        cin >> ciudad;
        cin >> Nombre_Ciudad;
        // cout<<"aas"<<endl;
        misiones->agregarNombreCiudad(ciudad, Nombre_Ciudad);
        // cout << "a" << i << endl;
    }

    int E = 0;
    cin >> E;
    int idCiudadOrigen = 0;
    int idCiudadDestino = 0;
    int tiempoDesplazamiento = 0;

    // cout << "ass" << endl;

    for (int i = 0; i < E; i++)
    {
        cin >> idCiudadOrigen;
        cin >> idCiudadDestino;
        cin >> tiempoDesplazamiento;
        grafoCiudades->agregarArista(idCiudadOrigen, idCiudadDestino, tiempoDesplazamiento);
        // cout << "ass" << i << endl;
    }

    // cout<<"a"<<endl;
    misiones->ejercicio(O);
}
