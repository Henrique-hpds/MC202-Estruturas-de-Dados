# include <stdio.h>
# include <stdlib.h>
# include "represa.h"

int main()
{   
    int n_casos;
    scanf("%d", &n_casos);
    
    Represa * represa = (Represa *) malloc (n_casos * sizeof(Represa));

    for (int i = 0; i < n_casos; i++)
        represa[i] = le_dados();
    
    processa_nomes(represa, n_casos);

    for (int i = 0; i < n_casos; i++)
    {
        imprime_represa(represa[i]);
        free(represa[i].medidas);
    }
    
    free(represa);

    return 0;
}


