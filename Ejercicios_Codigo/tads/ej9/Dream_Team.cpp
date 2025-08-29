#include <iostream>
#include <string>
using namespace std;

int max(int a, int b)
{
    return (a > b) ? a : b;
}
class Team
{
public:
    int cantidadJugadores;
    int presupuesto;
    int cantidadExtranjeros;
    int ****tab; // Tabla para la programación dinámica

    int *salarios;
    int *extranjeros;
    int *valoracion;

    Team(int J, int P, int E)
    {
        cantidadJugadores = J;
        presupuesto = P;
        cantidadExtranjeros = E;

        tab = new int ***[cantidadJugadores + 1];
        for (int j = 0; j <= cantidadJugadores; j++)
        {
            tab[j] = new int **[presupuesto + 1];
            for (int p = 0; p <= presupuesto; p++)
            {
                tab[j][p] = new int *[cantidadExtranjeros + 1];
                for (int e = 0; e <= cantidadExtranjeros; e++)
                {
                    tab[j][p][e] = new int[12]; // 11 + 1 
                    for (int i = 0; i < 12; i++)
                    {
                        tab[j][p][e][i] = 0; 
                    }
                }
            }
        }
    }

    ~Team()
    {
        // Liberar memoria de la tabla
        for (int j = 0; j <= cantidadJugadores; j++)
        {
            for (int p = 0; p <= presupuesto; p++)
            {
                for (int e = 0; e <= cantidadExtranjeros; e++)
                {
                    delete[] tab[j][p][e];
                }
                delete[] tab[j][p];
            }
            delete[] tab[j];
        }
        delete[] tab;

        delete[] salarios;
        delete[] extranjeros;
        delete[] valoracion;
    }

    void inicializarTeam(int *sal, int *ext, int *val)
    {
        salarios = sal;
        extranjeros = ext;
        valoracion = val;
    }

    int ejercicio9()
    {

        for (int jugadorActual = 1; jugadorActual <= cantidadJugadores; jugadorActual++)
        {
            int valJugadorActual = valoracion[jugadorActual - 1];
            int salJugadorActual = salarios[jugadorActual - 1];
            int extranjeroJugadorActual = extranjeros[jugadorActual - 1];

            for (int presupuestoActual = 0; presupuestoActual <= presupuesto; presupuestoActual++)
            {
                for (int extranjeroActual = 0; extranjeroActual <= cantidadExtranjeros; extranjeroActual++)
                {
                    for (int i = 0; i <= 11; i++)
                    {
                        if (salJugadorActual <= presupuestoActual && extranjeroJugadorActual <= extranjeroActual && i > 0)
                        {
                            int presupuestoRestante = presupuestoActual - salJugadorActual;
                            int extranjerosRestantes = extranjeroActual - extranjeroJugadorActual;

                            // maximo entre no incluir o incluir el jugador actual
                            tab[jugadorActual][presupuestoActual][extranjeroActual][i] =
                                max(
                                    tab[jugadorActual - 1][presupuestoActual][extranjeroActual][i],
                                    tab[jugadorActual - 1][presupuestoRestante][extranjerosRestantes][i - 1] + valJugadorActual);
                        }
                        else
                        {
                            // mantener el valor de no incluir el jugador actual
                            tab[jugadorActual][presupuestoActual][extranjeroActual][i] =
                                tab[jugadorActual - 1][presupuestoActual][extranjeroActual][i];
                        }
                    }
                }
            }
        }
        //promedio

        return tab[cantidadJugadores][presupuesto][cantidadExtranjeros][11] / 11;
    }
};

