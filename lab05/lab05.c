# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include "ultron.h"

int main()
{
    int linhas, colunas;
    scanf("%d %d", &linhas, &colunas);

    p_matriz matriz = le_matriz(linhas, colunas); 
    
    int n_operacoes;   
    scanf("%d", &n_operacoes);

    for (int i = 0; i < n_operacoes; i++)
    {
        verifica_tamanho(matriz);

        char *in1 = (char *) malloc(4*sizeof(char)), in2;
        
        scanf("%s %c", in1, &in2);

        if(!strcmp(in1,"IN")){
            if(in2 == 'L')
                poe_linha(matriz);
            else if (in2 == 'C')
                poe_coluna(matriz);
        }else if(!strcmp(in1, "OUT")){
            if(in2 == 'L')
                tira_linha(matriz);
            else if (in2 == 'C')
                tira_coluna(matriz);
        }
        
        printa_matriz(matriz);
        printf("###\n");

        free(in1);
    }

    printf("COMBINACAO MATRICIAL FINALIZADA!\n");

    free_matriz(matriz);
    free(matriz);
    return 0;
}