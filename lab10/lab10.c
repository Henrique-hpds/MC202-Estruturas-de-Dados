# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include "hash.h"

int main()
{
    int tam;
    scanf("%d", &tam);

    p_hashtable hashtable = CriaHashTable(tam);

    char operacao, nome[50];
    int id, tempo;

    for (int i = 0; i < tam; i++)
    {
        scanf(" %c", &operacao);

        switch (operacao)
        {
        case 'I':
            scanf(" %d %s %d", &id, nome, &tempo);
            inserir(hashtable, id, nome, tempo);
            printf("PROCESSO %d INSERIDO!\n", id);
            break;
        
        case 'R':
            scanf("%d", &id);
            remover(hashtable, id);
            printf("PROCESSO %d REMOVIDO!\n", id);
            break;

        case 'C':
            scanf("%d", &id);
            ConsultarNome(hashtable, id);
            break;

        case 'T':
            scanf("%d", &id);
            ConsultarTempo(hashtable, id, &tempo);
            printf("TEMPO DO PROCESSO %d: %d DIAS.\n", id, tempo);
            break;
        }

        nome[0] = '\0';

    }
    
    printf("FINALIZADO!\n");
    DestroiHashTable(hashtable);

    return 0;
}