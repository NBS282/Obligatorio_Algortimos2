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
    int hashSize;
    nodoHash **hash;

    int hashFunc(int clave)
    {
        return clave % hashSize;
    }

    bool estaLleno()
    {
        return primeroLibre >= capacidad;
    }

    bool estaVacio()
    {
        return primeroLibre == 1;
    }

    bool comparar(int pos, int posPadre)
    {
        return heap[pos]->tiempo < heap[posPadre]->tiempo;
    }

    void setPosEnHash(int id, int posEnHeap)
    {
        int pos = abs(hashFunc(id)) % hashSize;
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
        int poshash = abs(hashFunc(id)) % this->hashSize;
        int posHeap = buscarPosEnHeap(hash[poshash], id);
        return posHeap;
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
            return;
        int posPadre = pos / 2;
        if (comparar(pos, posPadre))
        {
            intercambiar(posPadre, pos);
            flotar(posPadre);
        }
    }

    int hijomenor(int der, int izq)
    {
        if (izq >= primeroLibre)
            return -1;
        if (der < primeroLibre && comparar(der, izq))
            return der;
        return izq;
    }

    void hundir(int pos)
    {
        if (pos >= primeroLibre)
            return;
        int posHijoIzq = pos * 2;
        int posHijoDer = pos * 2 + 1;
        int menorhijo = hijomenor(posHijoDer, posHijoIzq);
        if (menorhijo != -1 && comparar(menorhijo, pos))
        {
            intercambiar(menorhijo, pos);
            hundir(menorhijo);
        }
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
        int pos = abs(hashFunc(id)) % hashSize;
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
        int pos = abs(hashFunc(id)) % hashSize;
        eliminarLista(hash[pos], id);
    }

    void eliminarPeak()
    {
        if (estaVacio())
            return;
        intercambiar(1, primeroLibre - 1);
        eliminarHash(heap[primeroLibre - 1]->idCiudad);
        delete heap[primeroLibre - 1];
        heap[primeroLibre - 1] = nullptr;
        primeroLibre--;
        hundir(1);
    }

    int peek()
    {
        return heap[1]->idCiudad;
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
        int pos = abs(hashFunc(idCiudad)) % hashSize;
        return buscarEnlista(hash[pos], idCiudad);
    }

public:
    ColaPrioExtendida(int ciudades)
    {
        this->capacidad = ciudades;
        this->primeroLibre = 1;
        this->hashSize = ciudades * 2 + 1;
        this->heap = new nodoCiudad *[ciudades + 1]();
        this->hash = new nodoHash *[hashSize]();
    }

    ~ColaPrioExtendida()
    {
        for (int i = 0; i < hashSize; i++)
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
        return -1; // Valor de retorno en caso de que la cola esté vacía
    }

    bool estaVacia()
    {
        return primeroLibre == 1;
    }
};