#include <iostream>
#include <string>
using namespace std;

class HASH
{
private:
    struct NodoHash
    {
        int id;
        string titulo;
        bool habilitado;
        NodoHash(int d, string t, bool h) : id(d), titulo(t), habilitado(h) {}
    };

    NodoHash **vector;
    int largoVector;
    int cantElementos;
    double factorCarga;
    int cantNoHabilitados;

    int hashFunc1(int clave)
    {
        return 2 * clave + 3;
    }

    int hashFunc2(int clave)
    {
        return clave ^ 2;
    }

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

    void calcularFactorCarga()
    {
        this->factorCarga = (float)(this->cantElementos) / this->largoVector;
    }

    bool insertar(NodoHash **&vectorInserto, int largoVectorInserto, int id, string titulo, bool habilitado)
    {
        int i = 0;
        bool ok = false;
        bool ins = false;

        while (!ok)
        {
            int pos = abs(hashFunc1(id) + i * hashFunc2(id)) % largoVectorInserto;

            if (vectorInserto[pos] == NULL)
            {
                vectorInserto[pos] = new NodoHash(id, titulo, habilitado);
                ok = true;
                ins = true;
            }
            else if (vectorInserto[pos]->id == id)
            {
                if (!vectorInserto[pos]->habilitado && habilitado)
                {
                    vectorInserto[pos]->habilitado = true;
                    cantNoHabilitados--;
                }
                vectorInserto[pos]->titulo = titulo;
                ok = true;
                ins = false;
            }
            else
            {
                i++;
            }
        }

        return ins;
    }

    void reHash()
    {
        /*cout << "INFO ANTES DEL REHASH!!!!" << endl;
        cout << "largo de la tabla: " << this->largoVector << "factor carga: " << this->factorCarga << endl;
        cout << mostrar();*/
        int largoNuevo = sigPrimo(this->largoVector);
        NodoHash **vectorNuevo = new NodoHash *[largoNuevo];
        for (int i = 0; i < largoNuevo; i++)
        {
            vectorNuevo[i] = NULL;
        }

        // Reinsertar elementos en el nuevo vector
        for (int i = 0; i < this->largoVector; i++)
        {
            if (this->vector[i] != NULL)
            {
                NodoHash *aux = this->vector[i];
                insertar(vectorNuevo, largoNuevo, aux->id, aux->titulo, aux->habilitado);
            }
        }

        // Liberar memoria del viejo vector
        delete[] this->vector;

        // Actualizar el vector y el tamaño
        this->vector = vectorNuevo;
        this->largoVector = largoNuevo;
        /*cout << endl;
        cout << "INFO DESPUES DEL REHASH!!!!!!!!!!!!!" << endl;
        cout << "largo de la tabla: " << this->largoVector << " factor carga: " << this->factorCarga << endl;
        cout << mostrar();*/
    }

    string pertenece(int id)
    {
        for (int i = 0; i < this->largoVector; i++)
        {
            int pos = abs(hashFunc1(id) + i * hashFunc2(id)) % this->largoVector;

            if (this->vector[pos] == NULL)
            {
                return "libro_no_encontrado";
            }
            if (this->vector[pos]->id == id)
            {
                return this->vector[pos]->titulo + (this->vector[pos]->habilitado ? " H" : " D");
            }
        }
        return "";
    }

    string habilitar(int id)
    {
        for (int i = 0; i < this->largoVector; i++)
        {
            int pos = abs(hashFunc1(id) + i * hashFunc2(id)) % largoVector;

            if (vector[pos] == NULL)
            {
                return "libro_no_encontrado";
            }
            if (vector[pos]->id == id)
            {
                if (vector[pos]->habilitado)
                {
                    vector[pos]->habilitado = false;
                    cantNoHabilitados++;
                }
                else
                {
                    vector[pos]->habilitado = true;
                    cantNoHabilitados--;
                }
                return "";
            }
        }
        return "";
    }

public:
    HASH()
    {
        this->cantElementos = 0;
        this->cantNoHabilitados = 0;
        this->largoVector = 101;
        this->vector = new NodoHash *[largoVector];
        for (int i = 0; i < largoVector; i++)
        {
            this->vector[i] = NULL;
        }
        this->cantNoHabilitados = 0;
        this->factorCarga = 0;
    }

    ~HASH()
    {
        for (int i = 0; i < this->largoVector; i++)
        {
            delete this->vector[i];
        }
        delete[] this->vector;
    }

    void ADD(int id, string titulo)
    {
        // hay que ver con que valor inicializar la tabla de hash y el caso donde no esta inicializada!!!!!
        // cout << "el factor de carga es: " << this->factorCarga << endl;
        if (this->factorCarga >= 0.7)
        { // quizas es mejor solo hacer el segundo check?
            reHash();
        }

        if (this->insertar(this->vector, this->largoVector, id, titulo, true))
        {
            this->cantElementos++;
        }
        this->calcularFactorCarga();
    }

    void FIND(int id)
    {
        string resul = pertenece(id);
        if (!resul.empty())
        {
            cout << pertenece(id) << endl;
        }
    }

    void TOGGLE(int id)
    {
        string result = habilitar(id);
        if (!result.empty())
        {
            cout << result << endl;
        }
    }

    void COUNT()
    {
        cout << this->cantElementos << " " << this->cantElementos - this->cantNoHabilitados << " " << this->cantNoHabilitados << endl;
    }

    string mostrar()
    {
        string mostrar = "LISTADO DE LIBROS:";
        for (int i = 0; i < largoVector; i++)
        {
            if (vector[i])
                mostrar += ", titulo: [" + vector[i]->titulo + "] id(" + to_string(vector[i]->id) + ")";
        }
        return mostrar;
    }

    void forzarReHash()
    {
        reHash();
        cout << "rehash completado." << endl;
    }

    void mostrarLargho()
    {
        cout << this->largoVector << endl;
    }
};
