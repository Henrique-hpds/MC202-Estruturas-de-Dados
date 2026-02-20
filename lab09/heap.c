# include <stdio.h>
# include <stdlib.h>
# include "heap.h"

void troca(Processo * a, Processo *b) 
{
    Processo t = *a;
    *a = *b;
    *b = t;
}

void sobe_no_heap(p_heap heap, int k)
{
    if (k > 0)
        if (heap->processos[PAI(k)].prioridade > heap->processos[k].prioridade || (heap->processos[PAI(k)].prioridade == heap->processos[k].prioridade && heap->processos[PAI(k)].id < heap->processos[k].id))
        {
            troca(&heap->processos[k], &heap->processos[PAI(k)]);
            sobe_no_heap(heap, PAI(k));
        }
}

void desce_no_heap(p_heap heap, int k)
{
    int menor_filho;
    
    if (F_ESQ(k) < heap->tam_usado) 
    {
        menor_filho = F_ESQ(k);
        
        if (F_DIR(k) < heap->tam_usado)
        {
            if (heap->processos[F_ESQ(k)].prioridade > heap->processos[F_DIR(k)].prioridade)
                menor_filho = F_DIR(k);
                
            if(heap->processos[F_ESQ(k)].prioridade == heap->processos[F_DIR(k)].prioridade && heap->processos[F_ESQ(k)].id < heap->processos[F_DIR(k)].id)
                menor_filho = F_DIR(k);
        }
        
        if (heap->processos[k].prioridade > heap->processos[menor_filho].prioridade || (heap->processos[k].prioridade == heap->processos[menor_filho].prioridade && heap->processos[k].id < heap->processos[menor_filho].id))
        {
            troca(&heap->processos[k], &heap->processos[menor_filho]);
            desce_no_heap(heap, menor_filho);
        }
    }
}

p_heap cria_heap(int tam_vet)
{
    p_heap heap = (p_heap) malloc(sizeof(struct Heap));
    heap->processos = (Processo *) malloc(tam_vet * sizeof(Processo));
    heap->tam_total = tam_vet;
    heap->tam_usado = 0;

    for (int i = 0; i < tam_vet; i++)
    {
        scanf("%d %d", &heap->processos[i].id, &heap->processos[i].prioridade);
        sobe_no_heap(heap, heap->tam_usado);
        heap->tam_usado++;
    }

    return heap;
}

void remocao(p_heap heap, int n_remocoes, int * removidos)
/* remove o item de menor prioridade da heap 'n_remocoes' vezes, salvando o id em 'removidos'*/
{
    int cont = 0;

    for (int i = 0; i < n_remocoes; i++)
    {
        removidos[cont] = heap->processos[0].id;
        cont++;

        troca(&heap->processos[0], &heap->processos[heap->tam_usado - 1]);
        heap->tam_usado--;
        
        desce_no_heap(heap, 0);
    }   
}

void modifica_prioridade(p_heap heap, int n_processo, int nova_prioridade)
/* muda a prioridade do processo 'n_processo' para 'nova_prioridade*/
{
    int prioridade_atual, i;

    for (i = 0; ; i++)
        if (heap->processos[i].id == n_processo)
        {
            prioridade_atual = heap->processos[i].prioridade;
            break;
        }

    if (prioridade_atual > nova_prioridade)
    {
        heap->processos[i].prioridade = nova_prioridade;
        sobe_no_heap(heap, i);
    } else {
        heap->processos[i].prioridade = nova_prioridade;
        desce_no_heap(heap, i);
    }
}

void free_heap(p_heap heap)
{
    free(heap->processos);
    free(heap);
}