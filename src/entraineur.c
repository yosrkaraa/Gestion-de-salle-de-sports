#include "entraineur.h"
#include <string.h>

int ajouter_entraineur(char * filename, entraineur e)
{
    FILE * f = fopen(filename, "a");
    if (f != NULL) {
        fprintf(f, "%d %s %s %s %d %c %s %s %d %s %s %s %s\n",
                e.id, e.nom, e.prenom, e.date_recrutement, e.age, e.sexe,
                e.centre, e.type_cours, e.statut, e.experience, e.diplome,
                e.disponibilite, e.telephone);
        fclose(f);
        return 1;
    }
    return 0;
}

int modifier_entraineur(char * filename, int id, entraineur nouv)
{
    int tr = 0;
    entraineur e;
    FILE * f  = fopen(filename, "r");
    FILE * f2 = fopen("nouv.txt", "w");
    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %29s %29s %14s %d %c %29s %19s %d %19s %19s %19s %19s\n",
                      &e.id, e.nom, e.prenom, e.date_recrutement, &e.age, &e.sexe,
                      e.centre, e.type_cours, &e.statut, e.experience, e.diplome,
                      e.disponibilite, e.telephone) != EOF)
        {
            if (e.id == id) {
                fprintf(f2, "%d %s %s %s %d %c %s %s %d %s %s %s %s\n",
                        nouv.id, nouv.nom, nouv.prenom, nouv.date_recrutement, nouv.age, nouv.sexe,
                        nouv.centre, nouv.type_cours, nouv.statut, nouv.experience, nouv.diplome,
                        nouv.disponibilite, nouv.telephone);
                tr = 1;
            } else {
                fprintf(f2, "%d %s %s %s %d %c %s %s %d %s %s %s %s\n",
                        e.id, e.nom, e.prenom, e.date_recrutement, e.age, e.sexe,
                        e.centre, e.type_cours, e.statut, e.experience, e.diplome,
                        e.disponibilite, e.telephone);
            }
        }
    }
    if (f)  fclose(f);
    if (f2) fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

int supprimer_entraineur(char * filename, int id)
{
    int tr = 0;
    entraineur e;
    FILE * f  = fopen(filename, "r");
    FILE * f2 = fopen("nouv.txt", "w");
    if (f != NULL && f2 != NULL) {
        while (fscanf(f, "%d %29s %29s %14s %d %c %29s %19s %d %19s %19s %19s %19s\n",
                      &e.id, e.nom, e.prenom, e.date_recrutement, &e.age, &e.sexe,
                      e.centre, e.type_cours, &e.statut, e.experience, e.diplome,
                      e.disponibilite, e.telephone) != EOF)
        {
            if (e.id == id) tr = 1;
            else fprintf(f2, "%d %s %s %s %d %c %s %s %d %s %s %s %s\n",
                        e.id, e.nom, e.prenom, e.date_recrutement, e.age, e.sexe,
                        e.centre, e.type_cours, e.statut, e.experience, e.diplome,
                        e.disponibilite, e.telephone);
        }
    }
    if (f)  fclose(f);
    if (f2) fclose(f2);
    remove(filename);
    rename("nouv.txt", filename);
    return tr;
}

entraineur chercher_entraineur(char * filename, int id)
{
    entraineur e;
    int tr = 0;
    FILE * f = fopen(filename, "r");
    if (f != NULL) {
        while (tr == 0 && fscanf(f, "%d %29s %29s %14s %d %c %29s %19s %d %19s %19s %19s %19s\n",
                                 &e.id, e.nom, e.prenom, e.date_recrutement, &e.age, &e.sexe,
                                 e.centre, e.type_cours, &e.statut, e.experience, e.diplome,
                                 e.disponibilite, e.telephone) != EOF)
        {
            if (e.id == id) tr = 1;
        }
        fclose(f);
    }
    if (tr == 0) e.id = -1;
    return e;
}

void afficher_entraineurs(void)
{
    FILE * f = fopen("entraineurs.txt", "r");
    if (!f) { printf("Aucun entraineur.\n"); return; }
    entraineur e;
    while (fscanf(f, "%d %29s %29s %14s %d %c %29s %19s %d %19s %19s %19s %19s\n",
                  &e.id, e.nom, e.prenom, e.date_recrutement, &e.age, &e.sexe,
                  e.centre, e.type_cours, &e.statut, e.experience, e.diplome,
                  e.disponibilite, e.telephone) != EOF)
    {
        printf("#%d | %s %s | %c | %d | %s | %s | %d | %s | %s | %s | %s\n",
               e.id, e.nom, e.prenom, e.sexe, e.age, e.centre, e.type_cours,
               e.statut, e.experience, e.diplome, e.disponibilite, e.telephone);
    }
    fclose(f);
}

int inscrire_cours(char * filename, inscription_cours ic)
{
    FILE * f = fopen(filename, "a");
    if (!f) return 0;
    fprintf(f, "%d %s %s %s %d\n",
            ic.id, ic.nom, ic.cours, ic.date_voulue, ic.heure);
    fclose(f);
    return 1;
}

int reserver_equipement(char * filename, reservation_equip re)
{
    FILE * f = fopen(filename, "a");
    if (!f) return 0;
    fprintf(f, "%d %s %s %d %s %s %d\n",
            re.id, re.cours, re.date_resa, re.heure, re.centre, re.equipement, re.quantite);
    fclose(f);
    return 1;
}
