#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "event.h"

int main()
{
    int choix;
    char filename[] = "events.txt";
    Event e, res;
    char id[50];

    do
    {
        printf("\n===== MENU GESTION DES EVENEMENTS =====\n");
        printf("1. Ajouter un evenement\n");
        printf("2. Modifier un evenement\n");
        printf("3. Supprimer un evenement\n");
        printf("4. Chercher un evenement\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        getchar(); // pour nettoyer le buffer

        switch (choix)
        {
        case 1:
            printf("ID : ");
            scanf("%s", e.id_event);
            printf("Nom : ");
            scanf("%s", e.name);
            printf("Date (jj/mm/aaaa) : ");
            scanf("%s", e.date);
            printf("Heure : ");
            scanf("%s", e.time);
            printf("Lieu : ");
            scanf("%s", e.location);
            printf("Description : ");
            scanf("%s", e.description);
            printf("Participants : ");
            scanf("%d", &e.participants);

            if (ajouter_event(filename, e))
                printf("✅ Evenement ajouté avec succès.\n");
            else
                printf("❌ Erreur lors de l'ajout.\n");
            break;

        case 2:
            printf("ID de l'evenement à modifier : ");
            scanf("%s", id);
            printf("Nouvel ID : ");
            scanf("%s", e.id_event);
            printf("Nouveau Nom : ");
            scanf("%s", e.name);
            printf("Nouvelle Date : ");
            scanf("%s", e.date);
            printf("Nouvelle Heure : ");
            scanf("%s", e.time);
            printf("Nouveau Lieu : ");
            scanf("%s", e.location);
            printf("Nouvelle Description : ");
            scanf("%s", e.description);
            printf("Nouveau nombre de participants : ");
            scanf("%d", &e.participants);

            if (modifier_event(filename, id, e))
                printf("✅ Modification réussie.\n");
            else
                printf("❌ Evenement introuvable.\n");
            break;

        case 3:
            printf("ID de l'evenement à supprimer : ");
            scanf("%s", id);
            if (supprimer_event(filename, id))
                printf("✅ Evenement supprimé avec succès.\n");
            else
                printf("❌ Evenement introuvable.\n");
            break;

        case 4:
            printf("ID de l'evenement à chercher : ");
            scanf("%s", id);
            res = chercher_event(filename, id);
            if (strcmp(res.id_event, "") == 0)
                printf("❌ Aucun evenement trouvé.\n");
            else
            {
                printf("\n--- Evenement trouvé ---\n");
                printf("ID : %s\nNom : %s\nDate : %s\nHeure : %s\nLieu : %s\nDescription : %s\nParticipants : %d\n",
                       res.id_event, res.name, res.date, res.time, res.location, res.description, res.participants);
            }
            break;

        case 0:
            printf("👋 Fin du programme.\n");
            break;

        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}

