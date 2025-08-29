
struct Arista
{
    int destino;
    int peso;
    Arista *sig;
};

struct salidaDijkstra
{
    int* vengo;
    int* costos;
    salidaDijkstra(int* v, int* c) : vengo(v),costos(c){};
};