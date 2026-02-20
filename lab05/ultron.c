# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include "ultron.h"

void dobra_linha(p_matriz matriz)
{
    
    matriz->valor = (int **) realloc (matriz->valor, 2 * matriz->linhas * sizeof(int *));
    
    for (int i = matriz->linhas; i < 2 * matriz->linhas; i++)
        matriz->valor[i] = (int *) calloc (matriz->colunas, sizeof(int));

    matriz->max_linhas *= 2;
}

void dobra_coluna(p_matriz matriz)
{
    for (int i = 0; i < matriz->linhas; i++)
        matriz->valor[i] = (int *) realloc (matriz->valor[i], 2 * matriz->colunas * sizeof(int));

    matriz->max_colunas *= 2;
}

void metade_linha(p_matriz matriz)
{
    matriz->valor = (int **) realloc (matriz->valor, 0.5 * matriz->linhas * sizeof(int *));
    matriz->max_linhas /= 2;
}

void metade_coluna(p_matriz matriz)
{
    for (int i = 0; i < matriz->linhas; i++)
        matriz->valor[i] = (int *) realloc (matriz->valor[i], 0.5 * sizeof(int));
    
    matriz->max_colunas /= 2;
}

void verifica_tamanho(p_matriz matriz)
/* verifica os limites da matriz a cada operação */
{
    if (matriz->linhas == matriz->max_linhas)
        dobra_linha(matriz);
    else if (matriz->linhas == matriz->max_linhas/4)
        metade_linha(matriz);

    if (matriz->colunas == matriz->max_colunas)
        dobra_coluna(matriz);
    else if (matriz->colunas == matriz->max_colunas/4)
        metade_coluna(matriz);

}

void int_cpy(int *origem, int *destino, int n)
{
    for (int i = 0; i < n ; i++)
        destino[i] = origem[i];
}

p_matriz le_matriz(int linhas, int colunas)
/* cria uma matriz linhas x colunas lendo a entrada do usuário*/
{
    p_matriz matriz = (p_matriz) malloc(sizeof(p_matriz));
    matriz->valor = (int **) calloc(linhas, sizeof(int *));

    for (int i = 0; i < linhas; i++)
        matriz->valor[i] = (int *) calloc(colunas, sizeof(int));
    
    for (int i = 0; i < linhas; i++)
        for (int j = 0; j < colunas; j++)
            scanf("%d", &matriz->valor[i][j]);
        
    matriz->max_linhas = matriz->linhas = linhas;
    matriz->max_colunas = matriz->colunas = colunas;
    
    return matriz;
}

void printa_matriz(p_matriz matriz)
{
    for (int i = 0; i < matriz->linhas; i++)
    {
        for (int j = 0; j < matriz->colunas; j++)
            printf("%d ", matriz->valor[i][j]);
        printf("\n");
    }
}

void free_matriz(p_matriz matriz)
{
    for (int i = 0; i < matriz->linhas; i++)
        free(matriz->valor[i]);
    free(matriz->valor);
}

void poe_linha(p_matriz matriz)
{
    for (int j = 0; j < matriz->colunas; j++)
        scanf("%d", &matriz->valor[matriz->linhas][j]);
    
    matriz->linhas++;
}

void poe_coluna(p_matriz matriz)
{
    int inserir, memoria;
    bool entrou;
    
    for (int i = 0; i < matriz->linhas; i++) // para cada linha
    {
        scanf("%d", &inserir);

        entrou = false;

        for (int j = 0; j < matriz->colunas; j++) // varre a linha
        {
            if (inserir < matriz->valor[i][j])
            {
                for (int k = j; k < matriz->colunas + 1; k++)
                {
                    memoria = matriz->valor[i][k];
                    matriz->valor[i][k] = inserir;
                    inserir = memoria;
                }
                
                entrou = true;
                break;
            }
        }
        
        if (! entrou)
            matriz->valor[i][matriz->colunas] = inserir;
    }
    
    matriz->colunas++;
}

void tira_linha(p_matriz matriz)
{
    int tirar , memoria, ultimo = 0;
    scanf("%d", &tirar);

    for (int j = 0; j < matriz->colunas ; j++) // pega cada coluna
        for (int i = matriz-> linhas - 1; i >= tirar ; i--) // do fim da coluna até onde tem q tirar
        {
            memoria = matriz->valor[i][j];
            matriz->valor[i][j] = ultimo;
            ultimo = memoria;
        }
    
    matriz->linhas--;
}

void tira_coluna(p_matriz matriz)
{
    int tirar, memoria, ultimo = 0;
    scanf("%d", &tirar);

    for (int i = 0; i < matriz->linhas; i++) // pega cada linha
        for (int j = matriz->colunas - 1; j >= tirar ; j--) // do fim da linha até onde tem q tirar
        {
            memoria = matriz->valor[i][j];
            matriz->valor[i][j] = ultimo;
            ultimo = memoria;
        }

    
    matriz->colunas--;
}