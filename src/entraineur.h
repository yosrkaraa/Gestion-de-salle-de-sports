#ifndef ENTRAINEUR_H_INCLUDED
#define ENTRAINEUR_H_INCLUDED
#include <stdio.h>

typedef struct {
    int  id;
    char nom[30];
    char prenom[30];
    char date_recrutement[15];
    int  age;
    char sexe;
    char centre[30];
    char type_cours[20];
    int  statut;
    char experience[20];
    char diplome[20];
    char disponibilite[20];
    char telephone[20];
} entraineur;

typedef struct {
    int  id;
    char nom[30];
    char cours[30];
    char date_voulue[15];
    int  heure;
} inscription_cours;

typedef struct {
    int  id;
    char cours[30];
    char date_resa[15];
    int  heure;
    char centre[30];
    char equipement[30];
    int  quantite;
} reservation_equip;

int         ajouter_entraineur   (char *filename, entraineur e);
int         modifier_entraineur  (char *filename, int id, entraineur nouv);
int         supprimer_entraineur (char *filename, int id);
entraineur  chercher_entraineur  (char *filename, int id);
void        afficher_entraineurs (GtkWidget *liste);

int         inscrire_cours       (char *filename, inscription_cours ic);
int         reserver_equipement  (char *filename, reservation_equip re);

#endif
