#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "membre.h"

membre saisir_membre()
{
    membre m;
    
    printf("ID membre: ");
    scanf("%s", m.id_membre);
    printf("Prenom: ");
    scanf("%s", m.first_name);
    printf("Nom: ");
    scanf("%s", m.last_name);
    printf("Adresse: ");
    scanf("%s", m.address);
    printf("Telephone: ");
    scanf("%s", m.phone);
    printf("Email: ");
    scanf("%s", m.email);
    printf("Date de naissance (JJ/MM/AAAA): ");
    scanf("%s", m.birth_date);
    printf("Genre: ");
    scanf("%s", m.gender);
    printf("Taille (cm): ");
    scanf("%f", &m.height);
    printf("Poids (kg): ");
    scanf("%f", &m.weight);
    printf("Type d'abonnement: ");
    scanf("%s", m.subscription_type);
    printf("Duree d'abonnement: ");
    scanf("%s", m.subscription_duration);
    printf("Programme: ");
    scanf("%s", m.program);
    printf("Username: ");
    scanf("%s", m.username);
    printf("Password: ");
    scanf("%s", m.password);
    printf("Confirmer password: ");
    scanf("%s", m.confirm_password);
    
    return m;
}

void afficher_membre_fichier(membre m, FILE *file)
{
    fprintf(file, "=== FICHE MEMBRE ===\n");
    fprintf(file, "ID: %s\n", m.id_membre);
    fprintf(file, "Nom complet: %s %s\n", m.first_name, m.last_name);
    fprintf(file, "Adresse: %s\n", m.address);
    fprintf(file, "Telephone: %s\n", m.phone);
    fprintf(file, "Email: %s\n", m.email);
    fprintf(file, "Date de naissance: %s\n", m.birth_date);
    fprintf(file, "Genre: %s\n", m.gender);
    fprintf(file, "Taille: %.2f cm\n", m.height);
    fprintf(file, "Poids: %.2f kg\n", m.weight);
    fprintf(file, "Type d'abonnement: %s\n", m.subscription_type);
    fprintf(file, "Duree d'abonnement: %s\n", m.subscription_duration);
    fprintf(file, "Programme: %s\n", m.program);
    fprintf(file, "Username: %s\n", m.username);
    fprintf(file, "========================\n");
}

void menu_ajouter()
{
    char filename[] = "membres.txt";
    membre nouveau_membre;
    
    printf("\n=== AJOUT D'UN MEMBRE ===\n");
    nouveau_membre = saisir_membre();
    
    if(ajouter(filename, nouveau_membre)) {
        printf("\nSUCCES: Membre ajoute avec succes!\n");
        
        FILE *visualisation = fopen("ajout_membre.txt", "w");
        if(visualisation != NULL) {
            afficher_membre_fichier(nouveau_membre, visualisation);
            fclose(visualisation);
            printf("Fichier de visualisation cree: 'ajout_membre.txt'\n");
        }
    } else {
        printf("\nERREUR: Impossible d'ajouter le membre!\n");
    }
}

void menu_modifier()
{
    char filename[] = "membres.txt";
    char id_recherche[50];
    membre ancien_membre, nouveau_membre;
    
    printf("\n=== MODIFICATION D'UN MEMBRE ===\n");
    
    printf("ID du membre a modifier: ");
    scanf("%s", id_recherche);
    
    ancien_membre = chercher(filename, id_recherche);
    
    if(strlen(ancien_membre.id_membre) == 0) {
        printf("ERREUR: Membre avec ID '%s' non trouve.\n", id_recherche);
        return;
    }
    
    printf("\n--- ANCIENNES INFORMATIONS ---\n");
    printf("ID: %s\n", ancien_membre.id_membre);
    printf("Nom: %s %s\n", ancien_membre.first_name, ancien_membre.last_name);
    printf("Email: %s\n", ancien_membre.email);
    printf("Telephone: %s\n", ancien_membre.phone);
    printf("Programme: %s\n", ancien_membre.program);
    
    printf("\n--- NOUVELLES INFORMATIONS ---\n");
    nouveau_membre = saisir_membre();
    
    if(modifier(filename, id_recherche, nouveau_membre)) {
        printf("\nSUCCES: Membre modifie avec succes!\n");
        
        FILE *visualisation = fopen("modification_membre.txt", "w");
        if(visualisation != NULL) {
            fprintf(visualisation, "=== MODIFICATION EFFECTUEE ===\n\n");
            fprintf(visualisation, "--- ANCIENNES INFORMATIONS ---\n");
            afficher_membre_fichier(ancien_membre, visualisation);
            fprintf(visualisation, "\n--- NOUVELLES INFORMATIONS ---\n");
            afficher_membre_fichier(nouveau_membre, visualisation);
            fclose(visualisation);
            printf("Fichier de visualisation cree: 'modification_membre.txt'\n");
        }
    } else {
        printf("ERREUR: Impossible de modifier le membre.\n");
    }
}

void menu_supprimer()
{
    char filename[] = "membres.txt";
    char id_recherche[50];
    membre membre_a_supprimer;
    
    printf("\n=== SUPPRESSION D'UN MEMBRE ===\n");
    
    printf("ID du membre a supprimer: ");
    scanf("%s", id_recherche);
    
    // D'abord, rechercher le membre pour afficher ses informations
    membre_a_supprimer = chercher(filename, id_recherche);
    
    if(strlen(membre_a_supprimer.id_membre) == 0) {
        printf("ERREUR: Membre avec ID '%s' non trouve.\n", id_recherche);
        return;
    }
    
    // Afficher les informations du membre à supprimer
    printf("\n--- MEMBRE A SUPPRIMER ---\n");
    printf("ID: %s\n", membre_a_supprimer.id_membre);
    printf("Nom: %s %s\n", membre_a_supprimer.first_name, membre_a_supprimer.last_name);
    printf("Email: %s\n", membre_a_supprimer.email);
    printf("Telephone: %s\n", membre_a_supprimer.phone);
    printf("Programme: %s\n", membre_a_supprimer.program);
    
    // Demander confirmation
    char confirmation;
    printf("\nVoulez-vous vraiment supprimer ce membre? (o/n): ");
    scanf(" %c", &confirmation);
    
    if(confirmation == 'o' || confirmation == 'O') {
        if(supprimer(filename, id_recherche)) {
            printf("\nSUCCES: Membre supprime avec succes!\n");
            
            // Créer un fichier de confirmation de suppression
            FILE *visualisation = fopen("suppression_membre.txt", "w");
            if(visualisation != NULL) {
                fprintf(visualisation, "=== SUPPRESSION EFFECTUEE ===\n\n");
                fprintf(visualisation, "Membre supprime le: %s\n", __DATE__);
                fprintf(visualisation, "Heure: %s\n", __TIME__);
                fprintf(visualisation, "\n--- INFORMATIONS DU MEMBRE SUPPRIME ---\n");
                afficher_membre_fichier(membre_a_supprimer, visualisation);
                fclose(visualisation);
                printf("Fichier de confirmation cree: 'suppression_membre.txt'\n");
            }
        } else {
            printf("ERREUR: Impossible de supprimer le membre.\n");
        }
    } else {
        printf("Suppression annulee.\n");
    }
}

void menu_rechercher()
{
    char filename[] = "membres.txt";
    char id_recherche[50];
    membre membre_trouve;
    
    printf("\n=== RECHERCHE D'UN MEMBRE ===\n");
    
    printf("ID du membre a rechercher: ");
    scanf("%s", id_recherche);
    
    membre_trouve = chercher(filename, id_recherche);
    
    if(strlen(membre_trouve.id_membre) > 0) {
        printf("\n--- MEMBRE TROUVE ---\n");
        printf("ID: %s\n", membre_trouve.id_membre);
        printf("Nom: %s %s\n", membre_trouve.first_name, membre_trouve.last_name);
        printf("Email: %s\n", membre_trouve.email);
        printf("Telephone: %s\n", membre_trouve.phone);
        printf("Programme: %s\n", membre_trouve.program);
        printf("Type d'abonnement: %s\n", membre_trouve.subscription_type);
        printf("Duree: %s\n", membre_trouve.subscription_duration);
        
        // Créer un fichier de visualisation
        FILE *visualisation = fopen("recherche_membre.txt", "w");
        if(visualisation != NULL) {
            fprintf(visualisation, "=== RECHERCHE EFFECTUEE ===\n\n");
            afficher_membre_fichier(membre_trouve, visualisation);
            fclose(visualisation);
            printf("Fichier de visualisation cree: 'recherche_membre.txt'\n");
        }
    } else {
        printf("AUCUN RESULTAT: Membre avec ID '%s' non trouve.\n", id_recherche);
    }
}

int main()
{
    int choix;
    
    printf("************************************\n");
    printf("*  SYSTEME DE GESTION DES MEMBRES  *\n");
    printf("************************************\n");
    
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Ajouter un membre\n");
        printf("2. Modifier un membre\n");
        printf("3. Supprimer un membre\n");
        printf("4. Rechercher un membre\n");
        printf("5. Quitter\n");
        printf("Votre choix: ");
        scanf("%d", &choix);
        
        switch(choix) {
            case 1:
                menu_ajouter();
                break;
                
            case 2:
                menu_modifier();
                break;
                
            case 3:
                menu_supprimer();
                break;
                
            case 4:
                menu_rechercher();
                break;
                
            case 5:
                printf("\nAu revoir!\n");
                break;
                
            default:
                printf("Choix invalide!\n");
        }
        
    } while(choix != 5);
    
    return 0;
}
