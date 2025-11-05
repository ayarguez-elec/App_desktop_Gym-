#include <stdio.h>
#include <string.h>
#include "equipement.h"

int ajouter(char *filename, equipement e)
{
    FILE *f = fopen(filename, "a");
    if (f != NULL)
    {
        fprintf(f, "%s %d %s %d %s %s %s\n",
                e.nom,
                e.id_eq,
                e.categorie,
                e.qte,
                e.etat,
                e.condition,
                e.dateresev);
        fclose(f);
        return 1;
    }
    else
        return 0;
}
int modifier(char *filename, int id_eq, equipement nouv)
{
    int tr = 0;
    equipement e;
    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("nouv.txt", "w");

    if (f != NULL && f2 != NULL)
    {
        while (fscanf(f,"%s %d %s %d %s %s %s\n",
                      e.nom, &e.id_eq, e.categorie, &e.qte,
                      e.etat, e.condition, e.dateresev) != EOF)
        {
            if (e.id_eq == id_eq)
            {
                fprintf(f2,"%s %d %s %d %s %s %s\n",
                        nouv.nom, nouv.id_eq, nouv.categorie, nouv.qte,
                        nouv.etat, nouv.condition, nouv.dateresev);
                tr = 1;
            }
            else
            {
                fprintf(f2,"%s %d %s %d %s %s %s\n",
                        e.nom, e.id_eq, e.categorie, e.qte,
                        e.etat, e.condition, e.dateresev);
            }
        }
    }

    fclose(f);
    fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);

    return tr; 
}
int supprimer(char * filename, int id)
{
    int tr = 0;
    equipement e;

    FILE *f = fopen(filename, "r");
    FILE *f2 = fopen("nouv.txt", "w");

    if(f != NULL && f2 != NULL)
    {
        while(fscanf(f, "%s %d %s %d %s %s %s",
                     e.nom,
                     &e.id_eq,
                     e.categorie,
                     &e.qte,
                     e.etat,
                     e.condition,
                     e.dateresev) != EOF)
        {
            if(e.id_eq == id)
            {
                tr = 1;
            }
            else
            {
                fprintf(f2, "%s %d %s %d %s %s %s\n",
                        e.nom,
                        e.id_eq,
                        e.categorie,
                        e.qte,
                        e.etat,
                        e.condition,
                        e.dateresev);
            }
        }
    }

    fclose(f);
    fclose(f2);

    remove(filename);           
    rename("nouv.txt", filename); 

    return tr; 
}


equipement chercher(char *filename, int id, char nom[])
{
    equipement e;
    int tr = 0;
    FILE *f = fopen(filename, "r");

    if (f != NULL)
    {
        while (fscanf(f, "%s %d %s %d %s %s %s",
                      e.nom,
                      &e.id_eq,
                      e.categorie,
                      &e.qte,
                      e.etat,
                      e.condition,
                      e.dateresev) != EOF)
        {
            if (e.id_eq == id && strcmp(e.nom, nom) == 0)
            {
                tr = 1;
                break; 
            }
        }
        fclose(f);
    }

    if (tr == 0)
        e.id_eq = -1; 

    return e;
}


void testerRechercheEquipement(char *filename, int id, char nom[]) {
    FILE *test = fopen("data/test_equipement.txt", "a");
    equipement resultat = chercher(filename, id, nom);
    
    if (test) {
        if (resultat.id_eq != -1) {
            fprintf(test, "EQUIPEMENT TROUVE:\n");
            fprintf(test, "ID: %d | Nom: %s | Categorie: %s\n", 
                    resultat.id_eq, resultat.nom, resultat.categorie);
            fprintf(test, "Quantite: %d | Etat: %s | Condition: %s\n",
                    resultat.qte, resultat.etat, resultat.condition);
            fprintf(test, "Date reservation: %s\n", resultat.dateresev);
            fprintf(test, "------------------------\n");
        } else {
            fprintf(test, "AUCUN EQUIPEMENT TROUVE - ID: %d, Nom: %s\n", id, nom);
            fprintf(test, "------------------------\n");
        }
        fclose(test);
    }
}
