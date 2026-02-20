# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include "pilha.h"

p_pilha cria_pilha()
{
    p_pilha pilha = (p_pilha) malloc(sizeof(struct Pilha));
    p_s_pilha novo = (p_s_pilha) malloc(sizeof(struct segm_pilha));

    novo->string = (char *) malloc(50 * sizeof(char));
    novo->down = NULL;
    novo->tam_total = 50;
    novo->tam_usado = 0;

    pilha->top = novo;

    return pilha;
}

void aumenta_pilha(p_pilha pilha)
{
    p_s_pilha novo = (p_s_pilha) malloc(sizeof(struct segm_pilha)), aux;

    novo->string = (char *) calloc(50, sizeof(char));
    novo->tam_total = 50;
    novo->tam_usado = 0;

    aux = pilha->top;
    pilha->top = novo;
    novo->down = aux;
}

void empilhar(p_pilha pilha, char * string)
{
    p_s_pilha atual = pilha->top;

    int tam_string = strlen(string);

    for (int i = 0; i < tam_string; i++)
    {
        atual->string[atual->tam_usado++] = string[i];

        if (atual->tam_usado == atual->tam_total)
        {
            aumenta_pilha(pilha);
            atual = pilha->top;
        }
    }

}

void desempilhar(p_pilha pilha, int remover)
{   
    for (int i = remover; i >= 0; i--)
    {
        pilha->top->string[pilha->top->tam_usado--] = '\0';
        
        if (pilha->top->tam_usado == 0)
        {
            p_s_pilha aux = pilha->top->down;
            free(pilha->top);
            pilha->top = aux;
        }
    }

    pilha->top->tam_usado++;
}

// void free_pilha(p_pilha pilha)
// {
//     for (p_s_pilha atual = pilha->top; atual != NULL; atual = atual->down)
//     {
//         free(atual->string);
//         free(atual);
//     }

//     free(pilha);
// }

void free_recursivo(p_s_pilha atual)
{
    if (atual == NULL)
        return;

    free_recursivo(atual->down);
    free(atual);
}

void free_pilha(p_pilha pilha)
{
    p_s_pilha atual = pilha->top;

    free_recursivo(atual);
}



void printa_recursivo(p_s_pilha atual)
{
    if (atual == NULL)
        return;

    printa_recursivo(atual->down);

    for (int i = 0; i < atual->tam_usado; i++)
    {
        printf("%c", atual->string[i]);
    }
    
}

void printa_pilha(p_pilha pilha)
{
    printf("PILHA ATUAL: ");

    p_s_pilha atual = pilha->top;

    printa_recursivo(atual);

    printf("\n");

}


