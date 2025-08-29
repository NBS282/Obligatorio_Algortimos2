#include <iostream>
#include <string>
#include "tads/ej9/Dream_Team.cpp"

using namespace std;

int main()
{
    int J = 0;
    cin >> J;
    int *salarios = new int[J]();
    int *extranjeros = new int[J]();
    int *valoracion = new int[J]();

    for (int i = 0; i < J; i++)
    {
        // Jugador *jugador = new Jugador(J);

        int val = 0;
        int input_val = 0;
        for (int j = 0; j < 6; j++)
        {
            cin >> input_val;
            val += input_val;
        }
        

        val = val / 6;

        string fisicoS = "";
        cin >> fisicoS;
        if (fisicoS == "Lesionado")
        {
            val = 0;
        }
        else if (fisicoS == "Mala")
        {
            val -= 5;
        }
        else if (fisicoS == "Normal")
        {
            val += 0;
        }
        else // fisicoS == "Buena"
        {
            val += 5;
        }

        if (val < 0) val = 0;
        if (val > 99) val = 99;
        
        int salario = 0;
        cin >> salario;
        salarios[i] = salario;

        int esExtranjero = 0;
        string esExtranjeroS = "";
        cin >> esExtranjeroS;
        if (esExtranjeroS == "Si")
        {
            esExtranjero = 1;
        }
        else // sExtranjeroS == "No"
        {
            esExtranjero = 0;
        }

        extranjeros[i] = esExtranjero;

        string confianzaS = "";
        cin >> confianzaS;
        if (confianzaS == "Alta")
        {
            val += 5;
        }
        else if (confianzaS == "Regular")
        {
            val += 0;
        }
        else // confianzaS == "Baja"
        {
            val -= 5;
        }

        valoracion[i] = val;
    }

    int P = 0;
    cin >> P;
    int E = 0;
    cin >> E;

    Team *team = new Team(J, P, E);
    team->inicializarTeam(salarios, extranjeros, valoracion);

    cout << team->ejercicio9() << endl;
}