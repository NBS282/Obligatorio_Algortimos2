#include <iostream>
#include <cassert>
using namespace std;

class MinHeap
{
private:
    struct NodoHeap
    {
        int precio;
        int id;
        NodoHeap(int i, int p) : id(i), precio(p) {};
    };

    int capacidad;
    int primeroLibre;
    NodoHeap **vec;
    int *id_usados;

    // Verifica si el heap está lleno
    bool estaLleno()
    {
        return primeroLibre > capacidad;
    }

    // Verifica si el heap está vacío
    bool estaVacio()
    {
        return primeroLibre == 1;
    }

    // Devuelve el índice del padre
    int padre(int pos)
    {
        return pos / 2;
    }

    // retorna si pos es menor a pospadre
    bool comparar(int pos, int posPadre)
    {
        if (vec[posPadre]->precio == vec[pos]->precio)
        {
            return vec[posPadre]->id < vec[pos]->id;
        }
        else
        {
            return vec[posPadre]->precio > vec[pos]->precio;
        }
    }

    // Intercambiar dos nodos
    void intercambiar(int pos1, int pos2)
    {
        NodoHeap *aux = vec[pos1];
        vec[pos1] = vec[pos2];
        vec[pos2] = aux;
    }

    // Mueve un nodo hacia arriba para mantener la propiedad de heap
    void flotar(int pos)
    {
        if (pos == 1)
            return; // Si es la raíz, no hacer nada

        int posPadre = padre(pos);
        if (comparar(pos, posPadre))
        {
            intercambiar(posPadre, pos);
            flotar(posPadre); // Llamada recursiva
        }
        return;
    }

    int hijomenor(int der, int izq)
    {
        if (izq > primeroLibre - 1)
            return -1;

        if (der <= primeroLibre - 1 && comparar(der,izq)) return der;
        
        return izq;
    }

    void hundir(int pos)
    {
        if (pos == primeroLibre -1) return; // CB

        int posHijoDer = pos * 2 + 1;
        int posHijoIzq = pos * 2;
        int menorhijo = hijomenor(posHijoDer,posHijoIzq);
        // Tiene dos hijos
        if(menorhijo != -1){
            if(comparar(menorhijo,pos)){
                intercambiar(menorhijo,pos);
                hundir(menorhijo);
            }
        }
        return;
    }

    // Inserta un nuevo nodo en el heap
    void insertar(int id, int precio)
    {
        if (!estaLleno())
        {
            vec[primeroLibre] = new NodoHeap(id, precio);
            flotar(primeroLibre);
            primeroLibre++;
        }
    }

public:
    // Constructor
    MinHeap(int tam)
    {
        vec = new NodoHeap *[tam + 1]; // +1 porque empezamos desde 1
        primeroLibre = 1;
        capacidad = tam;
        id_usados = new int[tam+1]; // tamaño maximo de id dado en la letra
        for (int i = 1; i < tam+1; i++)
        {
            id_usados[i] = INT_MIN;
        }
    }

    // Destructor
    ~MinHeap()
    {
        for (int i = 1; i < primeroLibre; i++)
        {
            delete vec[i];
        }
        delete[] vec;
        delete[] id_usados;
    }

    void insertarVec(int id, int precio)
    {
        if (id_usados[id] != INT_MIN && id_usados[id] > precio)
        {
            id_usados[id] = precio;
        }
        else if (id_usados[id] == INT_MIN)
        {
            id_usados[id] = precio;
        }
    }

    void insertarAlHeap()
    {
        for (int i = 1; i < capacidad+1; i++)
        {
            if (id_usados[i] != INT_MIN)
            {
                insertar(i, id_usados[i]);
            }
        }
    }

    // Devuelve el id del nodo en la raíz (el más barato)
    int peek()
    {
        return vec[1]->id;
    }

    // Elimina el nodo en la raíz (el más barato)
    void eliminar()
    {
        if (estaVacio())
            return;

        intercambiar(1, primeroLibre - 1);
        delete vec[primeroLibre - 1];
        primeroLibre--;
        hundir(1);
    }

    // Método de depuración opcional
    void imprimir()
    {
        cout << "Heap: [";
        for (int i = 1; i < primeroLibre; i++)
        {
            cout << "(" << vec[i]->id << ", " << vec[i]->precio << ")";
            if (i != primeroLibre - 1)
                cout << ", ";
        }
        cout << "]" << endl;
    }
};
