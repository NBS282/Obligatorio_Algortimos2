#include <iostream>
#include <string>
#include "tads/ej6/MAINej6.cpp"

int main()
{
    int C = 0;
    cin >> C;
    
    int idCiudad = 0;
    string nomCiudad = "";

    ejercicio6 *ej6 = new ejercicio6(C);

    GrafoLista *gABC = new GrafoLista(C, false, true);
    GrafoLista *gBAC = new GrafoLista(C, false, true);

    for (int i = 0; i < C; i++)
    {
        cin >> idCiudad;
        cin >> nomCiudad;

        ej6->agregarIdCiudad(idCiudad, nomCiudad);
    }
    
    int S, En, T, P;
    cin >> S;
    cin >> En;
    cin >> T;
    cin >> P;

    int E;

    cin >> E;

    int origen, destino, peso;
    for (int i = 0; i < E; i++)
    {
        cin >> origen;
        cin >> destino;
        cin >> peso;
        gABC->agregarArista(origen, destino, peso);
        gBAC->agregarArista(origen, destino, peso);
    }
    ej6->cargarPuntos(S, En, T, P);
    ej6->agregarGrafo(gABC, "ABC");
    ej6->agregarGrafo(gBAC, "BAC");

    ej6->ejercicio();
}