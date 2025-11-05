#ifndef MEMBRE_H
#define MEMBRE_H

typedef struct {
    char id_membre[50];
    char first_name[50];
    char last_name[50];
    char address[50];
    char phone[15];
    char email[50];
    char birth_date[11];
    char gender[10];
    float height;
    float weight;
    char subscription_type[10];
    char subscription_duration[20];
    char program[20];
    char username[30];
    char password[30];
    char confirm_password[30];
} membre;

int ajouter(char *, membre);
int modifier(char *, char *, membre);
int supprimer(char *, char *);
membre chercher(char *, char *);

#endif
