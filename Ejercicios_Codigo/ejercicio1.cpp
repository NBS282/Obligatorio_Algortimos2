#include <iostream>
#include <string>
#include <cstring>
#include "tads/ej1/AVL_Biblio.cpp"

int main()
{
    AVL *arbol = new AVL();
    int cant = 0;
    cin >> cant;
    string operacion = "";
    string titulo = "";
    int id = 0;

    for (int i = 0; i < cant; i++)
    {
        cin >> operacion;

        if (operacion == "ADD")
        {
            cin >> id;
            cin >> titulo;
            arbol->ADD(id, titulo);
        }
        else if (operacion == "FIND")
        {
            cin >> id;
            arbol->FIND(id);
        }
        else if (operacion == "TOGGLE")
        {
            cin >> id;
            arbol->TOGGLE(id);
        }
        else if (operacion == "COUNT")
        {
            arbol->COUNT();
        }
    }
    return 0;
}