# include <stdio.h>
# include <stdbool.h>
# define MAX 1001

void ler_vetor(int *vetor, int tam)
{
    for (int i = 0; i < tam; i++)
        scanf("%d", &vetor[i]);
}

void printar_vetor(int *vetor, int tam)
{
    for (int i = 0; i < tam; i++)
        printf("%d ", vetor[i]);
    printf("\n");
}

void banner(int *u, int tam_u)
{
    int B;
    scanf("%d", &B);

    int conjunto[MAX];

    ler_vetor(conjunto, B);

    for (int i = 0; i < tam_u; i++)
    {
        bool esta_contido = false;

        for (int j = 0; j < B; j++)
            if (u[i] == conjunto[j])
            {
                esta_contido = true;
                break;
            }

        if (!esta_contido)
            u[i] = 0;      
    }
}

void mobius(int *u, int tam_u)
{
    int M;
    scanf("%d", &M);

    for (int i = 0; i < tam_u; i++)
        if (i % 2 == 1)
            u[i] *= M;
}

void ciclico(int *u, int tam_u)
{
    int P;
    scanf("%d", &P);
    
    for (int i = 0; i < P; i++)
    {
        int primeiro = u[0];
        u[0] = u[tam_u-1];
        for (int j = 1; j < tam_u; j++)
        {
            int aux = u[j];
            u[j] = primeiro;
            primeiro = aux;
        }
    }

}

void inversao(int *u, int tam_u)
{
    for (int i = 0; i < tam_u/2; i++)
    {
        int aux = u[i];
        u[i] = u[tam_u-1-i];
        u[tam_u-1-i] = aux;
    }

}

int main()
{
    int n;
    scanf("%d", &n);

    int u[MAX];

    ler_vetor(u, n);
    
    int n_operacoes;
    scanf("%d", & n_operacoes);

    for (int i = 0; i < n_operacoes; i++)
    {
        int modo;
        scanf("%d", &modo);        

        switch (modo)
        {
        case 1:
            banner(u, n);            
            break;
        case 2:
            mobius(u, n);
            break;
        case 3:
            ciclico(u, n);
            break;
        case 4:
            inversao(u, n);
            break;
        }
        printar_vetor(u, n);  
    }
    return 0;
}