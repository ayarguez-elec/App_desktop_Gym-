#include <stdio.h>
#include <string.h>
#include "entraineur.h"

entraineur saisir_entraineur()
{
    entraineur e;
    
    printf("ID entraineur: ");
    scanf("%d", &e.id);
    printf("Nom: ");
    scanf("%s", e.nom);
    printf("Prenom: ");
    scanf("%s", e.prenom);
    printf("Adresse: ");
    scanf("%s", e.adresse);
    printf("Telephone: ");
    scanf("%s", e.telephone);
    printf("Email: ");
    scanf("%s", e.email);
    printf("Formations: ");
    scanf("%s", e.formations);
    printf("Date de naissance (JJ/MM/AAAA): ");
    scanf("%s", e.date_naissance);
    printf("Categorie (Musculation/Yoga/Cardio/Natation): ");
    scanf("%s", e.categorie);
    printf("Photo: ");
    scanf("%s", e.photo);
    printf("Username: ");
    scanf("%s", e.username);
    printf("Password: ");
    scanf("%s", e.password);
    
    return e;
}

void afficher_entraineur(entraineur e)
{
    if(e.id != -1)
    {
        printf("\n=== FICHE ENTRAINEUR ===");
        printf("\nID: %d", e.id);
        printf("\nNom: %s", e.nom);
        printf("\nPrenom: %s", e.prenom);
        printf("\nAdresse: %s", e.adresse);
        printf("\nTelephone: %s", e.telephone);
        printf("\nEmail: %s", e.email);
        printf("\nFormations: %s", e.formations);
        printf("\nDate de naissance: %s", e.date_naissance);
        printf("\nCategorie: %s", e.categorie);
        printf("\nPhoto: %s", e.photo);
        printf("\nUsername: %s", e.username);
        printf("\n========================\n");
    }
}

int main()
{
    entraineur e1, e2, e3;
    int x;
    
    // Exemple d'utilisation
    printf("=== SAISIE D'UN ENTRAINEUR ===\n");
    e1 = saisir_entraineur();
    
    x = ajouter_entraineur("entraineurs.txt", e1);
    
    if(x == 1)
        printf("\nAjout d'entraineur avec succes");
    else 
        printf("\nEchec ajout");
    
    // Test de modification
    printf("\n\n=== MODIFICATION ===");
    printf("\nSaisir les nouvelles informations:");
    e2 = saisir_entraineur();
    
    x = modifier_entraineur("entraineurs.txt", e1.id, e2);
    
    if(x == 1)
        printf("\nModification d'entraineur avec succes");
    else 
        printf("\nEchec modification");
    
    // Test de recherche
    printf("\n\n=== RECHERCHE ===");
    e3 = chercher_entraineur("entraineurs.txt", e2.id);
    
    if(e3.id == -1)
        printf("\nEntraineur introuvable");
    else
    {
        printf("\nEntraineur trouve:");
        afficher_entraineur(e3);
    }
    
    // Test de suppression
    printf("\n\n=== SUPPRESSION ===");
    x = supprimer_entraineur("entraineurs.txt", e2.id);
    
    if(x == 1)
        printf("\nSuppression d'entraineur avec succes");
    else 
        printf("\nEchec suppression");
    
    return 0;
}
