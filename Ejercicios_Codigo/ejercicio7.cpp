#include <iostream>
using namespace std;

struct estudiante {
    int IndicePrimeraCancion;
    int IndiceUltimaCancion;
    int tiempoDeEscucha;
    estudiante(int a, int b, int c) : IndicePrimeraCancion(a), IndiceUltimaCancion(b), tiempoDeEscucha(c){}

};

// Verifica si es posible asignar canciones a los estudiantes de forma que cada uno no exceda `minMaxDuracion`
bool sePuedeAsignar(int *canciones, int cantidadCanciones, int cantidadEstudiantes, int minMaxDuracion) {
    int total = 0;
    int cancionActual = 0;

    for (int i = 0; i < cantidadEstudiantes; i++) {
        total = 0;
        while (cancionActual < cantidadCanciones && total + canciones[cancionActual] <= minMaxDuracion) {
            total += canciones[cancionActual];
            cancionActual++;
        }
        if (cancionActual == cantidadCanciones) return true; // Todas las canciones asignadas
    }

    return cancionActual == cantidadCanciones; // Confirma si quedaron canciones sin asignar
}

int maximo(int a, int b){
    return a > b ? a : b;
}
// Encuentra el tiempo máximo mínimo posible usando búsqueda binaria
int tiempoMaximoMinimo(int *canciones, int cantidadCanciones, int cantidadEstudiantes) {
    int min = 0;
    int max = 0;

    for (int i = 0; i < cantidadCanciones; i++) {
        min = maximo(min, canciones[i]); // El mínimo posible es la duración máxima de una canción
        max += canciones[i];          // El máximo posible es la suma de todas las canciones
    }

    while (min < max) { 
        int medio = (min + max) / 2;
        if (sePuedeAsignar(canciones, cantidadCanciones, cantidadEstudiantes, medio)) {
            max = medio; // Si es posible, buscamos un menor máximo
        } else {
            min = medio + 1; // Incrementamos el mínimo permitido
        }
    }

    return min;
}

int main() {
    int cantidadCanciones;
    cin >> cantidadCanciones;

    int *canciones = new int[cantidadCanciones];
    for (int i = 0; i < cantidadCanciones; i++) {
        cin >> canciones[i];
    }

    int cantidadEstudiantes;
    cin >> cantidadEstudiantes;

    int minMaxDuracion = tiempoMaximoMinimo(canciones, cantidadCanciones, cantidadEstudiantes);

    estudiante **listaEstudiantes = new estudiante *[cantidadEstudiantes]();
    for (int i = 0; i < cantidadEstudiantes; i++) {
        listaEstudiantes[i] = new estudiante(-1, -1, -1);
    }

    int total = 0;
    int cancionActual = 0;
    for (int i = 0; i < cantidadEstudiantes && cancionActual < cantidadCanciones; i++) {
        listaEstudiantes[i]->IndicePrimeraCancion = cancionActual + 1; // 1-indexado
        total = 0;

        while (cancionActual < cantidadCanciones && total + canciones[cancionActual] <= minMaxDuracion) {
            total += canciones[cancionActual];
            cancionActual++;
        }

        listaEstudiantes[i]->IndiceUltimaCancion = cancionActual; // Ya es 1-indexado
        listaEstudiantes[i]->tiempoDeEscucha = total;
    }

    for (int i = 0; i < cantidadEstudiantes; i++) {
        if (listaEstudiantes[i]->IndicePrimeraCancion != -1) {
            cout << listaEstudiantes[i]->tiempoDeEscucha << " "
                 << listaEstudiantes[i]->IndicePrimeraCancion << " "
                 << listaEstudiantes[i]->IndiceUltimaCancion << endl;
        }
    }
    cout << minMaxDuracion << endl;

    // Liberar memoria
    for (int i = 0; i < cantidadEstudiantes; i++) {
        delete listaEstudiantes[i];
    }
    delete[] listaEstudiantes;
    delete[] canciones;

    return 0;
}
