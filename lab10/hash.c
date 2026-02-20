# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <stdbool.h>
# include "hash.h"

p_hashtable CriaHashTable(int tam)
{
    p_hashtable hashtable = (p_hashtable) malloc(sizeof(struct HashTable));
    hashtable->vetor = (p_processo) calloc(tam, sizeof(struct Processo));
    hashtable->tam = tam;
    return hashtable;
}

int hash(int chave)
{
    int n = 0;
    char StrChave[11]; // não existe inteiro com mais de 10 dígitos no int
    sprintf(StrChave, "%d", chave);

    int tam = strlen(StrChave);

    for (int i = 0; i < tam; i++)
        n = (256 * n + StrChave[i]) % tam;

    return n;
}

int busca_normal(p_hashtable hashtable, int id)
{
    int atual = hash(id), cont = 0;
    while (true)
    {
        if (hashtable->vetor[atual].id == 0 || hashtable->vetor[atual].id == id)
            return atual;

        if(atual == hashtable->tam)
            atual = 0;
        
        else if(cont == hashtable->tam) 
            return -1;

        atual = (atual + 1) % hashtable->tam;
        cont++;
    }
}

int busca_consulta(p_hashtable hashtable, int id)
{
    int atual = hash(id), cont = 0;
    while (true)
    {
        if (hashtable->vetor[atual].id == id)
        {
            // printf("$$$busca$$$: %d %s\n", atual, hashtable->vetor[atual].nome);
            return atual;
        }
        if(atual == hashtable->tam)
            atual = 0;
        
        else if(cont == hashtable->tam) 
            return -1;

        atual = (atual + 1)%hashtable->tam;
        cont++;
    }
}

void inserir(p_hashtable hashtable, int id, char * nome, int tempo)
{
    int indice = busca_normal(hashtable, id);

    hashtable->vetor[indice].nome = (char *) calloc(50, sizeof(char));

    hashtable->vetor[indice].id = id;
    hashtable->vetor[indice].tempo = tempo;
    strcpy(hashtable->vetor[indice].nome, nome);
}

void remover(p_hashtable hashtable, int id)
{
    int indice = busca_normal(hashtable, id);
    hashtable->vetor[indice].id = 0;
    hashtable->vetor[indice].tempo = 0;
    free(hashtable->vetor[indice].nome);
    hashtable->vetor[indice].nome = NULL;
}

void ConsultarNome(p_hashtable hashtable, int id)
{
    int indice = busca_consulta(hashtable, id);

    if(indice < 0 || hashtable->vetor[indice].nome == NULL) 
        printf("PROCESSO %d NAO ENCONTRADO!\n", id);
    else printf("PROCESSO %d: %s\n", id, hashtable->vetor[indice].nome);
}

void ConsultarTempo(p_hashtable hashtable, int id, int * tempo)
{
    int indice = busca_consulta(hashtable, id);
    *tempo = hashtable->vetor[indice].tempo;
}

void DestroiHashTable(p_hashtable hashtable)
{   
    for (int i = 0; i < hashtable->tam; i++)
    {
        if (hashtable->vetor[i].id != 0)
            free(hashtable->vetor[i].nome);

    }
    free(hashtable->vetor);
    free(hashtable);
}