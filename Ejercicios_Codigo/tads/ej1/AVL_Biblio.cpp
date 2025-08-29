#include <iostream>
#include <string>
using namespace std;

class AVL
{
private:
	struct NodoAVL
	{
		int id;
		string titulo;
		bool habilitado;
		NodoAVL *izq, *der;
		int altura;
		NodoAVL(int d, string t) : id(d), titulo(t), habilitado(true), izq(nullptr), der(nullptr), altura(1) {}
	};

	NodoAVL *raiz;
	int cantHabilitados;
	int cantNoHabilitados;

	int max(int a, int b)
	{
		return a > b ? a : b;
	}

	int altura(NodoAVL *n)
	{
		return n ? n->altura : 0;
	}

	int balance(NodoAVL *n)
	{
		return n ? altura(n->izq) - altura(n->der) : 0;
	}

	NodoAVL *rotacionHoraria(NodoAVL *A)
	{
		NodoAVL *B = A->izq;
		NodoAVL *T2 = B->der;
		B->der = A;
		A->izq = T2;
		A->altura = 1 + max(altura(A->izq), altura(A->der));
		B->altura = 1 + max(altura(B->izq), altura(B->der));
		return B;
	}

	NodoAVL *rotacionAntiHoraria(NodoAVL *B)
	{
		NodoAVL *A = B->der;
		NodoAVL *T2 = A->izq;
		A->izq = B;
		B->der = T2;
		B->altura = 1 + max(altura(B->izq), altura(B->der));
		A->altura = 1 + max(altura(A->izq), altura(A->der));
		return A;
	}

	NodoAVL *insertarAux(NodoAVL *&nodo, int id, string titulo)
	{
		if (!nodo)
		{
			this->cantHabilitados++;
			return new NodoAVL(id, titulo);
		}

		if (id < nodo->id)
			nodo->izq = insertarAux(nodo->izq, id, titulo);
		else if (id > nodo->id)
			nodo->der = insertarAux(nodo->der, id, titulo);
		else
		{
			nodo->titulo = titulo;
			if (!nodo->habilitado)
			{
				nodo->habilitado = true;
				this->cantHabilitados++;
				this->cantNoHabilitados--;
			}
			return nodo;
		}

		nodo->altura = 1 + max(altura(nodo->izq), altura(nodo->der));

		int balanceo = balance(nodo);

		if (balanceo > 1 && id < nodo->izq->id)
			return rotacionHoraria(nodo);

		if (balanceo < -1 && id > nodo->der->id)
			return rotacionAntiHoraria(nodo);

		if (balanceo > 1 && id > nodo->izq->id)
		{
			nodo->izq = rotacionAntiHoraria(nodo->izq);
			return rotacionHoraria(nodo);
		}

		if (balanceo < -1 && id < nodo->der->id)
		{
			nodo->der = rotacionHoraria(nodo->der);
			return rotacionAntiHoraria(nodo);
		}

		return nodo;
	}

	string buscarLibro(NodoAVL *nodo, int id)
	{
		if (!nodo)
		{
			return "libro_no_encontrado";
		}

		if (id < nodo->id)
			return buscarLibro(nodo->izq, id);
		else if (id > nodo->id)
			return buscarLibro(nodo->der, id);
		else
		{
			return nodo->titulo + (nodo->habilitado ? " H" : " D");
		}
	}

	string cambiarDisponibilidad(NodoAVL *&nodo, int id)
	{
		if (!nodo)
		{
			return "libro_no_encontrado";
		}

		if (id < nodo->id)
			return cambiarDisponibilidad(nodo->izq, id);
		else if (id > nodo->id)
			return cambiarDisponibilidad(nodo->der, id);
		else
		{
			if (nodo->habilitado)
			{
				nodo->habilitado = false;
				this->cantHabilitados--;
				this->cantNoHabilitados++;
			}
			else
			{
				nodo->habilitado = true;
				this->cantHabilitados++;
				this->cantNoHabilitados--;
			}
			return "";
		}
	}
	void destruitA(NodoAVL*& a){
		if(!a) return 

		destruitA(a->izq);
		destruitA(a->der);
		delete a;
		a = NULL;
	}

public:
	AVL()
	{
		this->raiz = NULL;
		this->cantNoHabilitados = 0;
		this->cantHabilitados = 0;
	}
	~AVL()
	{

		this->cantNoHabilitados = 0;
		this->cantHabilitados = 0;
		destruitA(this->raiz);
		delete this->raiz;
	}
	void ADD(int id, string titulo)
	{
		raiz = insertarAux(raiz, id, titulo);
	}

	void FIND(int id)
	{
		cout << buscarLibro(raiz, id) << endl;
	}

	void TOGGLE(int id)
	{
		string result = cambiarDisponibilidad(raiz, id);
		if (!result.empty())
		{
			cout << result << endl;
		}
	}

	void COUNT()
	{
		cout << (this->cantHabilitados + this->cantNoHabilitados) << " " << this->cantHabilitados << " " << this->cantNoHabilitados << endl;
	}
};
