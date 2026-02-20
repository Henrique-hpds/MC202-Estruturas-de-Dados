# include <stdio.h>
# include <stdlib.h>
# include "cobra.h"

p_mapa inicializa_mapa(int m, int n, int x_fruta, int y_fruta)
{
    p_mapa mapa = (p_mapa) malloc(sizeof(struct Mapa));

    mapa->matriz = (char **) malloc(m * sizeof(char *));

    for (int i = 0; i < m; i++)
        mapa->matriz[i] = (char *) malloc(n * sizeof(char));
         
    mapa->linhas = m;
    mapa->colunas = n;
    mapa->x_fruta = x_fruta;
    mapa->y_fruta = y_fruta;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            mapa->matriz[i][j] = '_';

    mapa->matriz[mapa->x_fruta][mapa->y_fruta] = '*';

    return mapa;
}

Cobra * inicializa_cobra(int xi_cobra, int yi_cobra)
{
    Cobra * cobra = (Cobra *) malloc(sizeof(Cobra));
    p_s_cobra novo = (p_s_cobra) malloc(sizeof(struct segm_cobra));
    
    cobra->inicio = novo;
    cobra->fim = novo;
    cobra->tamanho = 1;
    
    novo->ant = NULL;
    novo->prox = NULL;
    novo->x = xi_cobra;
    novo->y = yi_cobra;
    
    return cobra;
}

void aumenta_cobra(Cobra * cobra, int x_fim_antigo, int y_fim_antigo)
/* aumenta a cobra pelo rabo */
{
    p_s_cobra novo = (p_s_cobra) malloc(sizeof(struct segm_cobra)), antigo;
    antigo = cobra->fim;
    cobra->fim = novo;
    antigo->prox = novo;
    novo->ant = antigo;
    novo->prox = NULL;

    novo->x = x_fim_antigo;
    novo->y = y_fim_antigo;
    cobra->tamanho++;
}

void move_cobra(Cobra * cobra, char movimento, p_mapa mapa, char * vida, char ** matriz_aux)
{   
    int x_fim_antigo, y_fim_antigo;
        
    if (cobra->tamanho > 1) // último vira o primeiro
    {       
        p_s_cobra memoria_primeiro = cobra->inicio;

        x_fim_antigo = cobra->fim->x;
        y_fim_antigo = cobra->fim->y;
        
        cobra->inicio->ant = cobra->fim;
        cobra->fim->prox = cobra->inicio;
        cobra->inicio = cobra->fim;
        cobra->fim = cobra->fim->ant;
        cobra->fim->prox = NULL;
        cobra->inicio->ant = NULL;
        
        switch (movimento) // muda a coordenada do novo primeiro
        {        

        case 'w':
            cobra->inicio->x = memoria_primeiro->x - 1;
            cobra->inicio->y = memoria_primeiro->y;
            break;
        case 'a':
            cobra->inicio->x = memoria_primeiro->x;
            cobra->inicio->y = memoria_primeiro->y - 1;
            break;
        case 's':
            cobra->inicio->x = memoria_primeiro->x + 1;
            cobra->inicio->y = memoria_primeiro->y;
            break;
        case 'd':
            cobra->inicio->x = memoria_primeiro->x;
            cobra->inicio->y = memoria_primeiro->y + 1;
            break;
        }

        if (cobra->inicio->x == x_fim_antigo && cobra->inicio->y == y_fim_antigo)
        {
            *vida = 'l';
            for (int i = 0; i < mapa->linhas; i++)
            {
                for (int j = 0; j < mapa->colunas; j++)
                    printf("%c ", matriz_aux[i][j]);
                
                printf("\n");
            }

            printf("\n");
            return ;
        }

    

    } else { // tamanho == 1
        
        x_fim_antigo = cobra->inicio->x;
        y_fim_antigo = cobra->inicio->y;
        
        switch (movimento){
        case 'w':
            cobra->inicio->x--;
            break;
        case 'a':
            cobra->inicio->y--;
            break;
        case 's':
            cobra->inicio->x++;
            break;
        case 'd':
            cobra->inicio->y++;
            break;
        }
    }

    // faz o inicio dar tp
    if (cobra->inicio->y < 0 )
        cobra->inicio->y = mapa->colunas - 1;
    else if (cobra->inicio->y >= mapa->colunas)
        cobra->inicio->y = 0;
    else if (cobra->inicio->x < 0)
        cobra->inicio->x = mapa->linhas - 1;
    else if (cobra->inicio->x >= mapa->linhas)
        cobra->inicio->x = 0;



    if (cobra->inicio->x == mapa->x_fruta && cobra->inicio->y == mapa->y_fruta)
    {
        
        aumenta_cobra(cobra, x_fim_antigo, y_fim_antigo);
    
        if (cobra->tamanho != mapa->linhas * mapa->colunas)
        {
            int x_fruta, y_fruta;
            char * lixo = (char *) calloc(10, sizeof(char));
            
            scanf("%s %d %d",lixo, &x_fruta, &y_fruta);

            printa_mapa(mapa, cobra, matriz_aux);            

            mapa->x_fruta = x_fruta;
            mapa->y_fruta = y_fruta;
            mapa->matriz[mapa->x_fruta][mapa->y_fruta] = '*';        

            free(lixo);
        }
    }
}

void free_mapa(p_mapa mapa)
{
    for (int i = 0; i < mapa->linhas; i++)
        free(mapa->matriz[i]);
    free(mapa->matriz);
    free(mapa);
}

void free_cobra(Cobra * cobra)
{
    p_s_cobra atual = cobra->fim, aux;

    while(atual != NULL)
    {
        aux = atual->ant;
        free(atual);
        atual = aux;
    }

    free(cobra);
}

char estado_jogo(Cobra * cobra, p_mapa mapa)
{
    int n_hash = 0;
    
    for (int i = 0; i < mapa->linhas; i++) // printa o mapa
        for (int j = 0; j < mapa->colunas ; j++)
            if(mapa->matriz[i][j] == '#')
                n_hash++;

    if(n_hash != cobra->tamanho) // win, lose , none
        return 'l';
    if(n_hash == mapa->linhas * mapa->colunas)
        return 'w';
    return 'n';
}

char printa_mapa(p_mapa mapa, Cobra * cobra, char ** matriz_aux)
/* printa o mapa com a cobra dentro e ve se o jogo acabou */
{
    for (p_s_cobra atual = cobra->inicio; atual != NULL; atual = atual->prox) // põe a cobra no mapa
        mapa->matriz[atual->x][atual->y] = '#';

    char vida = estado_jogo(cobra, mapa);

    if(vida == 'l')
    {
        for (int i = 0; i < mapa->linhas; i++)
        {
            for (int j = 0; j < mapa->colunas; j++)
                printf("%c ", matriz_aux[i][j]);
            
            printf("\n");
        }

        printf("\n");
        return vida;
    }

    for (int i = 0; i < mapa->linhas; i++) // printa o mapa
    {
        for (int j = 0; j < mapa->colunas ; j++)
        {
            printf("%c ", mapa->matriz[i][j]);
            
            matriz_aux[i][j] = mapa->matriz[i][j];

            if(mapa->matriz[i][j] == '#')
                mapa->matriz[i][j] = '_';
        }
            
        printf("\n");
    }



    
    


    // for (int i = 0; i < mapa->linhas; i++)
    //     free(aux[i]);
    // free(aux);    


    printf("\n");
    return vida;
}