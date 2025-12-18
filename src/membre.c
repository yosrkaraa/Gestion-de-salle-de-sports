#include "membre.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ajouter_membre(Membre m, char *filename)
{
    FILE *f;
    f = fopen(filename, "a"); 

    if (f != NULL)
    {
        fprintf(f, "%d %s %s %d/%d/%d %d %s %.2f %.2f %s %s %s %s %s\n",
                m.ID, 
                m.nom, 
                m.prenom, 
                m.jour, m.mois, m.annee,
                m.age, 
                m.sexe, 
                m.poids, 
                m.taille, 
                m.maladie, 
                m.adresse, 
                m.email, 
                m.centre,
                m.type_abonnement);
        
        fclose(f);
        return 1;
    }
    return 0;
}


