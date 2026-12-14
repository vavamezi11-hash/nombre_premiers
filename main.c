#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int main(void) {
    int limite;

    printf("Entrez la limite : ");
    scanf("%d", &limite);

    if (limite < 2) {
        printf("Limite trop basse.\n");
        return 1;
    }

    bool *est_premier = (bool*)malloc((limite + 1) * sizeof(bool));
    if (est_premier == NULL) {
        printf("Erreur d'allocation.\n");
        return 1;
    }

    for (int i = 0; i <= limite; i++) {
        est_premier[i] = true;
    }
    est_premier[0] = false;
    est_premier[1] = false;

    for (int p = 2; p * p <= limite; p++) {
        if (est_premier[p]) {
            for (int i = p * p; i <= limite; i += p) {
                est_premier[i] = false;
            }
        }
    }

    FILE *fichier = fopen("premiers.txt", "w");
    if (fichier == NULL) {
        printf("Erreur ! Le fichier n'a pas pu être créé.\n");
        free(est_premier);
        return 1;
    }

    for (int p = 2; p <= limite; p++) {
        if (est_premier[p]) {
            fprintf(fichier, "%d\n", p);
        }
    }

    fclose(fichier);
    free(est_premier);

    printf("Le fichier 'premiers.txt' a été créé dans le dossier actuel.\n");
    return 0;
}