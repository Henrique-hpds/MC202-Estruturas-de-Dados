# include <stdbool.h>
# define MAX 101

typedef struct
{
    char nome[MAX];
    float nivel_maximo;
    int q_medidas, *medidas, nivel_medio;
} Represa;

void str_cpy(char *origem, char *desino);

int str_len(char *str);

int str_cmp(char *str1, char *str2);

void verifica_malloc(int *p);

Represa le_dados();

bool verifica_capacidade_90(Represa represa);

void imprime_represa(Represa represa);

void retira_numeros(char *str);

bool verifica_prefixo(char * str);

char tira_caractere(char c);

void processa_nomes(Represa *represa, int tam_v);