# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <math.h>
# include "represa.h"

void str_cpy(char *origem, char *destino)
{
    int i; 

    for (i = 0; i < MAX && origem[i] != '\0'; i++)
        destino[i] = origem[i];
    
    destino[i] = '\0';
}

int str_len(char *str)
{
    int i;
    for (i = 0; str[i] != '\0'; i++);
    return i;
}

int str_cmp(char *str1,char *str2)
/*  
    Retorna 0 se forem diferentes e 1 se iguais
    Se for escrever uma string como parâmentro, ponha \0 no fim 
*/
{
    for (int i = 0; i < (int) fmaxf((float) str_len(str1),(float) str_len(str2))  ; i++)
        if (str1[i] != str2[i])
            return 0;

    return 1;
}

void verifica_malloc(int *p)
{
    if (p == NULL)
        exit(1);
}

Represa le_dados()
{
    Represa represa; 
    int media = 0;
    
    scanf("%s", represa.nome);
    scanf("%f %d", & represa.nivel_maximo, &represa.q_medidas);
    represa.medidas = (int *) malloc (represa.q_medidas * sizeof(int));
    verifica_malloc(represa.medidas);
    
    for (int i = 0; i < represa.q_medidas; i++)
    {
        scanf("%d", &represa.medidas[i]);
        media += represa.medidas[i];
    }
    represa.nivel_medio = media / represa.q_medidas;
    return represa;
}

bool verifica_capacidade_90(Represa represa)
{
    for (int i = 0; i < represa.q_medidas; i++)
        if (represa.medidas[i] >= 0.9 * represa.nivel_maximo)
            return true;
    return false;
}

void imprime_represa(Represa represa)
{
    printf("NOME: %s\n", represa.nome);
    printf("QTD NIVEIS: %d\n", represa.q_medidas);
    printf("MEDIA: %d\n", represa.nivel_medio);
    if (verifica_capacidade_90(represa))
        printf("CAPACIDADE ACIMA DE 90%c DA MAXIMA!\n", 37); // 37 = % na ascii
    printf("#####\n");
}

void retira_numeros(char *str)
{
    for (int i = str_len(str) - 1; i > 0; i--)
        if ( str[i] >= 48 && str[i] <= 57) // números na ascii
            str[i] = '\0';
}

bool verifica_prefixo(char * str)
{
    int cont = 0;
    char * prefixo = (char *) calloc (12, sizeof(char));    

    for (int j = 0; j < 11 ; j++) // pega as 11 primeiras letras para comparar com represa_de_\0"
    {
        prefixo[cont] = str[j];
        cont++;
    }
    
        
    if (!str_cmp(prefixo, "represa_de_\0"))
    {
        free(prefixo);
        return true;
    }

    free(prefixo);
    return false;    
}

char tira_caractere(char c)
{
    if (c== '_')
        c = ' ';
    else if(c < 91 && c > 64) // intervalo das minúsculas
        c += 32; // tabela ascii
    return c;
}

void processa_nomes(Represa *represa, int tam_v)
{
    bool tem_prefixo;
    int n_under_lines = 0, cont_novo = 0;
    char *novo;

    for (int i = 0; i < tam_v; i++) // para cada represa
    {   
        novo = (char *) calloc (MAX, sizeof(char)); 
        cont_novo = n_under_lines = 0;

        tem_prefixo = verifica_prefixo(represa[i].nome);

        for (int j = 0; represa[i].nome[j] != '\0' && j < MAX ; j++) // para cada letra do nome
        {
            if (!tem_prefixo) // não põe o caractere no fim do novo
            {
                if (represa[i].nome[j] == '_')
                    n_under_lines++;
                if (n_under_lines == 2)
                    tem_prefixo = true;
                
            } else{                
                novo[cont_novo] = tira_caractere(represa[i].nome[j]);
                cont_novo++;
            }
            
        }

        retira_numeros(novo);
    
        str_cpy(novo, represa[i].nome);    
        free(novo);
    }

    
}
