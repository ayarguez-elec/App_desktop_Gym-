#ifndef EVENT_H
#define EVENT_H

typedef struct {
    char id_event[50];
    char name[50];
    char date[20];
    char time[10];
    char location[50];
    char description[200];
    int participants;
} Event;

// Prototypes des fonctions
int ajouter_event(char *filename, Event e);
int modifier_event(char *filename, char *id_event, Event new_event);
int supprimer_event(char *filename, char *id_event);
Event chercher_event(char *filename, char *id_event);

#endif

