typedef struct no_mapa * p_no_mapa;
typedef struct Mapa * p_mapa;
typedef struct no_visita * p_no_visita;
typedef struct Visita * p_visita;

struct no_mapa
{
    char * nome_cidade;
    int q_visitas;
    p_no_mapa esq, dir, pai;
};

struct Mapa
{
    p_no_mapa raiz;
};

struct no_visita
{
    int data, pista;
    char * nome_cidade;
    p_no_visita esq, dir, pai;
};

struct Visita
{
    p_no_visita raiz;
};

p_mapa CriaMapa();

p_visita CriaVisita();

void InsereMapa(p_mapa mapa, char * NomeCidade);

void InsereVisita(p_visita visita, int data, char * NomeCidade, int pista);

void FreeMapa(p_mapa mapa);

void FreeVisita(p_visita visita);