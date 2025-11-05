#include "entraineur.h"

int ajouter_entraineur(char * filename, entraineur e)
{
    FILE * f = fopen(filename, "a");
    if(f != NULL)
    {
        fprintf(f, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                e.id, e.nom, e.prenom, e.adresse, e.telephone, 
                e.email, e.formations, e.date_naissance, e.categorie,
                e.photo, e.username, e.password);
        fclose(f);
        return 1;
    }
    else return 0;
}

int modifier_entraineur(char * filename, int id, entraineur nouv)
{
    int tr = 0;
    entraineur e;
    FILE * f = fopen(filename, "r");
    FILE * f2 = fopen("nouv.txt", "w");
    
    if(f != NULL && f2 != NULL)
    {
        while(fscanf(f, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                    &e.id, e.nom, e.prenom, e.adresse, e.telephone,
                    e.email, e.formations, e.date_naissance, e.categorie,
                    e.photo, e.username, e.password) != EOF)
        {
            if(e.id == id)
            {
                fprintf(f2, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                        nouv.id, nouv.nom, nouv.prenom, nouv.adresse, nouv.telephone,
                        nouv.email, nouv.formations, nouv.date_naissance, nouv.categorie,
                        nouv.photo, nouv.username, nouv.password);
                tr = 1;
            }
            else
            {
                fprintf(f2, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                        e.id, e.nom, e.prenom, e.adresse, e.telephone,
                        e.email, e.formations, e.date_naissance, e.categorie,
                        e.photo, e.username, e.password);
            }
        }
    }
    fclose(f);
    fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

int supprimer_entraineur(char * filename, int id)
{
    int tr = 0;
    entraineur e;
    FILE * f = fopen(filename, "r");
    FILE * f2 = fopen("nouv.txt", "w");
    
    if(f != NULL && f2 != NULL)
    {
        while(fscanf(f, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                    &e.id, e.nom, e.prenom, e.adresse, e.telephone,
                    e.email, e.formations, e.date_naissance, e.categorie,
                    e.photo, e.username, e.password) != EOF)
        {
            if(e.id == id)
                tr = 1;
            else
            {
                fprintf(f2, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                        e.id, e.nom, e.prenom, e.adresse, e.telephone,
                        e.email, e.formations, e.date_naissance, e.categorie,
                        e.photo, e.username, e.password);
            }
        }
    }
    fclose(f);
    fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

entraineur chercher_entraineur(char * filename, int id)
{
    entraineur e;
    int tr = 0;
    FILE * f = fopen(filename, "r");
    
    if(f != NULL)
    {
        while(tr == 0 && fscanf(f, "%d %s %s %s %s %s %s %s %s %s %s %s\n",
                    &e.id, e.nom, e.prenom, e.adresse, e.telephone,
                    e.email, e.formations, e.date_naissance, e.categorie,
                    e.photo, e.username, e.password) != EOF)
        {
            if(e.id == id)
                tr = 1;
        }
    }
    fclose(f);
    
    if(tr == 0)
        e.id = -1;
        
    return e;
}
