# include <string.h>
# include <stdio.h>
# include <stdlib.h>
# include "fila.h"
# include "pilha.h"

# define MAX 500

void copia_string(char * origem, int tam, char * destino)
{
    int i;

    for (i = 0; i < tam; i++)
        destino[i] = origem[i];

    destino[i] = '\0';
}

int main()
{
    p_fila fila = cria_fila();
    p_pilha pilha = cria_pilha();

    char entrada[MAX], comando[6], * retorno;

    while(1)
    {
        fgets(entrada, MAX, stdin);      
        
        int i = 0;

        for (; entrada[i] != '\0'; i++);
        
            // if (entrada[i] =='\n')
            //     entrada[i] = '\0';
        
        entrada[i - 1] = '\0';
        
        // entrada[strlen(entrada) - 1] = '\0'; // tira o \n, supostamente, to chutando o número dps do menos

        // printf("entrada:#%s#\n", entrada);
        
        if((!strcmp(entrada, "EXIT") || !strcmp(entrada, "EX")) || (!strcmp(entrada, "E") || !strcmp(entrada, "EXI")))
            break;

        copia_string(entrada, 4, comando);     

        if(!strcmp(comando, "EXEC"))
        {
            char * str_num = (char *) calloc(5, sizeof(char));

            for (i = 5; entrada[i] != '\0'; i++)
                str_num[i - 5] = entrada[i];

            str_num[i - 5] = '\0';

            int num = atoi(str_num);
            free(str_num);
             
            retorno = (char *) calloc(num, sizeof(char));

            desenfileirar(fila, num, retorno);
            empilhar(pilha, retorno);

            free(retorno);

            printa_fila(fila);
            printa_pilha(pilha);
            printf("####\n");
            continue;    
        }

        if(!strcmp(comando, "DEL "))
        {
            char * str_num = (char *) malloc(5 * sizeof(char));

            for (int i = 4; entrada[i] != '\0'; i++)
                str_num[i - 4] = entrada[i];

            str_num[i - 4] = '\0';

            int num = atoi(str_num);
            
            free(str_num);
            
            desempilhar(pilha, num);

            printa_fila(fila);
            printa_pilha(pilha);
            printf("####\n");
            continue;
        }

        enfileirar(fila, entrada);

        printa_fila(fila);
        printa_pilha(pilha);
        printf("####\n");
    }

    free_fila(fila);
    free_pilha(pilha);
    return 0;
}