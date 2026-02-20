# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include <string.h>
# include <time.h>
# include "mapa.h"

p_mapa CriaMapa()
{
    p_mapa mapa = (p_mapa) malloc(sizeof(struct Mapa));
    p_no_mapa novo = (p_no_mapa) malloc(sizeof(struct no_mapa));
    
    novo->dir = NULL;
    novo->esq = NULL;
    novo->pai = NULL;
    novo->nome_cidade = (char *) calloc(50, sizeof(char));
    novo->q_visitas = 0;

    mapa->raiz = novo;

    return mapa;
}

p_visita CriaVisita()
{
    p_visita visita = (p_visita) malloc(sizeof(struct Visita));
    p_no_visita novo = (p_no_visita) malloc(sizeof(struct no_visita));

    novo->data = INT_MIN;
    novo->nome_cidade = (char *) calloc(50, sizeof(char));
    novo->pista = 0;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->pai = NULL;

    visita->raiz = novo;

    return visita;
}

int BuscaMapaRecursivo(p_no_mapa atual, char * NomeCidade)
/* retorna 0 ou 1 pra ver se precisa printar o mapa*/
{
    if(atual == NULL)
        return INT_MIN;

    if (!strcmp(atual->nome_cidade, NomeCidade)) // erro
    {
        atual->q_visitas++;
        return 0;
    }

    BuscaMapaRecursivo(atual->esq, NomeCidade);
    BuscaMapaRecursivo(atual->dir, NomeCidade);


    return 1;
    
}

void InsereMapaRecursivo(p_mapa mapa)
{

}


void InsereMapa(p_mapa mapa, char * NomeCidade)
{
    if(mapa->raiz->pai == NULL)
    {
        strcpy(mapa->raiz->nome_cidade, NomeCidade);
        mapa->raiz->q_visitas++;
        return;
    }

    if (BuscaMapaRecursivo(mapa->raiz, NomeCidade))
    {
        printf("ARVORE: MAPA \nCIDADE: %s \nINSERIDO COM SUCESSO! \n#### \n", NomeCidade);
        p_no_mapa novo = (p_no_mapa) malloc(sizeof(struct no_mapa)), atual = mapa->raiz;
        srand(time(NULL));
        while(atual != NULL){
            switch (rand() % 2)
            {
            case 1:
                /* code */
                break;
            
            default:
                break;
            }
        }
    }

}

void InsereVisita(p_visita visita, int data, char * NomeCidade, int pista)
{
    if (visita->raiz->pai == NULL)
    {
        strcpy(visita->raiz->nome_cidade, NomeCidade);
        visita->raiz->data = data;
        visita->raiz->pista = pista;
        return;
    }
    
}

void FreeMapaRecursivo(p_no_mapa atual)
{
    if(atual == NULL)
        return;

    FreeMapaRecursivo(atual->esq);
    FreeMapaRecursivo(atual->dir);
    free(atual->nome_cidade);
    free(atual);
}

void FreeMapa(p_mapa mapa)
{
    FreeMapaRecursivo(mapa->raiz);
    free(mapa);
}

void FreeVisitaRecursivo(p_no_visita atual)
{
    if(atual == NULL)
        return;
    
    FreeVisitaRecursivo(atual->esq);
    FreeVisitaRecursivo(atual->dir);
    free(atual->nome_cidade);
    free(atual);
}

void FreeVisita(p_visita visita)
{
    FreeVisitaRecursivo(visita->raiz);
    free(visita);
}
