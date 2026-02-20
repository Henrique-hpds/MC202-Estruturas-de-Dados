# include <stdio.h>
# include <stdlib.h>
# include "heap.h"

int main()
{
    int tam, n_operacoes;
    scanf("%d", &tam);

    p_heap heap = cria_heap(tam);

    scanf("%d", &n_operacoes);

    char operacao;
    int entrada1, entrada2;

    int * removidos;

    for (int i = 0; i < n_operacoes; i++)
    {
        scanf(" %c %d",&operacao, &entrada1);
        
        switch (operacao)
        {
        case 'R':
            removidos = (int *) malloc(entrada1 * sizeof(int));
            remocao(heap, entrada1, removidos);
            
            int j;

            printf("PROCESSOS REMOVIDOS: ");
            for (j = 0; j < entrada1 - 1; j++)
                printf("%d ", removidos[j]);
            printf("%d\n", removidos[j]);


            free(removidos);
            
            break;
        
        case 'M':
            scanf("%d", &entrada2);
            modifica_prioridade(heap, entrada1, entrada2);
            break;
        }
        
    }
    
    free_heap(heap);

    printf("FINALIZADO!\n");

    return 0;
}