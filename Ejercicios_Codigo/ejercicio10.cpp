#include <iostream>
#include <string>
#include "tads/ej10/Jardin.cpp"

using namespace std;
int main()
{
    int N, F;
    cin >> N >> F;

    // Crear el arreglo de flores
    Flor **flores = new Flor *[F];
    for (int i = 0; i < F; i++)
    {
        flores[i] = new Flor;
        cin >> flores[i]->color >> flores[i]->fila;
    }

    // Crear el jardín vacío
    Jardin *jardin = new Jardin(N);

    int floresActuales = 0;
    int floresMaximas = 0;

    // Iniciar la búsqueda de la mejor solución
    jardin->mochilaFlores(flores, F, 0, 0, floresActuales, floresMaximas);

    // Mostrar el resultado
    cout << floresMaximas << endl;

    // Liberar memoria de las flores
    for (int i = 0; i < F; i++)
    {
        delete flores[i];
    }
    delete[] flores;

    return 0;
}