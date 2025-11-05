#ifndef ENTRAINEUR_H_INCLUDED
#define ENTRAINEUR_H_INCLUDED
#include <stdio.h>

typedef struct
{
    int id;
    char nom[20];
    char prenom[20];
    char adresse[50];
    char telephone[15];
    char email[30];
    char formations[50];
    char date_naissance[11];
    char categorie[20];
    char photo[50];
    char username[20];
    char password[20];
} entraineur;

// le type de retour int c'est pour indiquer si la tache a été réalisée avec succés ou non
int ajouter_entraineur(char *, entraineur);
int modifier_entraineur(char *, int, entraineur);
int supprimer_entraineur(char *, int);
entraineur chercher_entraineur(char *, int);

#endif // ENTRAINEUR_H_INCLUDED
