# include <stdio.h>
# include <string.h>

# define MAX 100

typedef struct
{
    int i, j;
} coord_m;


void printa_matriz(int n, int matriz[][MAX])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%d ", matriz[i][j]);
        printf("\n");
    }
    printf("\n");
}

void inicia_matriz(int n, int A[][MAX])
{
    int largura = 0, cor = 1;

    for (int i = 0; i < n; i++)
    {
        if (largura == 3) // fileira de tamanho 3
        {
            largura = 0;
            cor = !cor;
        }

        for (int j = 0; j < n; j++)
            A[j][i] = cor;

        largura ++;
    }
}

void transposta(int n, int origem[][MAX], int destino[][MAX])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            destino[i][j] = origem[j][i];
    printa_matriz(n, destino);
}

void soma(int n, int matriz1[][MAX], int matriz2[][MAX], char destino)
{   
    if (destino == 'A')
    {   
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                {
                    matriz1[i][j] += matriz2[i][j]; 
                    if (matriz1[i][j] > 1)
                        matriz1[i][j] = 1;   
                }
        printa_matriz(n, matriz1);    
    }
    else if (destino == 'B')
    {   
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
            {
                matriz2[i][j] += matriz1[i][j];
                if (matriz2[i][j] > 1)
                    matriz2[i][j] = 1;  
            }
        printa_matriz(n, matriz2);
    }                       
}

void multiplica_elementos(int n, int matriz1[][MAX], int matriz2[][MAX], char destino)
{   
    if (destino == 'A')
    {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
            {
                matriz1[i][j] *= matriz2[i][j]; 
                if (matriz1[i][j] > 1)
                    matriz1[i][j] = 1;  
            }
        printa_matriz(n, matriz1);
    }
    else if (destino == 'B')
    {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
            {
                matriz2[i][j] *= matriz1[i][j];            
                if (matriz2[i][j] > 1)
                    matriz2[i][j] = 1;  
                
            }
        printa_matriz(n, matriz2);
    }
}

void multiplica_matriz(int n, int matriz1[][MAX], int matriz2[][MAX], int destino[][MAX])
{
    int parcial = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++) // i j percorrem matriz destino
        {
            for (int k = 0; k < n ; k++)
                parcial += matriz1[i][k] * matriz2[k][j];                
            destino[i][j] = parcial;
            parcial = 0;
            
            if (destino[i][j] >= 1)
                destino[i][j] = 1;
            else destino[i][j] = 0;
        }

    }
    
    printa_matriz(n, destino);
}

void bordas(int n, int origem[][MAX], int destino[][MAX])
{
    coord_m zerar[MAX * MAX];
    int cont = 0;
    for (int i = 1; i < n - 1; i++)
        for (int j = 1; j < n - 1; j++) // ve se tem 1 ao redor, se todos forem salva a coordenada para zerar a posição atual depois
            if (((origem[i][j-1] == 1 && origem[i][j+1] == 1) && (origem[i-1][j] == 1 && origem[i+1][j] == 1)) && ((origem[i+1][j+1] == 1 && origem[i+1][j-1] == 1) && (origem[i-1][j+1] == 1 && origem[i-1][j-1] == 1)))
            {
                zerar[cont].i = i;
                zerar[cont].j = j;
                cont ++;
            }

    cont = 0;

    for (int i = 0; i < n; i++) // zera as coordenadas salvas
        for (int j = 0; j < n; j++)
        { 
            if (i == zerar[cont].i && j == zerar[cont].j)
            {
                destino[i][j] = 0;
                cont ++;
            } else destino[i][j] = origem[i][j];
        }
    printa_matriz(n, destino);
        
}

void operacao(int n, int A[][MAX], int B[][MAX])
/* leva para as outas funções */
{  
        char operacao[20];
        char primeiro, segundo, terceiro;

        scanf("%s ", operacao);

        if (!strcmp(operacao, "TRANSPOSTA"))
        {   
            scanf(" %c", &primeiro);
            scanf(" %c", &segundo);

            if (primeiro == 'A' && segundo == 'A')
                transposta(n, A, A);
            else if (primeiro == 'A' && segundo == 'B')
                transposta(n, A, B);
            else if (primeiro == 'B' && segundo == 'A')
                transposta(n, B, A);
            else if (primeiro == 'B' && segundo == 'B')
                transposta(n, B, B);  
        }
        else if (!strcmp(operacao, "SOMA"))
        {
            scanf(" %c", &primeiro);
            scanf(" %c", &segundo);
            scanf(" %c", &terceiro);
            if (primeiro == 'A' && segundo == 'A')
                soma(n, A, A, terceiro);
            else if (primeiro == 'A' && segundo == 'B')
                soma(n, A, B, terceiro);
            else if (primeiro == 'B' && segundo == 'A')
                soma(n, B, A, terceiro);
            else if (primeiro == 'B' && segundo == 'B')
                soma(n, B, B, terceiro);
        }
        else if(!strcmp(operacao, "MULTI_ELEM"))
        {
            scanf(" %c", &primeiro);
            scanf(" %c", &segundo);
            scanf(" %c", &terceiro);
            if (primeiro == 'A' && segundo == 'A')
                multiplica_elementos(n, A, A, terceiro);
            else if (primeiro == 'A' && segundo == 'B')
                multiplica_elementos(n, A, B, terceiro);
            else if (primeiro == 'B' && segundo == 'A')
                multiplica_elementos(n, B, A, terceiro);
            else if (primeiro == 'B' && segundo == 'B')
                multiplica_elementos(n, B, B, terceiro);
        }
        else if(!strcmp(operacao, "MULTI_MAT"))
        {
            scanf(" %c", &primeiro);
            scanf(" %c", &segundo);
            scanf(" %c", &terceiro);

            if (terceiro == 'A')
            {
                if (primeiro == 'A' && segundo == 'A')
                    multiplica_matriz(n, A, A, A);
                else if (primeiro == 'A' && segundo == 'B')
                    multiplica_matriz(n, A, B, A);
                else if (primeiro == 'B' && segundo == 'A')
                    multiplica_matriz(n, B, A, A);
                else if (primeiro == 'B' && segundo == 'B')
                    multiplica_matriz(n, B, B, A);
            } else if (terceiro == 'B'){
                if (primeiro == 'A' && segundo == 'A')
                    multiplica_matriz(n, A, A, B);
                else if (primeiro == 'A' && segundo == 'B')
                    multiplica_matriz(n, A, B, B);
                else if (primeiro == 'B' && segundo == 'A')
                    multiplica_matriz(n, B, A, B);
                else if (primeiro == 'B' && segundo == 'B')
                    multiplica_matriz(n, B, B, B);
            }
        }
        else if((!strcmp(operacao, "BORDAS")))
        {
            scanf(" %c", &primeiro);
            scanf(" %c", &segundo);
            if (primeiro == 'A' && segundo == 'A')
                bordas(n, A, A);
            else if (primeiro == 'A' && segundo == 'B')
                bordas(n, A, B);
            else if (primeiro == 'B' && segundo == 'A')
                bordas(n, B, A);
            else if (primeiro == 'B' && segundo == 'B')
                bordas(n, B, B);
        }
}

int main()
{
    int n, n_operacoes;
    scanf("%d", &n);
    scanf("%d", &n_operacoes);

    int A[MAX][MAX], B[MAX][MAX];
    inicia_matriz(n, A);
    inicia_matriz(n, B);

    printf("\n");

    for (int i = 0; i < n_operacoes; i++)
        operacao(n,A,B);
    
    return 0;
}