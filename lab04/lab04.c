# include <stdio.h>
# include <stdlib.h>
# include <limits.h>
# include <stdbool.h>

typedef struct{
    int in, fim;
} posicao_maior;


void int_cpy(int *origem, int *destino, int n)
{
    for (int i = 0; i < n ; i++)
        destino[i] = origem[i];
}


void le_tropas(int *tropas, int tam)
{
    for (int i = 0; i < tam; i++)
        scanf("%d", &tropas[i]);
}

void print_forte(int *tropas, int tam, int indice)
{
    printf("Sub-tropa Forte %d: ", indice);
    for (int i = 0; i < tam; i++)
        printf("%d ", tropas[i]);
    printf("\n");
}

void print_elite(posicao_maior pos , int *tropas, int tam)
{
    printf("Sub-tropa Elite: ");
    for (int i = 0; i < tam; i++)
        if (i == pos.in)
            for (int j = 0; j < pos.fim; j++)
                printf("%d ", tropas[i + j]);
    printf("\n");
}

void append(int *vetor, int *apendice, int tam_inicial_vet, int tam_final_vet, int tam_app)
{
    int cont = 0;

    for (int i = tam_inicial_vet; i < tam_final_vet; i++)
    {
        vetor[i] = apendice[cont];
        cont++;
    }
    
}

int media(int *v, int tam)
{
    int soma = 0;

    for (int i = 0; i < tam ; i++)
        soma += v[i];

    return soma/tam;
    
}

void forte(int *tropas, int tam, int *substring, int *retorno, int *n_elem)
/* acha a """substring""" com maior soma (perceba as inúmeras aspas) */
{
    int tam_substring = 0, soma_maxima = INT_MIN, soma_parcial = 0 ;
    bool entrou = false;

    for (int i = 0; i < tam; i++) // primeiro termo
    {
        for (int j = 1; j < tam + 1 ;j++) // tamanho da """substring"""
        {
            for (int k = i; k < j; k++) // forma a """substring"""
            {
                entrou = true;
                substring[tam_substring] = tropas[k];
                soma_parcial += tropas[k];
                tam_substring++;   
            }

            if (!entrou) // evita que a string vazia entre no próximo if
                soma_parcial = INT_MIN;
            
            if(soma_parcial > soma_maxima){
                // printf("halo: ");
                int_cpy(substring, retorno, tam_substring);
                soma_maxima = soma_parcial;
                *n_elem = tam_substring;
            }
            
            soma_parcial = 0;
            tam_substring = 0;
            entrou = false;
        }   
    }
}

void elite(int *tropas, int tam, int *normalizada, int *aux, int  *retorno)
{
    int med;
    med = media(tropas, tam);

    int_cpy(tropas, normalizada, tam);

    for (int i = 0; i < tam; i++)
        normalizada[i] -= med;
        
    posicao_maior pos;

    int tam_substring = 0, soma_maxima = INT_MIN, soma_parcial = 0;
    bool entrou = false;

    // não reutilizo o código do forte pq preciso salvar a posição da maior normalizada para voltar na tropa original
    for (int i = 0; i < tam; i++) // primeiro termo
    {
        for (int j = 1; j < tam + 1 ;j++) // tamanho da """substring"""
        {
            int k;

            for (k = i; k < j; k++) // forma a """substring"""
            {
                entrou = true;
                aux[tam_substring] = normalizada[k];
                soma_parcial += normalizada[k];
                tam_substring++;
            }

            if (!entrou) // evita que a string vazia entre no próximo if
                soma_parcial = INT_MIN;
            

            if(soma_parcial > soma_maxima){
                int_cpy(aux, retorno, tam_substring);
                soma_maxima = soma_parcial;
                pos.in = i;
                pos.fim = tam_substring;
            }

            soma_parcial = 0; 
            tam_substring = 0;
        }   
    }

    print_elite(pos, tropas, tam );
}

int main()
{
    int *tropas, *aux, *aux2, *retorno, *supertropa;
    int q_tropas, tam_sub, tam_super = 0;
    int n_elem_sub, n_elem_sup = 0;

    scanf("%d", &q_tropas);
    supertropa = (int *) calloc(1, sizeof(int));

    for (int i = 0; i < q_tropas; i++)
    {   
        scanf("%d", &tam_sub);

        tropas = (int *) calloc(tam_sub, sizeof(int));
        aux = (int *) calloc(tam_sub, sizeof(int));
        retorno = (int *) calloc(tam_sub, sizeof(int));

        le_tropas(tropas, tam_sub);

        forte(tropas, tam_sub, aux, retorno, &n_elem_sub);
        print_forte(retorno, n_elem_sub, i + 1);

        tam_super += n_elem_sub;
        
        supertropa = (int *) realloc(supertropa, tam_super *  sizeof(int));
        append(supertropa, retorno, n_elem_sup, tam_super, n_elem_sub);

        n_elem_sup = tam_super;
        
        free(tropas);
        free(aux);
        free(retorno);
    }
    
    aux = (int *) calloc(tam_super, sizeof(int));
    aux2 = (int *) calloc(tam_super, sizeof(int));

    retorno = (int *) calloc(tam_super, sizeof(int));
    
    elite(supertropa, n_elem_sup, aux, aux2 , retorno);

    free(retorno);
    free(aux);
    free(aux2);
    free(supertropa);
    return 0;
}