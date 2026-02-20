typedef struct Processo * p_processo;
typedef struct HashTable * p_hashtable;

struct Processo{
    // id ou tempo == 0: dummy
    int id;
    char * nome;
    int tempo;
};

struct HashTable{
    p_processo vetor;
    int tam;
};

p_hashtable CriaHashTable(int tam);

void inserir(p_hashtable hashtable, int id, char * nome, int tempo);

void remover(p_hashtable hashtable, int id);

void ConsultarNome(p_hashtable hashtable, int id);

void ConsultarTempo(p_hashtable hashtable, int id, int * tempo);

void DestroiHashTable(p_hashtable hashtable);
