# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include "fila.h"

p_fila cria_fila()
{
    p_fila fila = (p_fila) malloc(sizeof(struct Fila));
    fila->tam_total = 500;
    fila->tam_ocupado = 0;
    fila->vetor = (char *) malloc(500 * sizeof(char));
    fila->inicio = 0;
    fila->fim = 0;

    return fila;
}

void free_fila(p_fila fila)
{
    free(fila->vetor);
    free(fila);
}

void enfileirar(p_fila fila, char* string)
{
    int tam_string = strlen(string), i = 0;

    for (; i < tam_string; i++)
    {
        fila->vetor[fila->fim] = string[i];
        fila->fim = (fila->fim + 1) % fila->tam_total;
        fila->tam_ocupado++;    
    }   
}

void desenfileirar(p_fila fila, int retirar, char * retorno)
/* retorna a string desenfileirada*/
{
    int i;

    for (i = 0; i < retirar; i++)
    {
        retorno[i] = fila->vetor[fila->inicio];
        fila->inicio = (fila->inicio + 1) % fila->tam_total;
        fila->tam_ocupado--;
    }

    retorno[i] = '\0';
}

void printa_fila(p_fila fila)
{
    printf("FILA ATUAL: ");

    int atual = fila->inicio;

    for (int i = 0; i < fila->tam_ocupado; i++)
    {
        printf("%c", fila->vetor[atual]);

        atual = (atual + 1) % fila->tam_total;
    }

    printf("\n");
}