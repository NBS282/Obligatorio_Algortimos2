#include <iostream>
#include <string>
using namespace std;

class Pila
{
private:
    struct NodoPila
    {
        string Nom_ciudad;
        NodoPila *sig;
        NodoPila(string c) : Nom_ciudad(c), sig(nullptr) {}
    };

    NodoPila *pila;
    int largo;

    void vaciarDatos(NodoPila *&l)
    {
        if (l != nullptr)
        {
            vaciarDatos(l->sig);
            delete l;
            l = nullptr;
        }
    }

public:
    Pila()
    {
        pila = nullptr;
        largo = 0;
    }

    ~Pila()
    {
        vaciarDatos(pila);
        delete pila;
        pila = nullptr;
    }

    void push(string e)
    {
        NodoPila *nuevo = new NodoPila(e);

        if (!pila)
        {
            pila = nuevo;
        }

        nuevo->sig = pila;
        pila = nuevo;

        largo++;
    }

    string top() // Cambiado el tipo de retorno a string
    {
        return pila->Nom_ciudad;
    }

    void pop()
    {
        if (!pila)
            return; // Verifica que la pila no esté vacía antes de eliminar

        NodoPila *temp = pila;
        pila = pila->sig;
        delete temp;

        largo--;
    }

    unsigned int cantidadElementos()
    {
        return largo;
    }

    bool esVacia()
    {
        return largo == 0;
    }
};
