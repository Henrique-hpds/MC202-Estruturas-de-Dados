# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include "mapa.h"

# define MAX 100

int main()
{
    int q_operacoes;
    scanf("%d", &q_operacoes);

    p_mapa mapa = CriaMapa();
    p_visita visita = CriaVisita();

    char * entrada = (char *) calloc(MAX, sizeof(char));

    char * nome = (char *) calloc(MAX, sizeof(char));
    int data, pista;

    for (int i = 0; i < q_operacoes; i++)
    {
        scanf("%s", entrada);

        if (!strcmp(entrada, "insere_visita")){
            printf("entrei\n");
            scanf("%s", nome);
            scanf("%d", &data);
            scanf("%d", &pista);
            InsereMapa(mapa, nome);
            InsereVisita(visita, data, nome, pista);
        } else if (!strcmp(entrada, "exclui_visita")){
            /* code */
        } else if (!strcmp(entrada, "relatorio_data")){
            /* code */
        } else if (!strcmp(entrada, "relatorio_pista")){
            /* code */
        }
        

    }

    free(nome);
    free(entrada);
    FreeMapa(mapa);
    FreeVisita(visita);
    
    return 0;
}