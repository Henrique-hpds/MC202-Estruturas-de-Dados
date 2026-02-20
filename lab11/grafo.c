# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include "grafo.h"

p_grafo CriaGrafo(int tamanho, int q_nos_p)
{
    p_grafo grafo = (p_grafo) malloc(sizeof(struct Grafo));
    grafo->tamanho_usado = tamanho;
    grafo->tamanho_total = 50;
    grafo->adjacencias = (p_no *) malloc(50 * sizeof(p_no));

    for (int i = 0; i < grafo->tamanho_total; i++)
        grafo->adjacencias[i] = NULL;

    return grafo;
}

p_no InsereNaLista(p_no lista, int v) 
{
    p_no novo = (p_no) malloc(sizeof(struct No));
    novo->numero = v;
    novo->proximo = lista;
    return novo;
}

void InsereAresta(p_grafo grafo, int u, int v)
{
    // if (aumenta == 1)
    // {
    //     aumenta_lista(grafo);
    // }
    // printf("oi %d %d\n", u, v);
    grafo->adjacencias[u] = InsereNaLista(grafo->adjacencias[u], v);
    grafo->adjacencias[v] = InsereNaLista(grafo->adjacencias[v], u);
}

p_no RemoveDaLista(p_no lista, int v) 
{
    p_no proximo;

    if (lista == NULL)
        return NULL;
    else if (lista->numero == v) {
        proximo = lista->proximo;
        free(lista);
        return proximo;
    } else {
        lista->proximo = RemoveDaLista(lista->proximo, v);
        return lista;
    }
}

void RemoveAresta(p_grafo grafo, int u, int v)
{
    grafo->adjacencias[u] = RemoveDaLista(grafo->adjacencias[u], v);
    grafo->adjacencias[v] = RemoveDaLista(grafo->adjacencias[v], u);
}

p_fp CriaFilaPrio(int tam) 
{
    p_fp fprio = (p_fp) malloc(sizeof(struct FP));
    fprio->v = (p_item) malloc(tam * sizeof(struct Item));
    fprio->indice = (int *) calloc(tam, sizeof(int));
    fprio->n = 0;
    fprio->tamanho = tam;
    return fprio;
}

void troca(p_fp fprio, int a, int b)
{
    p_item x = &fprio->v[a], y = &fprio->v[b];
    struct Item aux1 = *x;
    *x = *y;
    *y = aux1;

    int aux = fprio->indice[fprio->v[a].vertice];
    fprio->indice[fprio->v[a].vertice] = fprio->indice[fprio->v[b].vertice];
    fprio->indice[fprio->v[b].vertice] = aux;
}

void desce_no_heap(p_fp fprio, int k)
{
    int maior_filho;
    if (F_ESQ(k) < fprio->n)
    {
        maior_filho = F_ESQ(k);
        if (F_DIR(k) < fprio->n && fprio->v[F_ESQ(k)].prioridade > fprio->v[F_DIR(k)].prioridade)
            maior_filho = F_DIR(k);
        
        if (fprio->v[k].prioridade > fprio->v[maior_filho].prioridade)
        {
            troca(fprio, k, maior_filho);
            desce_no_heap(fprio, maior_filho);
        }   
    }   
}

void sobe_no_heap(p_fp fprio, int k) {
    if (k > 0 && fprio->v[PAI(k)].prioridade >= fprio->v[k].prioridade) 
    {
        troca(fprio, k, PAI(k));
        sobe_no_heap(fprio, PAI(k));
    }
}

void insere(p_fp fprio, int vertice, int prioridade)
{
    fprio->v[fprio->n].prioridade = prioridade;
    fprio->v[fprio->n].vertice = vertice;
    fprio->indice[vertice] = fprio->n;
    fprio->n++;
    sobe_no_heap(fprio, fprio->n - 1);
}

int ExtraiMinimo(p_fp fprio) // tem um erro aqui
{
    int min = fprio->v[0].vertice;
    troca(fprio, 0, fprio->n - 1);
    fprio->n--;
    desce_no_heap(fprio, 0);
    return min;
}


void DiminuiPrioridade(p_fp fprio, int k, int valor)
{
    if (fprio->v[fprio->indice[k]].prioridade > valor)
    {
        fprio->v[fprio->indice[k]].prioridade = valor;
        sobe_no_heap(fprio, fprio->indice[k]);
    } else {
        fprio->v[fprio->indice[k]].prioridade = valor;
        desce_no_heap(fprio, fprio->indice[k]);
    }
}

int prioridade(p_fp fprio, int k)
{
    return fprio->v[fprio->indice[k]].prioridade;
}

void DestroiHeap(p_fp fprio)
{
    free(fprio->v);
    free(fprio->indice);
    free(fprio);
}

int * dijkstra(p_grafo grafo, int s) 
{
    int v, *pai = (int *) malloc(grafo->tamanho_usado * sizeof(int));
    p_no t;
    p_fp fprio = CriaFilaPrio(grafo->tamanho_usado);
    

    for (v = 0; v < grafo->tamanho_usado; v++)
    {
        pai[v] = -1;
        insere(fprio, v, INT_MAX);
    }
    pai[s] = s;
    DiminuiPrioridade(fprio, s, 0);
    while (fprio->n != 0)
    {
        v = ExtraiMinimo(fprio);
        if (prioridade(fprio, v) != INT_MAX)
        {
            for (t = grafo->adjacencias[v]; t != NULL; t = t->proximo){

                if (prioridade(fprio, v) + 1 < prioridade(fprio, t->numero))
                {
                    DiminuiPrioridade(fprio,t->numero,prioridade(fprio,v) + 1);
                    pai[t->numero] = v;
                }
            }
        }
    }



    DestroiHeap(fprio);

    return pai;
}

void LiberaLista(p_no lista) 
{
    if (lista != NULL) 
    {
        LiberaLista(lista->proximo);
        free(lista);
    }
}


void DestroiGrafo(p_grafo grafo)
{
    for (int i = 0; i < grafo->tamanho_total; i++)
        LiberaLista(grafo->adjacencias[i]);

    free(grafo->adjacencias);
    free(grafo);
}