#ifndef _MEMBRE_H_
#define _MEMBRE_H_

#include <gtk/gtk.h>

typedef struct 
{
    int ID;
    char nom[50];
    char prenom[50];
    
    int jour;
    int mois;
    int annee;
    
    int age;
    char sexe[15];
    float poids;
    float taille;
    
    char maladie[100]; 
    char adresse[100];
    char email[100];
    char centre[50]; 
    
    char type_abonnement[30]; 
} Membre;

int ajouter_membre(Membre m, char *filename);

#endif
