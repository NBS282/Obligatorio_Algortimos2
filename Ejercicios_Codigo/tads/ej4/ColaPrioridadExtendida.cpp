#include <iostream>
#include <string>
using namespace std;
class ColaPrioridadExtendida
{
private:
    struct nodoPedido
    {
        int id;
        int prioridad;
        bool paraLlevar;
        bool eliminado;
        string items;
        nodoPedido(int d, int p, bool l, string i) : id(d), prioridad(p), paraLlevar(l), items(i), eliminado(false) {}
    };

    struct nodoHash
    {
        int id;
        int posEnHeap;
        nodoHash *sig;
        nodoHash(int id, int pos) : id(id), posEnHeap(pos), sig(nullptr) {}
    };

    nodoPedido **heap;
    int primeroLibre;
    int capacidad;
    nodoHash **hash;
    int largoHash;
    double factorCarga;
    int cantElementos;

    bool esPrimo(int n)
    {
        if (n <= 1)
            return false;
        for (int i = 2; i <= n / 2; i++) // sqrt(n)
        {
            if (n % i == 0)
                return false;
        }
        return true;
    }

    int sigPrimo(unsigned int n)
    {
        n = n * 2 + 1;
        while (!esPrimo(n))
            n = n + 1;
        return n;
    }

    int hashFunc(int clave)
    {
        return clave ^ 2;
    }

    void calcularFactorDeCarga()
    {
        this->factorCarga = (float)(this->cantElementos) / this->largoHash;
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
    bool comparar(int pos, int posPadre)
    {
        // retorna si pos es menor a pospadre

        if (heap[pos]->prioridad < heap[posPadre]->prioridad)
        {
            return true;
        }
        else if (heap[pos]->prioridad == heap[posPadre]->prioridad)
        {
            if (heap[pos]->paraLlevar == true && heap[posPadre]->paraLlevar == false)
            {
                return true;
            }
            else if (heap[pos]->paraLlevar == heap[posPadre]->paraLlevar && heap[pos]->id < heap[posPadre]->id)
            {
                return true;
            }
        }
        return false;
    }

    // X revisar funcion comparar, "En caso que dos pedidos tengan la misma prioridad y
    // X sean para llevar (o para comer en el lugar), se debe entregar primero el que tenga id más bajo."

    void setPosEnHash(int id, int posEnHeap)
    {

        int pos = abs(hashFunc(id)) % this->largoHash;
        nodoHash *aux = hash[pos];
        while (aux)
        {
            if (aux->id == id)
            {
                aux->posEnHeap = posEnHeap;
                return;
            }
            aux = aux->sig;
        }
    }

    void intercambiar(int pos1, int pos2)
    {

        nodoPedido *aux = heap[pos1];
        setPosEnHash(heap[pos1]->id, pos2);
        setPosEnHash(heap[pos2]->id, pos1);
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

    void eliminarEnLista(nodoHash *n, int id)
    {
        if (!n)
            return;

        if (heap[n->posEnHeap]->id == id)
        {
            heap[n->posEnHeap]->eliminado = true;
        }
        else
        {
            eliminarEnLista(n->sig, id);
        }
    }

    void eliminarEnHash(int id)
    {

        int pos = abs(hashFunc(id)) % this->largoHash;
        eliminarEnLista(hash[pos], id);
    }

    int buscarPosEnHeap(nodoHash *n, int id)
    {
        if (!n)
            return -1;
        if (n->id == id)
        {
            return n->posEnHeap;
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

    void eliminarElem(int id)
    {
        int pos = posEnHeap(id);
        heap[pos]->eliminado = true;
    }

    void eliminarPeak()
    {

        if (estaVacio())
        {
            return;
        }

        intercambiar(1, primeroLibre - 1);
        // eliminarEnHash(heap[primeroLibre - 1]->id);
        delete heap[primeroLibre - 1];
        heap[primeroLibre - 1] = nullptr; // me aseguro de que no quede en basura
        primeroLibre--;
        hundir(1);
    }

    int insertarHeap(nodoPedido *pedido)
    {
        heap[primeroLibre] = pedido;
        flotar(primeroLibre);
        primeroLibre++;
    }

    void insertarHash(int id, int posEnHeap, nodoHash **&vectorHash, int largoHash)
    {
        nodoHash *ins = new nodoHash(id, posEnHeap);
        int pos = abs(hashFunc(id)) % largoHash;
        ins->sig = vectorHash[pos];
        vectorHash[pos] = ins;
    }

    void reHash()
    {
        int primoSig = this->sigPrimo(this->largoHash);
        nodoHash **nuevo = new nodoHash *[primoSig]();
        for (int i = 0; i < this->largoHash; i++)
        {
            nodoHash *aux = hash[i];
            while (aux)
            {
                insertarHash(aux->id, aux->posEnHeap, nuevo, primoSig);
                nodoHash *temp = aux;
                aux = aux->sig;
                delete temp;
            }
        }
        delete[] this->hash;
        this->hash = nuevo;
        this->largoHash = primoSig;
    }

    void peek()
    {
        while (!estaVacio() && heap[1]->eliminado)
        {
            eliminarPeak();
        }
        if (!estaVacio())
        {
            cout << heap[1]->id << " " << heap[1]->prioridad << " "
                 << (heap[1]->paraLlevar ? "true" : "false") << " "
                 << heap[1]->items << endl;
        }
    }

public:
    ColaPrioridadExtendida(int tam)
    {

        primeroLibre = 1;
        cantElementos = 0;
        capacidad = tam;
        heap = new nodoPedido *[tam + 1]();
        this->largoHash = tam / 4; // ese tamaño es para intentar garantizar una mejor distribucion
        hash = new nodoHash *[largoHash]();
        calcularFactorDeCarga();
    }

    ~ColaPrioridadExtendida()
    {
        for (int i = 0; i < this->largoHash; i++)
        {
            while (hash[i])
            {
                nodoHash *aux = hash[i];
                hash[i] = hash[i]->sig;
                delete aux;
            }
        }

        for (int i = 0; i < capacidad; i++)
        {
            delete heap[i];
        }

        delete[] heap;
        delete[] hash;
    }

    void I(int id, int prioridad, bool paraLlevar, string items)
    { // ingresa un pedido

        if (!estaLleno())
        {
            nodoPedido *ins = new nodoPedido(id, prioridad, paraLlevar, items);
            if (this->factorCarga > 0.6)
            {
                reHash();
                // calcularFactorDeCarga();
            }
            insertarHash(id, primeroLibre, this->hash, this->largoHash);
            insertarHeap(ins);
            cantElementos++;
            calcularFactorDeCarga();
        }
    }

    void E(int id)
    { // entrega un pedido
        if (!estaVacio())
        {
            eliminarElem(id);
        }
    }

    void C(int id)
    { // cambia pedido a "para llevar"
        int pos = posEnHeap(id);
        heap[pos]->paraLlevar = true;
        hundir(pos);
        // pos = posEnHeap(id);
        flotar(pos);
    }

    // X hundir y flotar en heap la posicion, cambia pos en heap

    void imprimir()
    {
        peek();
        eliminarPeak();
    }
};