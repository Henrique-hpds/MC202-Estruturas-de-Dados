# include <stdio.h>
# include <stdlib.h>
# include "cobra.h"

int main()
{   
    char lixo[10];

    int m, n, x_fruta, y_fruta, xi_cobra, yi_cobra;
    scanf("%d %d", &m, &n);

    char **aux = (char **) malloc(m * sizeof(char*));
    for(int i = 0; i < m; i++)
        aux[i] = (char *) malloc(n * sizeof(char));

    scanf("%s %d %d", lixo, &x_fruta, &y_fruta);
    p_mapa mapa = inicializa_mapa(m, n, x_fruta, y_fruta);

    scanf("%s %d %d", lixo, &xi_cobra, &yi_cobra);
    Cobra * cobra = inicializa_cobra(xi_cobra, yi_cobra);

    char movimento;
    char vida = 'n';

    printa_mapa(mapa, cobra, aux);

    while(vida == 'n')
    {
        scanf(" %c", &movimento);
        
        move_cobra(cobra, movimento, mapa, &vida, aux);
        
        if(vida == 'l')
            break;
            
        vida = printa_mapa(mapa, cobra, aux);
    }

    switch (vida)
    {
    case 'w':
        printf("YOU WIN\n");
        break;
    case 'l':
        printf("GAME OVER\n");
        break;
    }
    free_cobra(cobra);
    free_mapa(mapa);

    for (int i = 0; i < m; i++)
        free(aux[i]);
    free(aux);
    

    return 0;
}