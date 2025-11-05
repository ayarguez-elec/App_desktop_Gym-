#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H
typedef struct{
	char nom[50];
	int id_eq;
	char categorie[50];
	int qte;
	char etat[50];
	char condition[100];
	char dateresev[11];
}equipement;
int ajouter(char *filename, equipement e);
int modifier(char *filename, int id_eq, equipement nouv);
int supprimer(char *filename, int id);
equipement chercher(char *filename, int id, char nom[]);
void testerRechercheEquipement(char *filename, int id, char nom[]);
	
#endif
