#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "membre.h"

int ajouter(char *membrefile, membre m)
{
    FILE *f = fopen(membrefile, "a");
    if(f == NULL)
    {
        return 0;
    }
    else
    {
        fprintf(f, "%s %s %s %s %s %s %s %s %.2f %.2f %s %s %s %s %s %s\n", 
                m.id_membre, m.first_name, m.last_name, m.address,
                m.phone, m.email, m.birth_date, m.gender,
                m.height, m.weight, m.subscription_type,
                m.subscription_duration, m.program, m.username,
                m.password, m.confirm_password);
        fclose(f);
        return 1;
    }
}

int modifier(char *membrefile, char *id_membre, membre nouv_membre)
{
    FILE *f = fopen(membrefile, "r");
    FILE *temp = fopen("temp.txt", "w");
    
    if(f == NULL || temp == NULL)
    {
        return 0;
    }
    
    membre m;
    int trouve = 0;
    
    while(fscanf(f, "%s %s %s %s %s %s %s %s %f %f %s %s %s %s %s %s",
                 m.id_membre, m.first_name, m.last_name, m.address,
                 m.phone, m.email, m.birth_date, m.gender,
                 &m.height, &m.weight, m.subscription_type,
                 m.subscription_duration, m.program, m.username,
                 m.password, m.confirm_password) != EOF)
    {
        if(strcmp(m.id_membre, id_membre) == 0)
        {
            // Écrire le nouveau membre
            fprintf(temp, "%s %s %s %s %s %s %s %s %.2f %.2f %s %s %s %s %s %s\n", 
                    nouv_membre.id_membre, nouv_membre.first_name, nouv_membre.last_name, 
                    nouv_membre.address, nouv_membre.phone, nouv_membre.email, 
                    nouv_membre.birth_date, nouv_membre.gender, nouv_membre.height, 
                    nouv_membre.weight, nouv_membre.subscription_type,
                    nouv_membre.subscription_duration, nouv_membre.program, 
                    nouv_membre.username, nouv_membre.password, nouv_membre.confirm_password);
            trouve = 1;
        }
        else
        {
            // Recopier l'ancien membre
            fprintf(temp, "%s %s %s %s %s %s %s %s %.2f %.2f %s %s %s %s %s %s\n", 
                    m.id_membre, m.first_name, m.last_name, m.address,
                    m.phone, m.email, m.birth_date, m.gender,
                    m.height, m.weight, m.subscription_type,
                    m.subscription_duration, m.program, m.username,
                    m.password, m.confirm_password);
        }
    }
    
    fclose(f);
    fclose(temp);
    
    remove(membrefile);
    rename("temp.txt", membrefile);
    
    return trouve;
}

int supprimer(char *membrefile, char *id_membre)
{
    FILE *f = fopen(membrefile, "r");
    FILE *temp = fopen("temp.txt", "w");
    
    if(f == NULL || temp == NULL)
    {
        return 0;
    }
    
    membre m;
    int trouve = 0;
    
    while(fscanf(f, "%s %s %s %s %s %s %s %s %f %f %s %s %s %s %s %s",
                 m.id_membre, m.first_name, m.last_name, m.address,
                 m.phone, m.email, m.birth_date, m.gender,
                 &m.height, &m.weight, m.subscription_type,
                 m.subscription_duration, m.program, m.username,
                 m.password, m.confirm_password) != EOF)
    {
        if(strcmp(m.id_membre, id_membre) == 0)
        {
            trouve = 1; // Ne pas écrire = suppression
        }
        else
        {
            fprintf(temp, "%s %s %s %s %s %s %s %s %.2f %.2f %s %s %s %s %s %s\n", 
                    m.id_membre, m.first_name, m.last_name, m.address,
                    m.phone, m.email, m.birth_date, m.gender,
                    m.height, m.weight, m.subscription_type,
                    m.subscription_duration, m.program, m.username,
                    m.password, m.confirm_password);
        }
    }
    
    fclose(f);
    fclose(temp);
    
    remove(membrefile);
    rename("temp.txt", membrefile);
    
    return trouve;
}

membre chercher(char *membrefile, char *id_membre)
{
    FILE *f = fopen(membrefile, "r");
    membre m;
    // Initialiser une structure vide
    membre vide = {"", "", "", "", "", "", "", "", 0, 0, "", "", "", "", "", ""};
    
    if(f == NULL)
    {
        return vide;
    }
    
    while(fscanf(f, "%s %s %s %s %s %s %s %s %f %f %s %s %s %s %s %s",
                 m.id_membre, m.first_name, m.last_name, m.address,
                 m.phone, m.email, m.birth_date, m.gender,
                 &m.height, &m.weight, m.subscription_type,
                 m.subscription_duration, m.program, m.username,
                 m.password, m.confirm_password) != EOF)
    {
        if(strcmp(m.id_membre, id_membre) == 0)
        {
            fclose(f);
            return m;
        }
    }
    
    fclose(f);
    return vide;
}
