# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include "grafo.h"

void int_append(int * vetor, int k)
{
    int i;
    for (i = 0; vetor[i] != -1; i++);

    vetor[i] = k;
    vetor[i + 1] = -1;
}

void troca_int(int * a, int * b)
{
    int * aux = a;
    a = b;
    b = aux;
}

void sort(int * vetor)
{
    for (int i = 1; vetor[i] != -1; i++)
        for (int j = i; j > 0; j--)
            if (vetor[j] < vetor[j-1])
                troca_int(&vetor[j], &vetor[j-1]);
}

int main()
{
    int q_nos_c, q_nos_p, n_arestas, origem, destino, n_operacoes;
    scanf("%d %d", &q_nos_c, &q_nos_p);
    scanf("%d", &n_arestas);

    p_grafo grafo = CriaGrafo(q_nos_c + q_nos_p, q_nos_p);

    for (int i = 0; i < n_arestas; i++)
    {
        scanf("%d %d", &origem, &destino);
        InsereAresta(grafo, origem, destino);
    }
    
    printf("GRAFO AMZ CONSTRUIDO!\n");

    scanf("%d", &n_operacoes);

    char operacao;
    int num1, num2, num3, *ret_dijk = (int *) calloc(grafo->tamanho_usado, sizeof(int));

    for (int i = 0; i < n_operacoes; i++)
    {
        scanf(" %c %d %d", &operacao, &num1, &num2);
        switch (operacao)
        {
        case 'D':
            scanf(" %d", &num3);
            ret_dijk = dijkstra(grafo, num1);

            int menor_caminho = 0, atual = ret_dijk[num1 - 1];

            while(1)
            {
                menor_caminho++;

                if (atual == num1 || atual < 0)
                    break;

                atual = ret_dijk[atual];   
            }
            
            printf("DISTANCIA %d -> %d = %d\n", num1, num2, menor_caminho);

            // if (num3 > menor_caminho)
            // {
            //     grafo->tamanho_usado++;
            //     InsereAresta(grafo, num2, grafo->tamanho_usado);

            //     for (p_no i = grafo->adjacencias[num2]; i != NULL; i = grafo->adjacencias[num2]->proximo)
            //     {
            //         InsereAresta(grafo, i->numero, grafo->tamanho_usado);
            //     }

            //     printf("%d ADICIONADO E CONECTADO A X Y", grafo->tamanho_usado);
                
            // }

            
            if (num3 < menor_caminho)
            {
                int * saidas = (int *) malloc(100 * sizeof(int));
                saidas[0] = -1;
                
                InsereAresta(grafo, num2, grafo->tamanho_usado);

                int_append(saidas, num2);

                p_no anterior = 0x0;
                    
                for (p_no j = grafo->adjacencias[num2]; j != NULL; j = grafo->adjacencias[num2]->proximo)
                {
                    InsereAresta(grafo, j->numero,grafo->tamanho_usado);
                    int_append(saidas, j->numero);

                    if((j->proximo == 0x0 || j->proximo == NULL) || j == anterior)
                        break;

                    anterior = j;                    
                }
                

                sort(saidas);
                // for (int x = 0; saidas[x] != -1; x++)
                // {
                //     printf("%d ", saidas[x]);
                // }
                
                printf("%d ADICIONADO E CONECTADO A ", grafo->tamanho_usado);

                int l;
                for (l = 0; saidas[l] != -1 ; l++)
                    if (saidas[l] == grafo->tamanho_usado)
                        saidas[l] = -2;

                l--;
                
                int menor = INT_MAX, memoria;
                for (int q = 0; q < l; q++)
                {
                    for (int p = 0; saidas[p] != -1 ; p++)
                    {
                        
                        if (saidas[p] < menor && saidas[p] >= 0)
                        {
                            menor = saidas[p];                        
                            memoria = p;
                        }
                    }

                    saidas[memoria] = -2;
                    if (q == l - 1)
                    {
                        printf("%d", menor);
                        break;
                    }
                    
                    printf("%d ", menor);
                    menor = INT_MAX;
                }
                printf("\n");

                free(saidas);
            }
            
            break;
        
        case 'R':
            RemoveAresta(grafo, num1, num2);
            printf("ARESTA %d -> %d REMOVIDO\n", num1 , num2);
            break;
        }
    }
    
    DestroiGrafo(grafo);
    return 0;
}