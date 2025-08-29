#include <iostream>
#include <string>
#include "tads/ej2/HASH_Biblio.cpp"

using namespace std;

int main()
{
    HASH *tabla = new HASH();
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
            tabla->ADD(id, titulo);
        }
        else if (operacion == "FIND")
        {
            cin >> id;
            tabla->FIND(id);
        }
        else if (operacion == "TOGGLE")
        {
            cin >> id;
            tabla->TOGGLE(id);
        }
        else if (operacion == "COUNT")
        {
            tabla->COUNT();
        }
    }


    return 0;
}
