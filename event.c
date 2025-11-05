#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "event.h"

// Ajouter un événement
int ajouter_event(char *filename, Event e)
{
    FILE *f = fopen(filename, "a");
    if (f == NULL)
        return 0;

    fprintf(f, "%s %s %s %s %s %s %d\n",
            e.id_event, e.name, e.date, e.time, e.location, e.description, e.participants);

    fclose(f);
    return 1;
}

// Modifier un événement existant
int modifier_event(char *filename, char *id_event, Event new_event)
{
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (f == NULL || temp == NULL)
        return 0;

    Event e;
    int trouve = 0;

    while (fscanf(f, "%s %s %s %s %s %s %d",
                  e.id_event, e.name, e.date, e.time, e.location, e.description, &e.participants) != EOF)
    {
        if (strcmp(e.id_event, id_event) == 0)
        {
            fprintf(temp, "%s %s %s %s %s %s %d\n",
                    new_event.id_event, new_event.name, new_event.date, new_event.time,
                    new_event.location, new_event.description, new_event.participants);
            trouve = 1;
        }
        else
        {
            fprintf(temp, "%s %s %s %s %s %s %d\n",
                    e.id_event, e.name, e.date, e.time, e.location, e.description, e.participants);
        }
    }

    fclose(f);
    fclose(temp);
    remove(filename);
    rename("temp.txt", filename);

    return trouve;
}

// Supprimer un événement
int supprimer_event(char *filename, char *id_event)
{
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (f == NULL || temp == NULL)
        return 0;

    Event e;
    int trouve = 0;

    while (fscanf(f, "%s %s %s %s %s %s %d",
                  e.id_event, e.name, e.date, e.time, e.location, e.description, &e.participants) != EOF)
    {
        if (strcmp(e.id_event, id_event) == 0)
        {
            trouve = 1; // on ne copie pas, donc on le supprime
        }
        else
        {
            fprintf(temp, "%s %s %s %s %s %s %d\n",
                    e.id_event, e.name, e.date, e.time, e.location, e.description, e.participants);
        }
    }

    fclose(f);
    fclose(temp);
    remove(filename);
    rename("temp.txt", filename);

    return trouve;
}

// Chercher un événement par ID
Event chercher_event(char *filename, char *id_event)
{
    FILE *f = fopen(filename, "r");
    Event e;
    Event vide = {"", "", "", "", "", "", 0};

    if (f == NULL)
        return vide;

    while (fscanf(f, "%s %s %s %s %s %s %d",
                  e.id_event, e.name, e.date, e.time, e.location, e.description, &e.participants) != EOF)
    {
        if (strcmp(e.id_event, id_event) == 0)
        {
            fclose(f);
            return e;
        }
    }

    fclose(f);
    return vide;
}

