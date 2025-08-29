#include <iostream>
#include <string>
#include "tads/ej4/ColaPrioridadExtendida.cpp"

using namespace std;

int main()
{
    int N = 0;
    cin >> N;
    int O = 0;
    cin >> O;
    ColaPrioridadExtendida *cola = new ColaPrioridadExtendida(O);
    string op = "";
    int id = 0;
    int prioridad = 0;
    string llevar_str = "";
    bool llevar = false;
    string items = "";

    // Limpiamos el buffer de entrada

    for (int i = 0; i < O; i++)
    {
        cin >> op;
        cin >> id;

        // Leer la línea completa para items

        if (op == "I")
        {
            cin >> prioridad;
            cin >> llevar_str;
            cin >> items;
            // Convertimos el string a booleano
            llevar = (llevar_str == "true");
            cola->I(id, prioridad, llevar, items);
        }
        if (op == "E")
        {
            cola->E(id);
        }
        if (op == "C")
        {
            cola->C(id);
        }
    }
    for (int i = 0; i < N; i++)
    {
        cola->imprimir();
    }
    return 0;
}
