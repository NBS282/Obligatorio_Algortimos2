#include <iostream>
#include <string>
using namespace std;

// Estructura para representar una flor
struct Flor
{
    string color;
    int fila; // restricion de fila, -1 si no hay restriccion
};

// Clase para manejar la lógica del jardín
class Jardin
{
private:
    string **jardin;
    int tamano;

public:
    // uctor para inicializar el jardín con un tamaño dado
    Jardin(int tamano)
    {
        this->tamano = tamano;
        jardin = new string *[tamano];
        for (int i = 0; i < tamano; i++)
        {
            jardin[i] = new string[tamano];
            for (int j = 0; j < tamano; j++)
            {
                jardin[i][j] = " ";
            }
        }
    }

    // Destructor para liberar memoria del jardín
    ~Jardin()
    {
        for (int i = 0; i < tamano; i++)
        {
            delete[] jardin[i];
        }
        delete[] jardin;
    }

    // Funciones para verificar si una flor puede colocarse en una celda
    bool verificarCeldaSuperior(Flor *flor, int fila, int columna)
    {
        if (fila > 0)
        {
            if (jardin[fila - 1][columna] == flor->color)
                return false;
            if (columna > 0 && jardin[fila - 1][columna - 1] == flor->color)
                return false;
            if (columna < tamano - 1 && jardin[fila - 1][columna + 1] == flor->color)
                return false;
        }
        return true;
    }

    bool verificarCeldaInferior(Flor *flor, int fila, int columna)
    {
        if (fila < tamano - 1)
        {
            if (jardin[fila + 1][columna] == flor->color)
                return false;
            if (columna > 0 && jardin[fila + 1][columna - 1] == flor->color)
                return false;
            if (columna < tamano - 1 && jardin[fila + 1][columna + 1] == flor->color)
                return false;
        }
        return true;
    }

    bool verificarCeldaIzquierda(Flor *flor, int fila, int columna)
    {
        if (columna > 0 && jardin[fila][columna - 1] == flor->color)
            return false;
        return true;
    }

    bool verificarCeldaDerecha(Flor *flor, int fila, int columna)
    {
        if (columna < tamano - 1 && jardin[fila][columna + 1] == flor->color)
            return false;
        return true;
    }

    // Función que verifica si una flor puede ser colocada en la celda (fila, columna)
    bool puedoColocarFlor(Flor *flor, int fila, int columna)
    {
        if (flor->fila != -1 && fila != flor->fila) // fila
            return false;
        return verificarCeldaSuperior(flor, fila, columna) && // adyascentes
               verificarCeldaInferior(flor, fila, columna) &&
               verificarCeldaIzquierda(flor, fila, columna) &&
               verificarCeldaDerecha(flor, fila, columna);
    }

    // Función para colocar una flor en el jardín
    void colocarFlor(Flor *flor, int fila, int columna)
    {
        jardin[fila][columna] = flor->color;
    }

    // Función para sacar una flor del jardín
    void sacarFlor(int fila, int columna)
    {
        jardin[fila][columna] = " ";
    }

    // Función que calcula el número de posiciones restantes en el jardín
    int calcularPosicionesRestantes(int fila, int columna)
    {
        return tamano * tamano - (fila * tamano + columna);
    }

    // Función de poda: verifica si es posible seguir colocando flores
    bool poda(int floresActuales, int floresMaximas, int fila, int columna)
    {
        int posicionesRestantes = calcularPosicionesRestantes(fila, columna);
        return floresActuales + posicionesRestantes <= floresMaximas;
    }

    // Función principal para resolver el problema de las flores (backtracking)
    void mochilaFlores(Flor **flores, int cantidadFlores, int fila, int columna, int &floresActuales, int &floresMaximas)
    {
        // Si hemos alcanzado el final del jardín, verificamos si la cantidad actual es la mayor
        if (fila == tamano)
        {
            floresMaximas = max(floresMaximas, floresActuales);
            return;
        }

        // Poda: Si las flores actuales más las posiciones restantes no superan el máximo actual, retornamos
        
        if (poda(floresActuales, floresMaximas, fila, columna))
        {
            return;
        }

        // Calcular la siguiente fila y columna
        int siguienteFila = (columna == tamano - 1) ? fila + 1 : fila;
        int siguienteColumna = (columna == tamano - 1) ? 0 : columna + 1;

        // Intentamos colocar cada flor en la posición actual
        for (int i = 0; i < cantidadFlores; i++)
        {
            if (puedoColocarFlor(flores[i], fila, columna))
            {
                colocarFlor(flores[i], fila, columna);
                floresActuales++;
                mochilaFlores(flores, cantidadFlores, siguienteFila, siguienteColumna, floresActuales, floresMaximas);
                floresActuales--;
                sacarFlor(fila, columna);
            }
        }

        // Intentamos la siguiente posición sin colocar ninguna flor
        mochilaFlores(flores, cantidadFlores, siguienteFila, siguienteColumna, floresActuales, floresMaximas);
    }
};