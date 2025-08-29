#include <iostream>
using namespace std;

class ColaPrioExtendida
{

private:
    struct nodoCiudad
    {
        int idCiudad;
        int tiempo;
        nodoCiudad *sig;
        nodoCiudad(int id, int t) : idCiudad(id), tiempo(t), sig(nullptr) {};
    };

    struct nodoHash
    {
        int idciudad;
        int posHeap;
        nodoHash *sig;
        nodoHash(int id, int p) : idciudad(id), posHeap(p), sig(nullptr) {};
    };

    nodoCiudad **heap;
    int primeroLibre;
    int capacidad;
    int largoHash;
    // bool *yaInsertados;
    nodoHash **hash;

    int hashFunc(int clave)
    {
        return clave ^ 2;
    }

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

    int buscarPosEnHeap(nodoHash *n, int id)
    {
        if (!n)
            return -1;
        if (n->idciudad == id)
        {
            return n->posHeap;
        }
        else
        {
            return buscarPosEnHeap(n->sig, id);
        }
    }

    int posEnHeap(int id)
    {
        int poshash = abs(hashFunc(id)) % this->largoHash;
        int posHeap = buscarPosEnHeap(hash[poshash], id);
        return posHeap;
    }

    int comparar(int pos, int posPadre) // retorna si pos es menor que pospadre
    {
        if (heap[pos]->tiempo < heap[posPadre]->tiempo)
        {
            return true;
        }
        if (heap[pos]->tiempo == heap[posPadre]->tiempo)
        {
            if (heap[pos]->idCiudad < heap[posPadre]->idCiudad)
            {
                return true;
            }
        }

        return false;
    }

    void setPosEnHash(int id, int posEnHeap)
    {

        int pos = abs(hashFunc(id)) % this->largoHash;
        nodoHash *aux = hash[pos];
        while (aux)
        {
            if (aux->idciudad == id)
            {
                aux->posHeap = posEnHeap;
                return;
            }
            aux = aux->sig;
        }
    }

    void intercambiar(int pos1, int pos2)
    {

        nodoCiudad *aux = heap[pos1];
        setPosEnHash(heap[pos1]->idCiudad, pos2);
        setPosEnHash(heap[pos2]->idCiudad, pos1);
        heap[pos1] = heap[pos2];
        heap[pos2] = aux;
    }

    void flotar(int pos)
    {
        if (pos == 1)
            return; // Si es la raíz, no hacer nada
        int posPadre = pos / 2;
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

        if (der <= primeroLibre - 1 && comparar(der, izq))
            return der;

        return izq;
    }

    void hundir(int pos)
    {
        if (pos == primeroLibre - 1)
            return; // CB

        int posHijoDer = pos * 2 + 1;
        int posHijoIzq = pos * 2;
        int menorhijo = hijomenor(posHijoDer, posHijoIzq);
        // Tiene dos hijos
        if (menorhijo != -1)
        {
            if (comparar(menorhijo, pos))
            {
                intercambiar(menorhijo, pos);
                hundir(menorhijo);
            }
        }
        return;
    }

    void insertarHeap(nodoCiudad *ciudad)
    {
        heap[primeroLibre] = ciudad;
        flotar(primeroLibre);
        primeroLibre++;
    }

    void insertarHash(int id, int posEnHeap)
    {
        nodoHash *ins = new nodoHash(id, posEnHeap);
        int pos = abs(hashFunc(id)) % this->largoHash;
        ins->sig = hash[pos];
        hash[pos] = ins;
    }

    void eliminarLista(nodoHash *&c, int id)
    {
        if (!c)
            return;
        if (c->idciudad == id)
        {
            nodoHash *aux = c;
            c = c->sig;
            delete aux;
        }
        else
        {
            eliminarLista(c->sig, id);
        }
    }

    void eliminarHash(int id)
    {
        int pos = abs(hashFunc(id)) % largoHash;
        eliminarLista(hash[pos], id);
    }

    void eliminarPeak()
    {

        if (estaVacio())
            return;

        intercambiar(1, primeroLibre - 1);
        eliminarHash(heap[primeroLibre - 1]->idCiudad);
        delete heap[primeroLibre - 1];
        heap[primeroLibre - 1] = nullptr; // me aseguro de que no quede en basura
        primeroLibre--;
        hundir(1);
    }
    bool buscarEnlista(nodoHash *c, int idCiudad)
    {

        if (!c)
            return false;
        if (c->idciudad == idCiudad)
        {
            return true;
        }
        else
        {
            return buscarEnlista(c->sig, idCiudad);
        }
    }
    bool estaEnHeap(int idCiudad)
    {
        int pos = abs(hashFunc(idCiudad)) % largoHash;
        return buscarEnlista(hash[pos], idCiudad);
    }

    int peek()
    {
        return heap[1]->idCiudad;
    }

public:
    ColaPrioExtendida(int ciudades)
    { // constructor
        this->capacidad = ciudades;
        this->primeroLibre = 1;
        this->largoHash = ciudades * 2 + 1;
        this->heap = new nodoCiudad *[ciudades + 1]();
        this->hash = new nodoHash *[largoHash]();
        // this->yaInsertados = new bool[ciudades]();
    }

    ~ColaPrioExtendida()
    {
        // desctructor
        for (int i = 0; i < largoHash; i++)
        {
            while (hash[i])
            {
                nodoHash *aux = hash[i];
                hash[i] = hash[i]->sig;
                delete aux;
            }
        }
        for (int i = 1; i < primeroLibre; i++)
        {

            delete heap[i];
        }
        delete[] heap;
        delete[] hash;
    }

    void encolar(int idCiudad, int tiempo)
    {
        bool esta = estaEnHeap(idCiudad);
        if (!estaLleno() && !esta)
        {
            nodoCiudad *ins = new nodoCiudad(idCiudad, tiempo);
            insertarHash(idCiudad, primeroLibre);
            insertarHeap(ins);
        }
        else if (esta)
        {
            int pos = posEnHeap(idCiudad);
            heap[pos]->tiempo = tiempo;
            flotar(pos);
            hundir(pos);
        }
    }
    int desencolar()
    {
        if (!estaVacia())
        {
            int ret = peek();
            eliminarPeak();
            return ret;
        }
        else
        {
            return -1;
        }
    }

    bool estaVacia()
    {
        return primeroLibre == 1;
    }
};