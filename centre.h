#ifndef CENTRE_H_INCLUDED
#define CENTRE_H_INCLUDED
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char nom[50];
    char ville[50];
    char adresse[100];
    int capacite;
    char type_activite[50];
    char horaire_ouverture[10];
    char horaire_fermeture[10];
    char date_ouverture[20];
} centre;

// Prototypes des fonctions
int ajouter(char *filename, centre c);
int modifier(char *filename, int id, centre nouveau);
int supprimer(char *filename, int id);
centre chercher(char *filename, int id);

#endif // CENTRE_H_INCLUDED
