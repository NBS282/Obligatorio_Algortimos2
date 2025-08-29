#include <iostream>
#include <string>
#include "tads/ej3/MinHeap.cpp"

int main()
{
    int cant = 0;
    cin >> cant;
    MinHeap *heap = new MinHeap(cant);
    int id = 0;
    int precio = 0;
    for (int i = 0; i < cant; i++)
    {
        cin >> id;
        cin >> precio;
        heap->insertarVec(id, precio);
    }
    heap->insertarAlHeap();
    int k = 0;
    cin >> k;
    for (int i = 0; i < k; i++)
    {
        cout << heap->peek() << endl;
        heap->eliminar();
    }

    return 0;
}