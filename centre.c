#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "centre.h"

int ajouter(char *filename, centre c) {
    FILE *f = fopen(filename, "a");
    if (f == NULL) {
        return 0; // Erreur d'ouverture
    }
    
    fprintf(f, "%d %s %s %s %d %s %s %s %s\n",
            c.id, c.nom, c.ville, c.adresse, c.capacite,
            c.type_activite, c.horaire_ouverture,
            c.horaire_fermeture, c.date_ouverture);
    
    fclose(f);
    return 1; // Succès
}

int modifier(char *filename, int id, centre nouveau) {
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    int trouve = 0;
    centre c;
    
    if (f == NULL || temp == NULL) {
        return 0; // Erreur
    }
    
    while (fscanf(f, "%d %s %s %s %d %s %s %s %s",
                  &c.id, c.nom, c.ville, c.adresse, &c.capacite,
                  c.type_activite, c.horaire_ouverture,
                  c.horaire_fermeture, c.date_ouverture) != EOF) {
        if (c.id == id) {
            fprintf(temp, "%d %s %s %s %d %s %s %s %s\n",
                    nouveau.id, nouveau.nom, nouveau.ville, nouveau.adresse, nouveau.capacite,
                    nouveau.type_activite, nouveau.horaire_ouverture,
                    nouveau.horaire_fermeture, nouveau.date_ouverture);
            trouve = 1;
        } else {
            fprintf(temp, "%d %s %s %s %d %s %s %s %s\n",
                    c.id, c.nom, c.ville, c.adresse, c.capacite,
                    c.type_activite, c.horaire_ouverture,
                    c.horaire_fermeture, c.date_ouverture);
        }
    }
    
    fclose(f);
    fclose(temp);
    
    remove(filename);
    rename("temp.txt", filename);
    
    return trouve;
}

int supprimer(char *filename, int id) {
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    int trouve = 0;
    centre c;
    
    if (f == NULL || temp == NULL) {
        return 0; // Erreur
    }
    
    while (fscanf(f, "%d %s %s %s %d %s %s %s %s",
                  &c.id, c.nom, c.ville, c.adresse, &c.capacite,
                  c.type_activite, c.horaire_ouverture,
                  c.horaire_fermeture, c.date_ouverture) != EOF) {
        if (c.id == id) {
            trouve = 1; // On ne réécrit pas = suppression
        } else {
            fprintf(temp, "%d %s %s %s %d %s %s %s %s\n",
                    c.id, c.nom, c.ville, c.adresse, c.capacite,
                    c.type_activite, c.horaire_ouverture,
                    c.horaire_fermeture, c.date_ouverture);
        }
    }
    
    fclose(f);
    fclose(temp);
    
    remove(filename);
    rename("temp.txt", filename);
    
    return trouve;
}

centre chercher(char *filename, int id) {
    centre c;
    int trouve = 0;
    FILE *f = fopen(filename, "r");
    
    // Initialiser avec des valeurs par défaut
    c.id = -1;
    strcpy(c.nom, "");
    
    if (f != NULL) {
        while (fscanf(f, "%d %s %s %s %d %s %s %s %s",
                      &c.id, c.nom, c.ville, c.adresse, &c.capacite,
                      c.type_activite, c.horaire_ouverture,
                      c.horaire_fermeture, c.date_ouverture) != EOF) {
            if (c.id == id) {
                trouve = 1;
                break;
            }
        }
        fclose(f);
    }
    
    if (!trouve) {
        c.id = -1; // Indique non trouvé
    }
    
    return c;
}
