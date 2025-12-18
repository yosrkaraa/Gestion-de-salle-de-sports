#include <gtk/gtk.h>
#include "callbacks.h"
#include "interface.h"
#include "membre.h"
#include "entraineur.h"
#include <string.h>
#include <stdlib.h>
#include "support.h"
#include <errno.h>
#include <ctype.h>


static void membres_treeview_init(GtkWidget *treeview);
static void remplir_treeview_membres(GtkWidget *treeview);

enum
{
    MEM_COL_ID,
    MEM_COL_NOM,
    MEM_COL_PRENOM,
    MEM_COL_AGE,
    MEM_COL_EMAIL,
    MEM_COL_CENTRE,
    MEM_COL_ABONNEMENT,
    MEM_N_COLS
};


static void membres_treeview_init(GtkWidget *treeview)
{
    GtkCellRenderer   *renderer;
    GtkTreeViewColumn *column;
    GtkListStore      *store;
    GList             *cols;

    if (!treeview) return;

    cols = gtk_tree_view_get_columns(GTK_TREE_VIEW(treeview));
    if (cols != NULL)
    {
        g_list_free(cols);
        return;
    }
    g_list_free(cols);

    store = gtk_list_store_new(
        MEM_N_COLS,
        G_TYPE_STRING, /* ID */
        G_TYPE_STRING, /* Nom */
        G_TYPE_STRING, /* Prenom */
        G_TYPE_INT,    /* Age */
        G_TYPE_STRING, /* Email */
        G_TYPE_STRING, /* Centre */
        G_TYPE_STRING  /* Abonnement */
    );

    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", MEM_COL_ID, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", MEM_COL_NOM, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Prénom", renderer, "text", MEM_COL_PRENOM, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Âge", renderer, "text", MEM_COL_AGE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Email", renderer, "text", MEM_COL_EMAIL, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Centre", renderer, "text", MEM_COL_CENTRE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Abonnement", renderer, "text", MEM_COL_ABONNEMENT, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
}

void remplir_treeview_membres(GtkWidget *treeview)
{
    GtkListStore *store;
    GtkTreeIter iter;
    FILE *f;
    char line[512];

    if (!treeview) return;

    membres_treeview_init(treeview);

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
    if (!store) return;

    gtk_list_store_clear(store);

    f = fopen("membre.txt", "r");
    if (!f) return;

    while (fgets(line, sizeof(line), f))
    {
        char id[30], nom[30], prenom[30];
        char sexe[5], maladie[50], adresse[100];
        char email[100], centre[10], abonnement[30];
        int jour, mois, annee, age;
        float poids, taille;

        if (line[0] == '\n' || line[0] == '#')
            continue;

        if (sscanf(line,
            "%29[^;];%29[^;];%29[^;];%d;%d;%d;%d;%4[^;];%f;%f;%49[^;];%99[^;];%99[^;];%9[^;];%29[^\n]",
            id,
            nom,
            prenom,
            &jour,
            &mois,
            &annee,
            &age,
            sexe,
            &poids,
            &taille,
            maladie,
            adresse,
            email,
            centre,
            abonnement) != 15)
        {
            continue;
        }

        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
            MEM_COL_ID, id,
            MEM_COL_NOM, nom,
            MEM_COL_PRENOM, prenom,
            MEM_COL_AGE, age,
            MEM_COL_EMAIL, email,
            MEM_COL_CENTRE, centre,
            MEM_COL_ABONNEMENT, abonnement,
            -1);
    }

    fclose(f);
}


GtkWidget* lookup_widget(GtkWidget *widget, const gchar *widget_name);

#define MEMBRE_FILE "membre.txt"
#define EXPORT_CSV  "membres_export.csv"

/* petite fonction: affiche dialog */
static void show_info(GtkWidget *parent, GtkMessageType type, const char *fmt, ...)
{
    va_list ap;
    char msg[512];

    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);

    GtkWidget *dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                           GTK_DIALOG_MODAL,
                                           type,
                                           GTK_BUTTONS_OK,
                                           "%s", msg);
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
}

/* CSV: ajoute des guillemets si besoin */
static void csv_write_field(FILE *out, const char *s)
{
    const char *p;
    int need_quotes = 0;

    if (!s) s = "";

    for (p = s; *p; p++)
    {
        if (*p == ';' || *p == ',' || *p == '"' || *p == '\n')
        {
            need_quotes = 1;
            break;
        }
    }

    if (!need_quotes)
    {
        fputs(s, out);
        return;
    }

    fputc('"', out);
    for (p = s; *p; p++)
    {
        if (*p == '"')
            fputc('"', out);   /* escape quote */
        fputc(*p, out);
    }
    fputc('"', out);
}


/*hethi zeditehaelyoum */
void write_percent(FILE *csv, const char *label, float value)
{
    char buf[20];
    sprintf(buf, "%.2f", value);

    // استبدال . بـ ,
    for (int i = 0; buf[i]; i++)
        if (buf[i] == '.')
            buf[i] = ',';

    fprintf(csv, "%s;%s %%\n", label, buf);
}






char statut_modif[16] = "";   /* "actif" ou "inactif" */



static void open_url(const char *url)
{
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "xdg-open '%s' >/dev/null 2>&1 &", url);
    system(cmd);
}


#define MAX_TEMP_STR 100
static GtkWidget *win_admin      = NULL;
static GtkWidget *win_entraineur = NULL;
static GtkWidget *win_membre     = NULL;

#define RESERVATION_FILE "reservation.txt"

#include <unistd.h>

static FILE *open_reservation_file(GtkWidget *parent)
{
    const char *paths[] = {
        "reservation.txt",
        "src/reservation.txt",
        "../src/reservation.txt",
        NULL
    };

    char *cwd = g_get_current_dir();
    g_print("[DEBUG] CWD = %s\n", cwd);

    for (int i = 0; paths[i] != NULL; ++i)
    {
        g_print("[DEBUG] Test: %s\n", paths[i]);

        if (access(paths[i], R_OK) == 0)
            g_print("[DEBUG] access OK (lisible)\n");
        else
            g_print("[DEBUG] access FAIL: %s\n", g_strerror(errno));

        FILE *f = fopen(paths[i], "r");
        if (f)
        {
            g_print("[DEBUG] fopen OK sur: %s\n", paths[i]);
            g_free(cwd);
            return f;
        }
        g_print("[DEBUG] fopen FAIL sur %s: %s\n", paths[i], g_strerror(errno));
    }

    GtkWidget *dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                           GTK_DIALOG_MODAL,
                                           GTK_MESSAGE_ERROR,
                                           GTK_BUTTONS_OK,
                                           "Impossible d’ouvrir reservation.txt\n"
                                           "Dossier courant: %s\n"
                                           "Chemins testés: reservation.txt, src/reservation.txt, ../src/reservation.txt",
                                           cwd);
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    g_free(cwd);
    return NULL;
}


    enum {
    RES_COL_ID = 0,
    RES_COL_COURS,
    RES_COL_DATE,
    RES_COL_HEURE,
    RES_COL_CENTRE,
    RES_COL_EQUIPEMENT,
    RES_COL_QTE,
    RES_COL_SALLE,
    RES_N_COLS
};

static void reservations_treeview_init(GtkWidget *treeview)
{
    GtkCellRenderer   *renderer;
    GtkTreeViewColumn *column;
    GtkListStore      *store;
    GList             *cols;

    if (!treeview) return;

    cols = gtk_tree_view_get_columns(GTK_TREE_VIEW(treeview));
    if (cols != NULL) {
        g_list_free(cols);
        return;
    }
    g_list_free(cols);

    store = gtk_list_store_new(RES_N_COLS,
                               G_TYPE_STRING, /* id (موجود في model) */
                               G_TYPE_STRING, /* cours */
                               G_TYPE_STRING, /* date */
                               G_TYPE_STRING, /* heure */
                               G_TYPE_STRING, /* centre */
                               G_TYPE_STRING, /* equipement */
                               G_TYPE_INT,    /* qte */
                               G_TYPE_STRING  /* salle */
    );

    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);

    /* IMPORTANT: ما نزيدوش colonne ID */

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Cours", renderer, "text", RES_COL_COURS, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Date", renderer, "text", RES_COL_DATE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Heure", renderer, "text", RES_COL_HEURE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Centre", renderer, "text", RES_COL_CENTRE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Équipement", renderer, "text", RES_COL_EQUIPEMENT, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Quantité", renderer, "text", RES_COL_QTE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("Salle", renderer, "text", RES_COL_SALLE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
}

void remplir_treeview_reservations(GtkWidget *treeview)
{
    GtkListStore *store;
    GtkTreeIter   iter;
    GtkWidget    *parent;
    FILE         *f;
    char          line[512];

    if (!treeview) return;

    parent = gtk_widget_get_toplevel(treeview);

    reservations_treeview_init(treeview);

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
    if (!store) return;

    gtk_list_store_clear(store);

    /* إذا تحب استعمل open_res_file() هنا */
    f = fopen(RESERVATION_FILE, "r");
    if (!f)
    {
        GtkWidget *dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                               GTK_DIALOG_MODAL,
                                               GTK_MESSAGE_ERROR,
                                               GTK_BUTTONS_OK,
                                               "Impossible d’ouvrir %s", RESERVATION_FILE);
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    while (fgets(line, sizeof(line), f))
    {
        char id[50], cours[50], date[30], heure[30], centre[50], equip[60], salle[60];
        int qte;

        if (line[0] == '\n' || line[0] == '\r' || line[0] == '#')
            continue;

        if (sscanf(line,
                   " %49[^;];%49[^;];%29[^;];%29[^;];%49[^;];%59[^;];%d;%59[^\n\r]",
                   id, cours, date, heure, centre, equip, &qte, salle) != 8)
            continue;

        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           RES_COL_ID, id,              /* يبقى مخزّن */
                           RES_COL_COURS, cours,
                           RES_COL_DATE, date,
                           RES_COL_HEURE, heure,
                           RES_COL_CENTRE, centre,
                           RES_COL_EQUIPEMENT, equip,
                           RES_COL_QTE, qte,
                           RES_COL_SALLE, salle,
                           -1);
    }

    fclose(f);
}





enum
{
    COLI_COURS,
    COLI_DATE,
    COLI_HEURE,
    COLI_CENTRE,
    COLI_SALLE,
    NB_COLI_COURS
};

void
afficher_inscriptions_cours(GtkWidget *treeview)
{
    GtkListStore      *store;
    GtkTreeIter        iter;
    GtkCellRenderer   *renderer;
    GtkTreeViewColumn *column;

    FILE *f;
    char ligne[256];

    char id[32];
    char cour[64];
    int  j, m, a, h;
    char centre[32];
    char salle[64];

    char date_str[16];
    char heure_str[16];

    /* ---------- Récupérer le modèle existant ---------- */
    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));

    if (store == NULL)
    {
        /* ===== Création des colonnes (une seule fois) ===== */

        /* Cours */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes(
                        "Cours", renderer, "text", COLI_COURS, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

        /* Date */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes(
                        "Date", renderer, "text", COLI_DATE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

        /* Heure */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes(
                        "Heure", renderer, "text", COLI_HEURE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

        /* Centre */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes(
                        "Centre", renderer, "text", COLI_CENTRE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

        /* Salle */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes(
                        "Salle", renderer, "text", COLI_SALLE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

        /* Modèle : cinq colonnes texte */
        store = gtk_list_store_new(NB_COLI_COURS,
                                   G_TYPE_STRING, /* cours  */
                                   G_TYPE_STRING, /* date   */
                                   G_TYPE_STRING, /* heure  */
                                   G_TYPE_STRING, /* centre */
                                   G_TYPE_STRING  /* salle  */);

        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview),
                                GTK_TREE_MODEL(store));
        g_object_unref(store);
    }
    else
    {
        /* vider l’ancien contenu */
        gtk_list_store_clear(store);
    }

    /* ---------- Lecture du fichier inscription cours.txt ---------- */
    f = fopen("inscription_cours.txt", "r");   /* adapte le nom si besoin */
    if (!f)
        return;

    while (fgets(ligne, sizeof(ligne), f))
    {
        /* on ignore les lignes vides */
        if (ligne[0] == '\n' || ligne[0] == '\r')
            continue;

        /* Format attendu :
           id;cour;j;m;a;h;centre;salle
           ex : 050505;Natation;5;5;2024;7;B;salle 2
        */
        if (sscanf(ligne,
                   " %31[^;];%63[^;];%d;%d;%d;%d;%31[^;];%63[^\n]",
                   id, cour, &j, &m, &a, &h, centre, salle) == 8 )
        {
            snprintf(date_str,  sizeof(date_str),  "%02d/%02d/%04d", j, m, a);
            snprintf(heure_str, sizeof(heure_str), "%02d:00",        h);

            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                               COLI_COURS,  cour,
                               COLI_DATE,   date_str,
                               COLI_HEURE,  heure_str,
                               COLI_CENTRE, centre,
                               COLI_SALLE,  salle,
                               -1);
        }
    }

    fclose(f);
}





typedef struct {
    int total;
    int nbF;
    int nbM;
    int nbActifs;
    int nbInactifs;

    int nbCentreA;
    int nbCentreB;
    int nbCentreC;
    int nbCentreD;
    int nbCentreE;
    int nbCentreF;

    int nbMatin;
    int nbApresMidi;
    int nbSoir;
    int nbTousLesJours;
    int nbWeekEnd;
    int nbLundiVendredi;
} StatsEntraineur;

/* Prototype de la fonction de calcul */

static void calculer_stats_entraineurs(StatsEntraineur *st)
{
    FILE *f;
    char ligne[512];

    if (!st)
        return;

    /* Mettre tous les compteurs à 0 */
    memset(st, 0, sizeof(*st));

    f = fopen("entraineur.txt", "r");
    if (!f) {
        g_print("Erreur : impossible d'ouvrir entraineur.txt\n");
        return;
    }

    while (fgets(ligne, sizeof(ligne), f)) {
        /* Ignorer les lignes de log */
        if (strncmp(ligne, "Entraineur", 10) == 0)
            continue;

        /* Découper la ligne par ';' */
        char *id        = strtok(ligne, ";");
        char *nom       = strtok(NULL, ";");
        char *prenom    = strtok(NULL, ";");
        char *jj        = strtok(NULL, ";");
        char *mm        = strtok(NULL, ";");
        char *aa        = strtok(NULL, ";");
        char *age       = strtok(NULL, ";");
        char *sexe      = strtok(NULL, ";");
        char *centre    = strtok(NULL, ";");
        char *typec     = strtok(NULL, ";");
        char *dispo     = strtok(NULL, ";");
        char *statut    = strtok(NULL, ";");
        char *exp       = strtok(NULL, ";");
        char *diplome   = strtok(NULL, ";");
        char *tel       = strtok(NULL, ";\n");

        if (!id || !sexe || !centre || !dispo || !statut)
            continue;

        st->total++;

        /* Sexe */
        if (sexe[0] == 'F' || sexe[0] == 'f')
            st->nbF++;
        else if (sexe[0] == 'M' || sexe[0] == 'm')
            st->nbM++;

        /* Statut */
        g_strstrip(statut);  /* enlève espaces / \n */
        if (g_strcmp0(statut, "Actif") == 0 || g_strcmp0(statut, "actif") == 0)
            st->nbActifs++;
        else if (g_strcmp0(statut, "Inactif") == 0 || g_strcmp0(statut, "inactif") == 0)
            st->nbInactifs++;

        /* Centre (A,B,C,...) -> tu utilises une lettre pour le centre) */
        if (centre && centre[0] != '\0') {
            switch (centre[0]) {
            case 'A': st->nbCentreA++; break;
            case 'B': st->nbCentreB++; break;
            case 'C': st->nbCentreC++; break;
            case 'D': st->nbCentreD++; break;
            case 'E': st->nbCentreE++; break;
            case 'F': st->nbCentreF++; break;
            default: break;
            }
        }

        /* Disponibilité */
        if (dispo) {
            g_strstrip(dispo); /* supprime espaces et \n */

            if (g_strcmp0(dispo, "Matin") == 0)
                st->nbMatin++;
            else if (g_strcmp0(dispo, "Après-midi") == 0 ||
                     g_strcmp0(dispo, "Apres-midi") == 0)
                st->nbApresMidi++;
            else if (g_strcmp0(dispo, "Soir") == 0)
                st->nbSoir++;
            else if (g_strcmp0(dispo, "Tous les jours") == 0)
                st->nbTousLesJours++;
            else if (g_strcmp0(dispo, "Week-end") == 0 ||
                     g_strcmp0(dispo, "Weekend") == 0)
                st->nbWeekEnd++;
            else if (g_strcmp0(dispo, "Lundi - Vendredi") == 0 ||
                     g_strcmp0(dispo, "Lundi – Vendredi") == 0)
                st->nbLundiVendredi++;
        }
    }

    fclose(f);
}






enum
{
    COL_ID,
    COL_NOM,
    COL_PRENOM,
    COL_CENTRE,
    COL_TYPE,
    COL_DISPO,
    COL_STATUT,
    NB_COLONNES
};

void afficher_entraineurs(GtkWidget *liste)
{
    GtkCellRenderer   *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter        iter;
    GtkListStore      *store = NULL;

    FILE *f;
    char ligne[512];

    char id[30], nom[30], prenom[30];
    char centre[20], type[30], dispo[30], statut[10];

    /* récupérer modèle existant */
    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));

    /* 1ère fois : créer les colonnes */
    if (store == NULL)
    {
        /* ID */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("ID",
                            renderer, "text", COL_ID, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        /* Nom */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("Nom",
                            renderer, "text", COL_NOM, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        /* Prénom */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("Prénom",
                            renderer, "text", COL_PRENOM, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        /* Centre */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("Centre",
                            renderer, "text", COL_CENTRE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        /* Type */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("Type",
                            renderer, "text", COL_TYPE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        /* Dispo */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("Dispo",
                            renderer, "text", COL_DISPO, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        /* Statut */
        renderer = gtk_cell_renderer_text_new();
        column   = gtk_tree_view_column_new_with_attributes("Statut",
                            renderer, "text", COL_STATUT, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

    /* créer modèle vide */
    store = gtk_list_store_new(NB_COLONNES,
                               G_TYPE_STRING,  // ID
                               G_TYPE_STRING,  // Nom
                               G_TYPE_STRING,  // Prénom
                               G_TYPE_STRING,  // Centre
                               G_TYPE_STRING,  // Type
                               G_TYPE_STRING,  // Dispo
                               G_TYPE_STRING); // Statut

    f = fopen("entraineur.txt", "r");
    if (f == NULL)
    {
        gtk_tree_view_set_model(GTK_TREE_VIEW(liste),
                                GTK_TREE_MODEL(store));
        g_object_unref(store);
        return;
    }

    /* lecture ligne par ligne, séparation par ';' */
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        /* 
           format du fichier :
           id;nom;prenom;jour;mois;annee;age;sexe;centre;type;dispo;statut;exp;diplome;tel
           => on garde : id, nom, prenom, centre, type, dispo, statut
        */
        if (sscanf(ligne,
                   "%29[^;];%29[^;];%29[^;];"      /* id;nom;prenom */
                   "%*[^;];%*[^;];%*[^;];"        /* jour;mois;annee (ignorés) */
                   "%*[^;];%*[^;];"               /* age;sexe (ignorés) */
                   "%19[^;];"                     /* centre (9ème champ)  */
                   "%29[^;];"                     /* type   (10ème)       */
                   "%29[^;];"                     /* dispo  (11ème)       */
                   "%9[^;];"                      /* statut (12ème)       */
                   "%*[^;];%*[^;];%*[^;\n]\n",    /* exp;diplome;tel (ignorés) */
                   id, nom, prenom,
                   centre, type, dispo, statut) == 7)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                               COL_ID,     id,
                               COL_NOM,    nom,
                               COL_PRENOM, prenom,
                               COL_CENTRE, centre,
                               COL_TYPE,   type,
                               COL_DISPO,  dispo,
                               COL_STATUT, statut,
                               -1);
        }
        /* sinon : ligne log / vide → on l’ignore */
    }

    fclose(f);

    gtk_tree_view_set_model(GTK_TREE_VIEW(liste),
                            GTK_TREE_MODEL(store));
    g_object_unref(store);
}







void on_YKbuttonajouter_clicked (GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id, *entry_nom, *entry_prenom, *entry_adress, *entry_email;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age, *spin_poids, *spin_taille;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_annuel, *check_tri, *check_mensuel;
    GtkWidget *combo_centre, *combo_maladie;
    GtkWidget *parent_window;

    gint jour, mois, annee, age;
    gdouble poids, taille;

    const gchar *id, *nom, *prenom, *adress, *email;
    const gchar *sexe;
    const gchar *abonnement;

    gchar *centre, *maladie;

    FILE *f;
    int i;
    char line[512];
    char file_id[64];
    gboolean ok_write = FALSE;

    /* Fenêtre parente pour les dialogs */
    parent_window = gtk_widget_get_toplevel(GTK_WIDGET(button));

    /* Récupération widgets (IDs Glade) */
    entry_id     = lookup_widget(GTK_WIDGET(button), "YKentryID");
    entry_nom    = lookup_widget(GTK_WIDGET(button), "YKentrynom");
    entry_prenom = lookup_widget(GTK_WIDGET(button), "YKentrypr__nom");
    entry_adress = lookup_widget(GTK_WIDGET(button), "YKentryadress");
    entry_email  = lookup_widget(GTK_WIDGET(button), "YKentryemail");

    spin_jour   = lookup_widget(GTK_WIDGET(button), "YKspinbuttonjour");
    spin_mois   = lookup_widget(GTK_WIDGET(button), "YKspinbuttonmois");
    spin_annee  = lookup_widget(GTK_WIDGET(button), "YKspinbuttonann");
    spin_age    = lookup_widget(GTK_WIDGET(button), "YKspinbuttonage");
    spin_poids  = lookup_widget(GTK_WIDGET(button), "YKspinbuttonpoids");
    spin_taille = lookup_widget(GTK_WIDGET(button), "YKspinbuttontaille");

    radio_f = lookup_widget(GTK_WIDGET(button), "YKradiobuttonf");
    radio_m = lookup_widget(GTK_WIDGET(button), "YKradiobuttonm");

    combo_maladie = lookup_widget(GTK_WIDGET(button), "YKcomboboxmaladie");
    combo_centre  = lookup_widget(GTK_WIDGET(button), "YKcomboboxcentre");

    check_annuel  = lookup_widget(GTK_WIDGET(button), "YKcheckbuttonannuel");
    check_tri     = lookup_widget(GTK_WIDGET(button), "YKcheckbuttontri");
    check_mensuel = lookup_widget(GTK_WIDGET(button), "YKcheckbuttonmensuel");

    /* Lecture valeurs */
    id     = gtk_entry_get_text(GTK_ENTRY(entry_id));
    nom    = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    prenom = gtk_entry_get_text(GTK_ENTRY(entry_prenom));
    adress = gtk_entry_get_text(GTK_ENTRY(entry_adress));
    email  = gtk_entry_get_text(GTK_ENTRY(entry_email));

    jour  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    mois  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    age   = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_age));

    poids  = gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin_poids));
    taille = gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin_taille));

    /* ============= 1) ID obligatoire + uniquement chiffres ============= */
    if (id == NULL || *id == '\0')
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : ID obligatoire !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    for (i = 0; id[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(id[i]))
        {
            GtkWidget *d = gtk_message_dialog_new(
                GTK_WINDOW(parent_window),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : l'ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
            return;
        }
    }

    /* ============= 2) Nom/Prénom obligatoires ============= */
    if (nom == NULL || *nom == '\0' || prenom == NULL || *prenom == '\0')
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : Nom et Prénom sont obligatoires !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* ============= 3) Email obligatoire + contient '@' ============= */
    if (email == NULL || *email == '\0' || strchr(email, '@') == NULL)
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : Email invalide (ex: nom@domaine.com) !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* ============= 4) Vérifier que l'ID n'existe pas déjà ============= */
    f = fopen("membre.txt", "r");
    if (f != NULL)
    {
        while (fgets(line, sizeof(line), f))
        {
            if (sscanf(line, "%63[^;];", file_id) == 1)
            {
                if (strcmp(file_id, id) == 0)
                {
                    fclose(f);
                    GtkWidget *d = gtk_message_dialog_new(
                        GTK_WINDOW(parent_window),
                        GTK_DIALOG_MODAL,
                        GTK_MESSAGE_ERROR,
                        GTK_BUTTONS_OK,
                        "Erreur : ID existe déjà !");
                    gtk_dialog_run(GTK_DIALOG(d));
                    gtk_widget_destroy(d);
                    return;
                }
            }
        }
        fclose(f);
    }

    /* ============= 5) Abonnement : exiger 1 seul choix ============= */
    {
        int a = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_annuel));
        int t = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_tri));
        int m = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_mensuel));
        int nb = a + t + m;

        if (nb == 0)
        {
            GtkWidget *d = gtk_message_dialog_new(
                GTK_WINDOW(parent_window),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : Choisir un type d'abonnement !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
            return;
        }
        if (nb > 1)
        {
            GtkWidget *d = gtk_message_dialog_new(
                GTK_WINDOW(parent_window),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : Choisir un seul abonnement (pas plusieurs) !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
            return;
        }

        if (a) abonnement = "Annuel";
        else if (t) abonnement = "Trimestriel";
        else abonnement = "Mensuel";
    }

    /* ============= 6) Boîte de confirmation ============= */
    {
        GtkWidget *q = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_QUESTION,
            GTK_BUTTONS_YES_NO,
            "Voulez-vous vraiment ajouter ce membre ?");
        gint rep = gtk_dialog_run(GTK_DIALOG(q));
        gtk_widget_destroy(q);

        if (rep != GTK_RESPONSE_YES)
            return;
    }

    /* ============= Récupération des autres champs ============= */

    /* Sexe */
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_f)))
        sexe = "F";
    else
        sexe = "M";

    /* Combos (texte alloué -> g_free après) */
    maladie = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_maladie));
    centre  = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_centre));

    /* ============= Écriture dans le fichier ============= */
    f = fopen("membre.txt", "a");
    if (f != NULL)
    {
        /* Format : id;nom;prenom;jour;mois;annee;age;sexe;poids;taille;maladie;adress;email;centre;abonnement */
        fprintf(f,
                "%s;%s;%s;%02d;%02d;%04d;%d;%s;%.2f;%.2f;%s;%s;%s;%s;%s\n",
                id, nom, prenom,
                jour, mois, annee,
                age, sexe,
                poids, taille,
                maladie ? maladie : "",
                adress  ? adress  : "",
                email   ? email   : "",
                centre  ? centre  : "",
                abonnement);
        fclose(f);
        ok_write = TRUE;
    }

    if (maladie) g_free(maladie);
    if (centre)  g_free(centre);

    /* ============= 7) Message de succès / erreur ============= */
    if (ok_write)
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Membre ajouté avec succès.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
    else
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : impossible d'enregistrer le membre.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
}



void on_YKbuttonAnnuler_clicked(GtkWidget *object, gpointer user_data)
{
    (void)user_data;

    /* Reset complet du formulaire Membre (YK...) */
    GtkWidget *entry_id     = lookup_widget(object, "YKentryID");
    GtkWidget *entry_nom    = lookup_widget(object, "YKentrynom");
    GtkWidget *entry_prenom = lookup_widget(object, "YKentrypr__nom");
    GtkWidget *entry_adress = lookup_widget(object, "YKentryadress");
    GtkWidget *entry_email  = lookup_widget(object, "YKentryemail");

    GtkWidget *spin_jour    = lookup_widget(object, "YKspinbuttonjour");
    GtkWidget *spin_mois    = lookup_widget(object, "YKspinbuttonmois");
    GtkWidget *spin_annee   = lookup_widget(object, "YKspinbuttonann");
    GtkWidget *spin_age     = lookup_widget(object, "YKspinbuttonage");
    GtkWidget *spin_poids   = lookup_widget(object, "YKspinbuttonpoids");
    GtkWidget *spin_taille  = lookup_widget(object, "YKspinbuttontaille");

    GtkWidget *radio_f      = lookup_widget(object, "YKradiobuttonf");
    GtkWidget *radio_m      = lookup_widget(object, "YKradiobuttonm");

    GtkWidget *combo_maladie= lookup_widget(object, "YKcomboboxmaladie");
    GtkWidget *combo_centre = lookup_widget(object, "YKcomboboxcentre");

    GtkWidget *check_annuel = lookup_widget(object, "YKcheckbuttonannuel");
    GtkWidget *check_tri    = lookup_widget(object, "YKcheckbuttontri");
    GtkWidget *check_mensuel= lookup_widget(object, "YKcheckbuttonmensuel");

    if (entry_id)     gtk_entry_set_text(GTK_ENTRY(entry_id), "");
    if (entry_nom)    gtk_entry_set_text(GTK_ENTRY(entry_nom), "");
    if (entry_prenom) gtk_entry_set_text(GTK_ENTRY(entry_prenom), "");
    if (entry_adress) gtk_entry_set_text(GTK_ENTRY(entry_adress), "");
    if (entry_email)  gtk_entry_set_text(GTK_ENTRY(entry_email), "");

    if (spin_jour)   gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), 1);
    if (spin_mois)   gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), 1);
    if (spin_annee)  gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 1990);
    if (spin_age)    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age), 18);
    if (spin_poids)  gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_poids), 0);
    if (spin_taille) gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_taille), 0);

    if (radio_f) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), TRUE);
    if (radio_m) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);

    if (combo_maladie) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie), 0);
    if (combo_centre)  gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 0);

    if (check_annuel)  gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_annuel), FALSE);
    if (check_tri)     gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_tri), FALSE);
    if (check_mensuel) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_mensuel), FALSE);

    if (entry_id) gtk_widget_grab_focus(entry_id);
}




void
on_YKbuttoned_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *entry_id, *entry_nom, *entry_prenom, *entry_adress, *entry_email;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *spin_poids, *spin_taille;
    GtkWidget *combo_maladie, *combo_centre;
    GtkWidget *check_annuel, *check_tri, *check_mensuel;
    GtkWidget *parent, *dlg;

    /* nouvelles valeurs */
    const gchar *id;
    const gchar *nom, *prenom, *adress, *email;
    int jour, mois, annee, age;
    float poids, taille;
    const gchar *maladie, *centre, *abonnement;

    /* anciennes valeurs */
    char oid[30], onom[30], oprenom[30], oadress[100], oemail[100];
    char omaladie[50], ocentre[10], oabonnement[20], osexe[5];
    int ojour, omois, oannee, oage;
    float opoids, otaille;

    FILE *f, *ftmp;
    char ligne[512];
    int trouve = 0;

    parent = gtk_widget_get_toplevel(GTK_WIDGET(button));

    /* lookup widgets */
    entry_id     = lookup_widget(GTK_WIDGET(button), "ykentryid");
    entry_nom    = lookup_widget(GTK_WIDGET(button), "ykentrynom");
    entry_prenom = lookup_widget(GTK_WIDGET(button), "ykentryprenom");
    entry_adress = lookup_widget(GTK_WIDGET(button), "ykentryadress");
    entry_email  = lookup_widget(GTK_WIDGET(button), "ykentryemail");

    spin_jour   = lookup_widget(GTK_WIDGET(button), "ykspinbuttonjour");
    spin_mois   = lookup_widget(GTK_WIDGET(button), "ykspinbuttonmois");
    spin_annee  = lookup_widget(GTK_WIDGET(button), "ykspinbuttonannee");
    spin_age    = lookup_widget(GTK_WIDGET(button), "ykspinbuttonage");
    spin_poids  = lookup_widget(GTK_WIDGET(button), "ykspinbuttonpoids");
    spin_taille = lookup_widget(GTK_WIDGET(button), "ykspinbuttontaille");

    combo_maladie = lookup_widget(GTK_WIDGET(button), "ykcomboboxmaladie");
    combo_centre  = lookup_widget(GTK_WIDGET(button), "ykcomboboxcentre");

    check_annuel  = lookup_widget(GTK_WIDGET(button), "ykcheckbuttonannuel");
    check_tri     = lookup_widget(GTK_WIDGET(button), "ykcheckbuttontri");
    check_mensuel = lookup_widget(GTK_WIDGET(button), "ykcheckbuttonmensuel");

    if (!entry_id) return;

    /* lire nouvelles valeurs */
    id      = gtk_entry_get_text(GTK_ENTRY(entry_id));
    nom     = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    prenom = gtk_entry_get_text(GTK_ENTRY(entry_prenom));
    adress = gtk_entry_get_text(GTK_ENTRY(entry_adress));
    email  = gtk_entry_get_text(GTK_ENTRY(entry_email));

    jour  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    mois  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    age   = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_age));

    poids  = gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin_poids));
    taille = gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin_taille));

    maladie = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_maladie));
    centre  = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_centre));

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_annuel)))
        abonnement = "Annuel";
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_tri)))
        abonnement = "Trimestriel";
    else
        abonnement = "Mensuel";

    /* ouvrir fichiers */
    f = fopen("membre.txt", "r");
    ftmp = fopen("tmp.txt", "w");

    if (!f || !ftmp)
        return;

    while (fgets(ligne, sizeof(ligne), f))
    {
        sscanf(ligne,
            "%29[^;];%29[^;];%29[^;];%d;%d;%d;%d;%4[^;];%f;%f;%49[^;];%99[^;];%99[^;];%9[^;];%19[^\n]",
            oid, onom, oprenom,
            &ojour, &omois, &oannee,
            &oage, osexe,
            &opoids, &otaille,
            omaladie, oadress, oemail,
            ocentre, oabonnement);

        if (strcmp(oid, id) == 0)
        {
            trouve = 1;

            /* vérifier si rien n'a changé */
            if (strcmp(onom, nom) == 0 &&
                strcmp(oprenom, prenom) == 0 &&
                strcmp(oadress, adress) == 0 &&
                strcmp(oemail, email) == 0 &&
                ojour == jour && omois == mois && oannee == annee &&
                oage == age && opoids == poids && otaille == taille &&
                strcmp(omaladie, maladie) == 0 &&
                strcmp(ocentre, centre) == 0 &&
                strcmp(oabonnement, abonnement) == 0)
            {
                dlg = gtk_message_dialog_new(
                    GTK_WINDOW(parent),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_QUESTION,
                    GTK_BUTTONS_YES_NO,
                    "Rien n’a changé.\nVoulez-vous continuer ?");
                gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
                gtk_widget_destroy(dlg);

                if (rep != GTK_RESPONSE_YES)
                {
                    fclose(f);
                    fclose(ftmp);
                    remove("tmp.txt");
                    return;
                }
            }

            fprintf(ftmp,
                "%s;%s;%s;%02d;%02d;%04d;%d;%s;%.2f;%.2f;%s;%s;%s;%s;%s\n",
                id, nom, prenom,
                jour, mois, annee,
                age, osexe,
                poids, taille,
                maladie, adress, email,
                centre, abonnement);
        }
        else
            fputs(ligne, ftmp);
    }

    fclose(f);
    fclose(ftmp);

    if (!trouve)
    {
        remove("tmp.txt");
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Membre non trouvé !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    remove("membre.txt");
    rename("tmp.txt", "membre.txt");

    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Modification effectuée avec succès.");
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
}




void
on_Ykbuttonann_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *entry_id, *entry_nom, *entry_prenom, *entry_adress, *entry_email;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age, *spin_poids, *spin_taille;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *combo_poids, *combo_maladie, *combo_centre;
    GtkWidget *check_annuel, *check_tri, *check_mensuel;

    GtkWidget *parent;
    GtkWidget *dlg;
    gint rep;

    (void)user_data;

    parent = gtk_widget_get_toplevel(GTK_WIDGET(button));

    /* ========== Boîte de confirmation ========== */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment annuler et vider le formulaire ?"
    );
    rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
        return;

    /* ===== Récupérer les widgets ===== */
    entry_id     = lookup_widget(GTK_WIDGET(button), "ykentryid");
    entry_nom    = lookup_widget(GTK_WIDGET(button), "ykentrynom");
    entry_prenom = lookup_widget(GTK_WIDGET(button), "ykentryprenom");
    entry_adress = lookup_widget(GTK_WIDGET(button), "ykentryadress");
    entry_email  = lookup_widget(GTK_WIDGET(button), "ykentryemail");

    spin_jour   = lookup_widget(GTK_WIDGET(button), "ykspinbuttonjour");
    spin_mois   = lookup_widget(GTK_WIDGET(button), "ykspinbuttonmois");
    spin_annee  = lookup_widget(GTK_WIDGET(button), "ykspinbuttonannee");
    spin_age    = lookup_widget(GTK_WIDGET(button), "ykspinbuttonage");
    spin_poids  = lookup_widget(GTK_WIDGET(button), "ykspinbuttonpoids");
    spin_taille = lookup_widget(GTK_WIDGET(button), "ykspinbuttontaille");

    radio_f = lookup_widget(GTK_WIDGET(button), "ykradiobuttonf");
    radio_m = lookup_widget(GTK_WIDGET(button), "ykradiobuttonm");

    combo_poids   = lookup_widget(GTK_WIDGET(button), "ykcomboboxpoids");
    combo_maladie = lookup_widget(GTK_WIDGET(button), "ykcomboboxmaladie");
    combo_centre  = lookup_widget(GTK_WIDGET(button), "ykcomboboxcentre");

    check_annuel  = lookup_widget(GTK_WIDGET(button), "ykcheckbuttonannuel");
    check_tri     = lookup_widget(GTK_WIDGET(button), "ykcheckbuttontri");
    check_mensuel = lookup_widget(GTK_WIDGET(button), "ykcheckbuttonmensuel");

    /* ===== Vider / réinitialiser ===== */
    if (entry_id)     gtk_entry_set_text(GTK_ENTRY(entry_id), "");
    if (entry_nom)    gtk_entry_set_text(GTK_ENTRY(entry_nom), "");
    if (entry_prenom) gtk_entry_set_text(GTK_ENTRY(entry_prenom), "");
    if (entry_adress) gtk_entry_set_text(GTK_ENTRY(entry_adress), "");
    if (entry_email)  gtk_entry_set_text(GTK_ENTRY(entry_email), "");

    if (spin_jour)   gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), 1);
    if (spin_mois)   gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), 1);
    if (spin_annee)  gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2025);
    if (spin_age)    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age), 18);
    if (spin_poids)  gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_poids), 0);
    if (spin_taille) gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_taille), 0);

    if (radio_f) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), FALSE);
    if (radio_m) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);

    if (combo_poids)   gtk_combo_box_set_active(GTK_COMBO_BOX(combo_poids), -1);
    if (combo_maladie) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie), -1);
    if (combo_centre)  gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);

    if (check_annuel)  gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_annuel), FALSE);
    if (check_tri)     gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_tri), FALSE);
    if (check_mensuel) gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_mensuel), FALSE);

    if (entry_id) gtk_widget_grab_focus(entry_id);

}



void
on_YKbuttonsupprimer_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *entry_id;
    GtkWidget *parent;
    GtkWidget *dlg;
    const gchar *id_rech;
    char ligne[512];
    char old_id[30];
    int supprime = 0;
    FILE *f, *ft;
    int i;

    parent   = gtk_widget_get_toplevel(GTK_WIDGET(button));
    entry_id = lookup_widget(GTK_WIDGET(button), "YKentryidentifiant");
    if (!entry_id)
        return;

    id_rech = gtk_entry_get_text(GTK_ENTRY(entry_id));

    /* ID obligatoire */
    if (id_rech == NULL || *id_rech == '\0')
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
            "Erreur : ID obligatoire !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ID chiffres */
    for (i = 0; id_rech[i]; i++)
    {
        if (!g_ascii_isdigit(id_rech[i]))
        {
            dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Erreur : ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(dlg));
            gtk_widget_destroy(dlg);
            return;
        }
    }

    /* Confirmation */
    dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
        GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment supprimer ce membre ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
        return;

    /* Suppression */
    f  = fopen("membre.txt", "r");
    ft = fopen("membre_tmp.txt", "w");
    if (!f || !ft)
    {
        if (f) fclose(f);
        if (ft) fclose(ft);
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
            "Erreur : impossible d'ouvrir les fichiers.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    while (fgets(ligne, sizeof(ligne), f))
    {
        if (sscanf(ligne, "%29[^;];", old_id) == 1 &&
            strcmp(old_id, id_rech) == 0)
        {
            supprime = 1;
            continue; /* skip */
        }
        fputs(ligne, ft);
    }

    fclose(f);
    fclose(ft);

    remove("membre.txt");
    rename("membre_tmp.txt", "membre.txt");

    if (supprime)
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
            "Membre supprimé avec succès.");
    }
    else
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Membre introuvable !");
    }
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
}

void
on_YKbuttonraf_clicked                 (GtkButton       *button,
                                        gpointer         user_data)
{

}



void
on_buttonenregistrer_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_buttonconnecter_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{

}




void
on_SMbuttonajouter_clicked(GtkWidget *button, gpointer user_data)

{
    GtkWidget *entry_id, *entry_nom, *entry_prenom;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *entry_exp, *entry_diplome, *entry_tel;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_actif, *check_inactif;
    GtkWidget *combo_centre, *combo_type, *combo_dispo;
    GtkWidget *parent_window;

    gint jour, mois, annee, age;
    const gchar *id, *nom, *prenom, *exp, *diplome, *tel;
    const gchar *sexe, *statut;
    gchar *centre, *type, *dispo;
    FILE *f;

    int i;
    char line[512];
    char file_id[64];
    gboolean ok_write = FALSE;

    /* Fenêtre parente pour les dialogs */
    parent_window = gtk_widget_get_toplevel(button);

    entry_id      = lookup_widget(button, "SMentryid");
    entry_nom     = lookup_widget(button, "SMentrynom");
    entry_prenom  = lookup_widget(button, "SMentryprenom");
    spin_jour     = lookup_widget(button, "SMspinbuttonjour");
    spin_mois     = lookup_widget(button, "SMspinbuttonmois");
    spin_annee    = lookup_widget(button, "SMspinbuttonannee");
    spin_age      = lookup_widget(button, "SMspinbuttonage");
    entry_exp     = lookup_widget(button, "SMentryexp");
    entry_diplome = lookup_widget(button, "SMentrydiplome");
    entry_tel     = lookup_widget(button, "SMentrytel");
    radio_f       = lookup_widget(button, "SMradiobuttonf");
    radio_m       = lookup_widget(button, "SMradiobuttonm");
    check_actif   = lookup_widget(button, "SMcheckbuttonactif");
    check_inactif = lookup_widget(button, "SMcheckbuttoninactif");
    combo_centre  = lookup_widget(button, "SMcomboboxcentre");
    combo_type    = lookup_widget(button, "SMcomboboxtype");
    combo_dispo   = lookup_widget(button, "SMcomboboxdispo");

    id       = gtk_entry_get_text(GTK_ENTRY(entry_id));
    nom      = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    prenom   = gtk_entry_get_text(GTK_ENTRY(entry_prenom));
    exp      = gtk_entry_get_text(GTK_ENTRY(entry_exp));
    diplome  = gtk_entry_get_text(GTK_ENTRY(entry_diplome));
    tel      = gtk_entry_get_text(GTK_ENTRY(entry_tel));

    jour  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    mois  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    age   = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_age));

    /* ============= 1) ID obligatoire + uniquement chiffres ============= */
    if (id == NULL || *id == '\0')
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : ID obligatoire !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    for (i = 0; id[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(id[i]))
        {
            GtkWidget *d = gtk_message_dialog_new(
                GTK_WINDOW(parent_window),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : l'ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
            return;
        }
    }

    /* ===== 2) Téléphone : chiffres uniquement S'IL est saisi (pas obligatoire) ===== */
    if (tel != NULL && *tel != '\0')
    {
        for (i = 0; tel[i] != '\0'; ++i)
        {
            if (!g_ascii_isdigit(tel[i]))
            {
                GtkWidget *d = gtk_message_dialog_new(
                    GTK_WINDOW(parent_window),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_ERROR,
                    GTK_BUTTONS_OK,
                    "Erreur : le téléphone doit contenir uniquement des chiffres !");
                gtk_dialog_run(GTK_DIALOG(d));
                gtk_widget_destroy(d);
                return;
            }
        }
    }

    /* ============= 3) Vérifier que l'ID n'existe pas déjà ============= */
    f = fopen("entraineur.txt", "r");
    if (f != NULL)
    {
        while (fgets(line, sizeof(line), f))
        {
            if (sscanf(line, "%63[^;];", file_id) == 1)
            {
                if (strcmp(file_id, id) == 0)
                {
                    fclose(f);
                    GtkWidget *d = gtk_message_dialog_new(
                        GTK_WINDOW(parent_window),
                        GTK_DIALOG_MODAL,
                        GTK_MESSAGE_ERROR,
                        GTK_BUTTONS_OK,
                        "Erreur : ID existe déjà !");
                    gtk_dialog_run(GTK_DIALOG(d));
                    gtk_widget_destroy(d);
                    return;
                }
            }
        }
        fclose(f);
    }

    /* ============= 4) Boîte de confirmation ============= */
    GtkWidget *q = gtk_message_dialog_new(
        GTK_WINDOW(parent_window),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment ajouter cet entraineur ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(q));
    gtk_widget_destroy(q);

    if (rep != GTK_RESPONSE_YES)
    {
        /* l'utilisateur a annulé */
        return;
    }

    /* ============= Récupération des autres champs ============= */

    /* Sexe */
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_f)))
        sexe = "F";
    else
        sexe = "M";

    /* Statut */
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_actif)))
        statut = "Actif";
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_inactif)))
        statut = "Inactif";
    else
        statut = "Inconnu";

    centre = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_centre));
    type   = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_type));
    dispo  = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_dispo));

    /* ============= Écriture dans le fichier ============= */
    f = fopen("entraineur.txt", "a");
    if (f != NULL)
    {
        fprintf(f,
                "%s;%s;%s;%02d;%02d;%04d;%d;%s;%s;%s;%s;%s;%s;%s;%s\n",
                id, nom, prenom,
                jour, mois, annee,
                age, sexe,
                centre ? centre : "",
                type   ? type   : "",
                dispo  ? dispo  : "",
                statut,
                exp, diplome, tel ? tel : "");
        fclose(f);
        ok_write = TRUE;
    }

    if (centre) g_free(centre);
    if (type)   g_free(type);
    if (dispo)  g_free(dispo);

    /* ============= 5) Message de succès / erreur ============= */
    if (ok_write)
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Entraineur ajouté avec succès.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
    else
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent_window),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : impossible d'enregistrer l'entraineur.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
}



void
on_SMbuttonannuler_clicked(GtkWidget *button, gpointer user_data)
{
    GtkWidget *parent_window;
    GtkWidget *dialog;
    gint       rep;

    GtkWidget *entry_id, *entry_nom, *entry_prenom;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *entry_exp, *entry_diplome, *entry_tel;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_actif, *check_inactif;
    GtkWidget *combo_centre, *combo_type, *combo_dispo;

    parent_window = gtk_widget_get_toplevel(button);

    dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                    GTK_DIALOG_MODAL,
                                    GTK_MESSAGE_QUESTION,
                                    GTK_BUTTONS_YES_NO,
                                    "Voulez-vous vraiment annuler l'ajout de cet entraineur ?");
    rep = gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);

    /* si l'utilisateur ne confirme pas, on ne fait rien */
    if (rep != GTK_RESPONSE_YES)
        return;

    /* récupérer les widgets du formulaire */
    entry_id      = lookup_widget(button, "SMentryid");
    entry_nom     = lookup_widget(button, "SMentrynom");
    entry_prenom  = lookup_widget(button, "SMentryprenom");
    spin_jour     = lookup_widget(button, "SMspinbuttonjour");
    spin_mois     = lookup_widget(button, "SMspinbuttonmois");
    spin_annee    = lookup_widget(button, "SMspinbuttonannee");
    spin_age      = lookup_widget(button, "SMspinbuttonage");
    entry_exp     = lookup_widget(button, "SMentryexp");
    entry_diplome = lookup_widget(button, "SMentrydiplome");
    entry_tel     = lookup_widget(button, "SMentrytel");
    radio_f       = lookup_widget(button, "SMradiobuttonf");
    radio_m       = lookup_widget(button, "SMradiobuttonm");
    check_actif   = lookup_widget(button, "SMcheckbuttonactif");
    check_inactif = lookup_widget(button, "SMcheckbuttoninactif");
    combo_centre  = lookup_widget(button, "SMcomboboxcentre");
    combo_type    = lookup_widget(button, "SMcomboboxtype");
    combo_dispo   = lookup_widget(button, "SMcomboboxdispo");

    /* vider / réinitialiser les champs */
    gtk_entry_set_text(GTK_ENTRY(entry_id), "");
    gtk_entry_set_text(GTK_ENTRY(entry_nom), "");
    gtk_entry_set_text(GTK_ENTRY(entry_prenom), "");
    gtk_entry_set_text(GTK_ENTRY(entry_exp), "");
    gtk_entry_set_text(GTK_ENTRY(entry_diplome), "");
    gtk_entry_set_text(GTK_ENTRY(entry_tel), "");

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2000);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age), 18);

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_actif), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inactif), FALSE);

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), -1);

    /* si à la place tu veux fermer la fenêtre :
       gtk_widget_destroy(parent_window);
    */
}






void
on_smbuttonmodifier_clicked            (GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id, *entry_nom, *entry_prenom;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *entry_exp, *entry_diplome, *entry_tel;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_actif, *check_inactif;
    GtkWidget *combo_centre, *combo_type, *combo_dispo;

    char id[30], nom[30], prenom[30];
    char sexe[10];
    char centre[20], type[30], dispo[30], statut[10];
    char exp[50], diplome[50], tel[30];
    int j, m, a, age;
    int i;

    /* pour lecture ancienne ligne */
    char old_id[30], old_nom[30], old_prenom[30];
    char old_sexe[10];
    char old_centre[20], old_type[30], old_dispo[30], old_statut[10];
    char old_exp[50], old_diplome[50], old_tel[30];
    int old_j, old_m, old_a, old_age;
    int existe = 0, change = 0;

    FILE *f, *ft;
    char ligne[256];
    int modifie = 0;

    GtkWidget *parent = gtk_widget_get_toplevel(button);
    GtkWidget *dlg;

    /* widgets */
    entry_id      = lookup_widget(button, "smentryid");
    entry_nom     = lookup_widget(button, "smentrynom");
    entry_prenom  = lookup_widget(button, "smentryprenom");
    spin_jour     = lookup_widget(button, "smspinbuttonjour");
    spin_mois     = lookup_widget(button, "smspinbuttonmois");
    spin_annee    = lookup_widget(button, "smspinbuttonannee");
    spin_age      = lookup_widget(button, "smspinbuttonage");
    entry_exp     = lookup_widget(button, "smentryexp");
    entry_diplome = lookup_widget(button, "smentrydiplome");
    entry_tel     = lookup_widget(button, "smentrytele");
    radio_f       = lookup_widget(button, "smradiobuttonf");
    radio_m       = lookup_widget(button, "smradiobuttonm");
    check_actif   = lookup_widget(button, "smcheckbuttonactif");
    check_inactif = lookup_widget(button, "smcheckbuttoninactif");
    combo_centre  = lookup_widget(button, "smcomboboxcentre");
    combo_type    = lookup_widget(button, "smcomboboxtype");
    combo_dispo   = lookup_widget(button, "smcomboboxdispo");

    /* lire interface */
    strncpy(id, gtk_entry_get_text(GTK_ENTRY(entry_id)), sizeof(id)-1);
    id[sizeof(id)-1] = '\0';
    if (id[0] == '\0')
        return;

    strncpy(nom, gtk_entry_get_text(GTK_ENTRY(entry_nom)), sizeof(nom)-1);
    nom[sizeof(nom)-1] = '\0';

    strncpy(prenom, gtk_entry_get_text(GTK_ENTRY(entry_prenom)), sizeof(prenom)-1);
    prenom[sizeof(prenom)-1] = '\0';

    j   = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    m   = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    a   = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    age = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_age));

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_f)))
        strcpy(sexe, "F");
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_m)))
        strcpy(sexe, "M");
    else
        sexe[0] = '\0';

    /* centre, type, dispo */
    {
        gchar *tmp;
        tmp = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_centre));
        if (tmp) { strncpy(centre, tmp, sizeof(centre)-1); centre[sizeof(centre)-1]='\0'; g_free(tmp); }
        else centre[0]='\0';

        tmp = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_type));
        if (tmp) { strncpy(type, tmp, sizeof(type)-1); type[sizeof(type)-1]='\0'; g_free(tmp); }
        else type[0]='\0';

        tmp = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_dispo));
        if (tmp) { strncpy(dispo, tmp, sizeof(dispo)-1); dispo[sizeof(dispo)-1]='\0'; g_free(tmp); }
        else dispo[0]='\0';
    }

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_actif)))
        strcpy(statut, "Actif");
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_inactif)))
        strcpy(statut, "Inactif");
    else
        statut[0] = '\0';

    strncpy(exp, gtk_entry_get_text(GTK_ENTRY(entry_exp)), sizeof(exp)-1);
    exp[sizeof(exp)-1] = '\0';

    strncpy(diplome, gtk_entry_get_text(GTK_ENTRY(entry_diplome)), sizeof(diplome)-1);
    diplome[sizeof(diplome)-1] = '\0';

    strncpy(tel, gtk_entry_get_text(GTK_ENTRY(entry_tel)), sizeof(tel)-1);
    tel[sizeof(tel)-1] = '\0';

    /* === Téléphone : que des chiffres s'il est saisi === */
    if (tel[0] != '\0')
    {
        for (i = 0; tel[i] != '\0'; ++i)
        {
            if (!g_ascii_isdigit(tel[i]))
            {
                dlg = gtk_message_dialog_new(
                    GTK_WINDOW(parent),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_ERROR,
                    GTK_BUTTONS_OK,
                    "Erreur : le téléphone doit contenir uniquement des chiffres !");
                gtk_dialog_run(GTK_DIALOG(dlg));
                gtk_widget_destroy(dlg);
                return;
            }
        }
    }

    /* ===== 1) Vérifier si l'ID existe et si les données changent ===== */
    f = fopen("entraineur.txt", "r");
    if (f != NULL)
    {
        while (fgets(ligne, sizeof(ligne), f) != NULL)
        {
            if (strncmp(ligne, "Entraineur", 10) == 0)
                continue;

            if (sscanf(ligne,
                       "%29[^;];%29[^;];%29[^;];%d;%d;%d;%d;%9[^;];%19[^;];%29[^;];%29[^;];%9[^;];%49[^;];%49[^;];%29[^;\n]",
                       old_id, old_nom, old_prenom,
                       &old_j, &old_m, &old_a, &old_age,
                       old_sexe, old_centre, old_type, old_dispo, old_statut,
                       old_exp, old_diplome, old_tel) >= 12)
            {
                if (strcmp(old_id, id) == 0)
                {
                    existe = 1;

                    /* comparer les champs */
                    if (strcmp(old_nom,      nom)      != 0 ||
                        strcmp(old_prenom,   prenom)   != 0 ||
                        old_j   != j || old_m != m || old_a != a ||
                        old_age != age ||
                        strcmp(old_sexe,     sexe)     != 0 ||
                        strcmp(old_centre,   centre)   != 0 ||
                        strcmp(old_type,     type)     != 0 ||
                        strcmp(old_dispo,    dispo)    != 0 ||
                        strcmp(old_statut,   statut)   != 0 ||
                        strcmp(old_exp,      exp)      != 0 ||
                        strcmp(old_diplome,  diplome)  != 0 ||
                        strcmp(old_tel,      tel)      != 0)
                    {
                        change = 1;
                    }
                    break;
                }
            }
        }
        fclose(f);
    }

    if (!existe)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Aucun entraineur avec cet ID.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    if (!change)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Aucune modification à appliquer.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ===== 2) Confirmation avant modification ===== */
    GtkWidget *q = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment modifier cet entraineur ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(q));
    gtk_widget_destroy(q);

    if (rep != GTK_RESPONSE_YES)
        return;

    /* ===== 3) Réécrire le fichier avec les nouvelles valeurs ===== */
    f  = fopen("entraineur.txt", "r");
    ft = fopen("entraineur_tmp.txt", "w");
    if (!f || !ft)
    {
        if (f)  fclose(f);
        if (ft) fclose(ft);
        return;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        if (strncmp(ligne, "Entraineur", 10) == 0)
        {
            fputs(ligne, ft);
            continue;
        }

        int n = sscanf(ligne, "%29[^;];", old_id);

        if (n == 1 && strcmp(old_id, id) == 0)
        {
            fprintf(ft,
                    "%s;%s;%s;%02d;%02d;%04d;%d;%s;%s;%s;%s;%s;%s;%s;%s\n",
                    id, nom, prenom,
                    j, m, a,
                    age, sexe,
                    centre, type, dispo, statut,
                    exp, diplome, tel);
            modifie = 1;
        }
        else
        {
            fputs(ligne, ft);
        }
    }

    fclose(f);
    fclose(ft);

    remove("entraineur.txt");
    rename("entraineur_tmp.txt", "entraineur.txt");

    if (modifie)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_DESTROY_WITH_PARENT,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Entraineur modifié avec succès.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
    }
    else
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_DESTROY_WITH_PARENT,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Aucun entraineur avec cet ID.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
    }
}




void
on_smbuttonrechercher_clicked          (GtkWidget *button, gpointer user_data)

{
    /* ---- Widgets ---- */
    GtkWidget *entry_id, *entry_nom, *entry_prenom;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *entry_exp, *entry_diplome, *entry_tel;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_actif, *check_inactif;
    GtkWidget *combo_centre, *combo_type, *combo_dispo;
    GtkWidget *parent, *dlg;

    /* ---- Variables données ---- */
    const gchar *id_rech;
    char id[30], nom[30], prenom[30];
    char sexe[10];
    char centre[20], type[30], dispo[30], statut[10];
    char exp[50], diplome[50], tel[30];
    int j = 1, m = 1, a = 2000, age = 0;
    int trouve = 0;
    FILE *f;
    char ligne[256];
    int i;

    parent        = gtk_widget_get_toplevel(button);
    entry_id      = lookup_widget(button, "smentryid");
    entry_nom     = lookup_widget(button, "smentrynom");
    entry_prenom  = lookup_widget(button, "smentryprenom");
    spin_jour     = lookup_widget(button, "smspinbuttonjour");
    spin_mois     = lookup_widget(button, "smspinbuttonmois");
    spin_annee    = lookup_widget(button, "smspinbuttonannee");
    spin_age      = lookup_widget(button, "smspinbuttonage");
    entry_exp     = lookup_widget(button, "smentryexp");
    entry_diplome = lookup_widget(button, "smentrydiplome");
    entry_tel     = lookup_widget(button, "smentrytele");
    radio_f       = lookup_widget(button, "smradiobuttonf");
    radio_m       = lookup_widget(button, "smradiobuttonm");
    check_actif   = lookup_widget(button, "smcheckbuttonactif");
    check_inactif = lookup_widget(button, "smcheckbuttoninactif");
    combo_centre  = lookup_widget(button, "smcomboboxcentre");
    combo_type    = lookup_widget(button, "smcomboboxtype");
    combo_dispo   = lookup_widget(button, "smcomboboxdispo");

    if (!entry_id)
        return;

    /* ---- Lire l'ID saisi ---- */
    id_rech = gtk_entry_get_text(GTK_ENTRY(entry_id));
    if (!id_rech)
        id_rech = "";

    /* Si vide → on ne fait rien */
    if (*id_rech == '\0')
        return;

    /* ID doit être numérique */
    for (i = 0; id_rech[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(id_rech[i]))
        {
            dlg = gtk_message_dialog_new(
                GTK_WINDOW(parent),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : l'ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(dlg));
            gtk_widget_destroy(dlg);
            return;
        }
    }

    /* ---- Chercher dans le fichier ---- */
    f = fopen("entraineur.txt", "r");
    if (f != NULL)
    {
        while (fgets(ligne, sizeof(ligne), f) != NULL)
        {
            if (strncmp(ligne, "Entraineur", 10) == 0)
                continue;

            if (sscanf(ligne,
                       "%29[^;];%29[^;];%29[^;];%d;%d;%d;%d;%9[^;];%19[^;];%29[^;];%29[^;];%9[^;];%49[^;];%49[^;];%29[^;\n]",
                       id, nom, prenom,
                       &j, &m, &a, &age,
                       sexe, centre, type, dispo, statut,
                       exp, diplome, tel) >= 12)
            {
                if (strcmp(id, id_rech) == 0)
                {
                    trouve = 1;
                    break;
                }
            }
        }
        fclose(f);
    }

    /* ---- Si NON trouvé : message + vider tous les champs ---- */
    if (!trouve)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "ID non trouvée !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);

        /* vider tous les champs du formulaire */
        gtk_entry_set_text(GTK_ENTRY(entry_id),      "");
        gtk_entry_set_text(GTK_ENTRY(entry_nom),     "");
        gtk_entry_set_text(GTK_ENTRY(entry_prenom),  "");
        gtk_entry_set_text(GTK_ENTRY(entry_exp),     "");
        gtk_entry_set_text(GTK_ENTRY(entry_diplome), "");
        gtk_entry_set_text(GTK_ENTRY(entry_tel),     "");

        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour),  1);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois),  1);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2025);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age),   1);

        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), FALSE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_actif),   FALSE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inactif), FALSE);

        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type),   -1);
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo),  -1);

        gtk_widget_grab_focus(entry_id);
        return;
    }

    /* ---- Entraineur trouvé : demander confirmation ---- */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_YES_NO,
        "Entraineur trouvé.\nVoulez-vous continuer ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
        return;

    /* ---- Remplir automatiquement tous les champs ---- */

    gtk_entry_set_text(GTK_ENTRY(entry_nom),     nom);
    gtk_entry_set_text(GTK_ENTRY(entry_prenom),  prenom);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour),  j);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois),  m);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), a);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age),   age);
    gtk_entry_set_text(GTK_ENTRY(entry_exp),     exp);
    gtk_entry_set_text(GTK_ENTRY(entry_diplome), diplome);
    gtk_entry_set_text(GTK_ENTRY(entry_tel),     tel);

    /* Sexe */
    if (strcmp(sexe, "F") == 0)
    {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), TRUE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);
    }
    else
    {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), FALSE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), TRUE);
    }

    /* Statut */
    if (g_ascii_strcasecmp(statut, "Actif") == 0)
    {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_actif), TRUE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inactif), FALSE);
    }
    else
    {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_actif), FALSE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inactif), TRUE);
    }

    /* Centre A..F */
    if      (strcmp(centre, "A") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 0);
    else if (strcmp(centre, "B") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 1);
    else if (strcmp(centre, "C") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 2);
    else if (strcmp(centre, "D") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 3);
    else if (strcmp(centre, "E") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 4);
    else if (strcmp(centre, "F") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), 5);
    else                               gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);

    /* Type de cours */
    if      (strcmp(type, "gymnastique") == 0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), 0);
    else if (strcmp(type, "box") == 0 || strcmp(type, "boxe") == 0)
                                               gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), 1);
    else if (strcmp(type, "cardio") == 0)      gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), 2);
    else if (strcmp(type, "fitness") == 0)     gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), 3);
    else if (strcmp(type, "grit") == 0)        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), 4);
    else                                       gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), -1);

    /* Disponibilité */
    if      (g_ascii_strcasecmp(dispo, "Matin") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), 0);
    else if (g_ascii_strcasecmp(dispo, "Après-midi") == 0 ||
             g_ascii_strcasecmp(dispo, "Apres-midi") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), 1);
    else if (g_ascii_strcasecmp(dispo, "Soir") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), 2);
    else if (strcmp(dispo, "Tous les jours") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), 3);
    else if (g_ascii_strcasecmp(dispo, "Week-end") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), 4);
    else if (strcmp(dispo, "Lundi–Vendredi") == 0 || strcmp(dispo, "Lundi-Vendredi") == 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), 5);
    else
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), -1);
}

void
on_smbuttonannuler_clicked        (GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id, *entry_nom, *entry_prenom;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *entry_exp, *entry_diplome, *entry_tel;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_actif, *check_inactif;
    GtkWidget *combo_centre, *combo_type, *combo_dispo;

    GtkWidget *parent;
    GtkWidget *dlg;
    gint rep;

    parent = gtk_widget_get_toplevel(button);

    /* ========== Boîte de confirmation ========== */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment annuler la modification de cet entraineur ?");
    rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
    {
        /* l'utilisateur a répondu NON → on ne fait rien */
        return;
    }
    /* =========================================== */

    /* Récupérer les widgets de la page Modifier */
    entry_id      = lookup_widget(button, "smentryid");
    entry_nom     = lookup_widget(button, "smentrynom");
    entry_prenom  = lookup_widget(button, "smentryprenom");
    spin_jour     = lookup_widget(button, "smspinbuttonjour");
    spin_mois     = lookup_widget(button, "smspinbuttonmois");
    spin_annee    = lookup_widget(button, "smspinbuttonannee");
    spin_age      = lookup_widget(button, "smspinbuttonage");
    entry_exp     = lookup_widget(button, "smentryexp");
    entry_diplome = lookup_widget(button, "smentrydiplome");
    entry_tel     = lookup_widget(button, "smentrytele");
    radio_f       = lookup_widget(button, "smradiobuttonf");
    radio_m       = lookup_widget(button, "smradiobuttonm");
    check_actif   = lookup_widget(button, "smcheckbuttonactif");
    check_inactif = lookup_widget(button, "smcheckbuttoninactif");
    combo_centre  = lookup_widget(button, "smcomboboxcentre");
    combo_type    = lookup_widget(button, "smcomboboxtype");
    combo_dispo   = lookup_widget(button, "smcomboboxdispo");

    /* Vider / réinitialiser les champs */
    gtk_entry_set_text(GTK_ENTRY(entry_id), "");
    gtk_entry_set_text(GTK_ENTRY(entry_nom), "");
    gtk_entry_set_text(GTK_ENTRY(entry_prenom), "");
    gtk_entry_set_text(GTK_ENTRY(entry_exp), "");
    gtk_entry_set_text(GTK_ENTRY(entry_diplome), "");
    gtk_entry_set_text(GTK_ENTRY(entry_tel), "");

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2025);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age), 18);

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_actif), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inactif), FALSE);

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_type), -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_dispo), -1);
}



void
on_SMbuttonrechercher_clicked          (GtkWidget *button, gpointer user_data)

{
    GtkWidget *entry_id;
    GtkWidget *parent;
    GtkWidget *dlg;
    const gchar *id_rech;
    char ligne[256];
    char old_id[30];
    int trouve = 0;
    FILE *f;
    int i;

    parent   = gtk_widget_get_toplevel(button);
    entry_id = lookup_widget(GTK_WIDGET(button), "SMentryiden");
    if (!entry_id)
        return;

    /* ---- lire l'ID saisi ---- */
    id_rech = gtk_entry_get_text(GTK_ENTRY(entry_id));

    /* 1) ID obligatoire */
    if (id_rech == NULL || *id_rech == '\0')
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : ID obligatoire !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* 2) ID doit être uniquement des chiffres */
    for (i = 0; id_rech[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(id_rech[i]))
        {
            GtkWidget *d = gtk_message_dialog_new(
                GTK_WINDOW(parent),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : l'ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
            return;
        }
    }

    /* 3) Chercher dans le fichier entraineur.txt */
    f = fopen("entraineur.txt", "r");
    if (f != NULL)
    {
        while (fgets(ligne, sizeof(ligne), f) != NULL)
        {
            /* ignorer les lignes de log */
            if (strncmp(ligne, "Entraineur", 10) == 0)
                continue;

            /* lire l'ID jusqu'au premier ; */
            if (sscanf(ligne, "%29[^;];", old_id) == 1 &&
                strcmp(old_id, id_rech) == 0)
            {
                trouve = 1;
                break;
            }
        }
        fclose(f);
    }

    /* 4) Affichage du résultat dans une petite fenêtre */
    if (trouve)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_YES_NO,
            "Entraineur trouvé.\nVoulez-vous continuer ?");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        /* ici, que tu cliques Oui ou Non, on ne fait qu'informer.
           La suppression réelle se fera avec le bouton Supprimer. */
    }
    else
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Entraineur introuvable !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
    }
}




void
on_SMbuttonsupprimer_clicked           (GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *parent;
    GtkWidget *dlg;
    const gchar *id_rech;
    char ligne[256];
    char old_id[30];
    int supprime = 0;
    FILE *f, *ft;
    int i;

    parent   = gtk_widget_get_toplevel(button);
    entry_id = lookup_widget(GTK_WIDGET(button), "SMentryiden");
    if (!entry_id)
        return;

    /* ---- ID à supprimer ---- */
    id_rech = gtk_entry_get_text(GTK_ENTRY(entry_id));

    /* 1) Vérifier que l'ID est saisi */
    if (id_rech == NULL || *id_rech == '\0')
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : ID obligatoire !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* 2) Vérifier que l'ID contient uniquement des chiffres */
    for (i = 0; id_rech[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(id_rech[i]))
        {
            GtkWidget *d = gtk_message_dialog_new(
                GTK_WINDOW(parent),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : l'ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
            return;
        }
    }

    /* 3) Confirmation de suppression */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment supprimer cet entraineur ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
    {
        /* utilisateur a choisi NON → on annule la suppression */
        return;
    }

    /* 4) Ouverture des fichiers */
    f  = fopen("entraineur.txt", "r");
    ft = fopen("entraineur_tmp.txt", "w");
    if (!f || !ft)
    {
        if (f)  fclose(f);
        if (ft) fclose(ft);
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : impossible d'ouvrir les fichiers.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* 5) Recopie de toutes les lignes SAUF celle à supprimer */
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        if (strncmp(ligne, "Entraineur", 10) == 0)
        {
            fputs(ligne, ft);
            continue;
        }

        if (sscanf(ligne, "%29[^;];", old_id) == 1 &&
            strcmp(old_id, id_rech) == 0)
        {
            /* on saute cette ligne -> supprimée */
            supprime = 1;
            continue;
        }

        fputs(ligne, ft);
    }

    fclose(f);
    fclose(ft);

    remove("entraineur.txt");
    rename("entraineur_tmp.txt", "entraineur.txt");

    /* 6) Fenêtre de résultat */
    if (supprime)
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Entraineur supprimé avec succès.");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
    else
    {
        GtkWidget *d = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Entraineur introuvable !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
    }
}



void
on_SMbuttonAnnuler_clicked             (GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *entry_nom;
    GtkWidget *entry_email;
    GtkWidget *entry_mot;
    GtkWidget *entry_conf;
    GtkWidget *label_msg;

    entry_id    = lookup_widget(GTK_WIDGET(button), "SMentryID");
    entry_nom   = lookup_widget(GTK_WIDGET(button), "SMentryNOM");
    entry_email = lookup_widget(GTK_WIDGET(button), "SMentryemail");
    entry_mot   = lookup_widget(GTK_WIDGET(button), "SMentrymot");
    entry_conf  = lookup_widget(GTK_WIDGET(button), "SMentryconf");
    label_msg   = lookup_widget(GTK_WIDGET(button), "SMlabelinscrit");

    gtk_entry_set_text(GTK_ENTRY(entry_id),    "");
    gtk_entry_set_text(GTK_ENTRY(entry_nom),   "");
    gtk_entry_set_text(GTK_ENTRY(entry_email), "");
    gtk_entry_set_text(GTK_ENTRY(entry_mot),   "");
    gtk_entry_set_text(GTK_ENTRY(entry_conf),  "");

    if (label_msg) gtk_label_set_text(GTK_LABEL(label_msg), "");
}


void
on_SMbuttonenregistrer_clicked         (GtkWidget *button, gpointer user_data)

{
    GtkWidget *entry_id, *entry_nom, *entry_email, *entry_mot, *entry_conf;
    GtkWidget *parent;
    const gchar *t_id, *t_nom, *t_email, *t_mot, *t_conf;
    GtkWidget *dlg;
    int i;

    FILE *f;
    char ligne[256];
    char old_id[64];
    char old_email[128];
    int id_existe = 0;
    int email_existe = 0;

    /* fenêtre parente pour les dialogs */
    parent = gtk_widget_get_toplevel(button);

    /* récupérer les widgets */
    entry_id    = lookup_widget(GTK_WIDGET(button), "SMentryID");
    entry_nom   = lookup_widget(GTK_WIDGET(button), "SMentryNOM");
    entry_email = lookup_widget(GTK_WIDGET(button), "SMentryemail");
    entry_mot   = lookup_widget(GTK_WIDGET(button), "SMentrymot");
    entry_conf  = lookup_widget(GTK_WIDGET(button), "SMentryconf");

    if (!entry_id || !entry_nom || !entry_email || !entry_mot || !entry_conf)
        return; /* nom d’un widget faux → on quitte */

    /* lire les valeurs */
    t_id    = gtk_entry_get_text(GTK_ENTRY(entry_id));
    t_nom   = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    t_email = gtk_entry_get_text(GTK_ENTRY(entry_email));
    t_mot   = gtk_entry_get_text(GTK_ENTRY(entry_mot));
    t_conf  = gtk_entry_get_text(GTK_ENTRY(entry_conf));

    /* ---------- 1) Vérifier que tous les champs sont remplis ---------- */
    if (!t_id[0] || !t_nom[0] || !t_email[0] || !t_mot[0] || !t_conf[0])
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : tous les champs sont obligatoires !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ---------- 2) ID doit contenir uniquement des chiffres ---------- */
    for (i = 0; t_id[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(t_id[i]))
        {
            dlg = gtk_message_dialog_new(
                GTK_WINDOW(parent),
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur : l'ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(dlg));
            gtk_widget_destroy(dlg);
            return;
        }
    }

    /* ---------- 3) Vérifier format simple de l’email ---------- */
    if (strchr(t_email, '@') == NULL)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : email invalide !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ---------- 4) Vérifier que les 2 mots de passe sont identiques ---------- */
    if (strcmp(t_mot, t_conf) != 0)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : les deux mots de passe ne sont pas identiques !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ---------- 5) Vérifier que l’ID et l’email n’existent pas déjà ---------- */
    f = fopen("entraineur.txt", "r");
    if (f != NULL)
    {
        while (fgets(ligne, sizeof(ligne), f) != NULL)
        {
            /* ignorer les lignes de log éventuelles */
            if (strncmp(ligne, "Entraineur", 10) == 0)
                continue;

            /* on lit au moins ID et email (2ème champ ignoré) :
               format générique : id;nom_ou_autre;email;... */
            if (sscanf(ligne, "%63[^;];%*[^;];%127[^;];", old_id, old_email) >= 2)
            {
                if (strcmp(old_id, t_id) == 0)
                {
                    id_existe = 1;
                    break; /* on peut s’arrêter, ID déjà utilisé */
                }
                if (strcmp(old_email, t_email) == 0)
                {
                    email_existe = 1;
                    break; /* on peut s’arrêter, email déjà utilisé */
                }
            }
        }
        fclose(f);
    }

    if (id_existe || email_existe)
    {
        const char *msg;
        if (id_existe && email_existe)
            msg = "Erreur : cet ID et cet email existent déjà !";
        else if (id_existe)
            msg = "Erreur : cet ID existe déjà !";
        else
            msg = "Erreur : cet email existe déjà !";

        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK, "%s" ,
            msg);
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ---------- 6) Confirmation avant enregistrement ---------- */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment enregistrer ce compte entraineur ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
    {
        /* utilisateur a cliqué sur NON → on n’enregistre pas */
        return;
    }

    /* ---------- 7) Écriture dans le fichier ---------- */
    f = fopen("entraineur.txt", "a");
    if (f == NULL)
    {
        dlg = gtk_message_dialog_new(
            GTK_WINDOW(parent),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur : impossible d'ouvrir le fichier entraineur.txt.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* format simple pour l’authentification : id;nom_prenom;email;motdepasse */
    fprintf(f, "%s;%s;%s;%s\n", t_id, t_nom, t_email, t_mot);
    fclose(f);

    /* ---------- Message de succès ---------- */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Inscription effectuée avec succès.");
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    /* éventuellement vider les champs :
       gtk_entry_set_text(GTK_ENTRY(entry_id),    "");
       gtk_entry_set_text(GTK_ENTRY(entry_nom),   "");
       gtk_entry_set_text(GTK_ENTRY(entry_email), "");
       gtk_entry_set_text(GTK_ENTRY(entry_mot),   "");
       gtk_entry_set_text(GTK_ENTRY(entry_conf),  "");
    */
}


void
on_SMbuttonconnecter_clicked           (GtkWidget *button, gpointer user_data)

{
    GtkWidget *entry_email;
    GtkWidget *entry_mot;
    GtkWidget *label_msg;
    GtkWidget *parent;

    const char *email;
    const char *mot;

    char line[512];
    char id_f[100], nom_f[200], email_f[100], mot_f[100];

    int trouve_email_et_mot = 0;  /* email + mot OK */
    int email_existe_seul   = 0;  /* email trouvé mais mot faux */

    FILE *f;

    parent      = gtk_widget_get_toplevel(button);
    entry_email = lookup_widget(GTK_WIDGET(button), "smentryemail");
    entry_mot   = lookup_widget(GTK_WIDGET(button), "smentrymot");
    label_msg   = lookup_widget(GTK_WIDGET(button), "SMlabelmsg");

    if (!entry_email || !entry_mot || !label_msg)
        return;

    email = gtk_entry_get_text(GTK_ENTRY(entry_email));
    mot   = gtk_entry_get_text(GTK_ENTRY(entry_mot));

    /* ---------- 1) Vérifier champs vides ---------- */
    if (email[0] == '\0' || mot[0] == '\0')
    {
        gtk_label_set_markup(GTK_LABEL(label_msg),
            "<span foreground='orange'>Veuillez saisir l'email et le mot de passe.</span>");
        return;
    }

    /* ---------- 2) Ouvrir fichier ---------- */
    f = fopen("entraineur.txt", "r");
    if (f == NULL)
    {
        gtk_label_set_markup(GTK_LABEL(label_msg),
            "<span foreground='orange'>Erreur : fichier entraineur.txt introuvable.</span>");
        return;
    }

    /* ---------- 3) Parcourir le fichier ---------- */
    while (fgets(line, sizeof(line), f))
    {
        id_f[0] = nom_f[0] = email_f[0] = mot_f[0] = '\0';

        /* Format principal : id;nom;email;motdepasse */
        if (sscanf(line, " %99[^;];%199[^;];%99[^;];%99[^\r\n]",
                   id_f, nom_f, email_f, mot_f) == 4)
        {
            if (strcmp(email, email_f) == 0)
            {
                if (strcmp(mot, mot_f) == 0)
                {
                    trouve_email_et_mot = 1;
                    break;
                }
                else
                {
                    email_existe_seul = 1;
                    /* on continue pour voir s'il y a une autre ligne, mais normalement non */
                }
            }
            continue;
        }

        /* Ancien format (optionnel) : nom email motdepasse */
        if (sscanf(line, " %199s %99s %99s", nom_f, email_f, mot_f) == 3)
        {
            if (strcmp(email, email_f) == 0)
            {
                if (strcmp(mot, mot_f) == 0)
                {
                    trouve_email_et_mot = 1;
                    break;
                }
                else
                {
                    email_existe_seul = 1;
                }
            }
        }
    }

    fclose(f);

    /* ---------- 4) Afficher résultat ---------- */
    if (trouve_email_et_mot)
    {
        gtk_label_set_markup(GTK_LABEL(label_msg),
            "<span foreground='green'>Bienvenue ! Connexion réussie.</span>");

        /* Ouvrir Espace entraineur (une seule fenêtre réutilisée) */
        static GtkWidget *win_espace = NULL;
        if (win_espace == NULL)
        {
            win_espace = create_Espace_entraineur();
            g_signal_connect(win_espace, "destroy",
                             G_CALLBACK(gtk_widget_destroyed), &win_espace);
        }
        gtk_widget_show(win_espace);
        gtk_window_present(GTK_WINDOW(win_espace));
    }
    else if (email_existe_seul)
    {
        gtk_label_set_markup(GTK_LABEL(label_msg),
            "<span foreground='red'>Mot de passe incorrect.</span>");
    }
    else
    {
        gtk_label_set_markup(GTK_LABEL(label_msg),
            "<span foreground='red'>Email introuvable.</span>");
    }
}



void
on_sabuttoninscrire_clicked (GtkWidget *button, gpointer user_data)
{
    GtkWidget *parent;
    GtkWidget *entry_id;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_heure;
    GtkWidget *combo_cour, *combo_centre, *combo_salle;
    GtkWidget *dlg;

    const gchar *id;
    gchar *cour   = NULL;
    gchar *centre = NULL;
    gchar *salle  = NULL;

    gint j, m, a, h;
    gint i, len;
    FILE *f;

    parent = gtk_widget_get_toplevel(GTK_WIDGET(button));

    /* Récupération des widgets */
    entry_id     = lookup_widget(GTK_WIDGET(button), "entry49");
    spin_jour    = lookup_widget(GTK_WIDGET(button), "SMspinbuttonJOUR");
    spin_mois    = lookup_widget(GTK_WIDGET(button), "SMspinbuttonMOIS");
    spin_annee   = lookup_widget(GTK_WIDGET(button), "SMspinbuttonANNEE");
    spin_heure   = lookup_widget(GTK_WIDGET(button), "SMspinbuttonHEURE");
    combo_cour   = lookup_widget(GTK_WIDGET(button), "SMcomboboxCOUR");
    combo_centre = lookup_widget(GTK_WIDGET(button), "SMcomboboxCENTRE");
    combo_salle  = lookup_widget(GTK_WIDGET(button), "SMcomboboxSALLE");

    if (!entry_id || !spin_jour || !spin_mois || !spin_annee ||
        !spin_heure || !combo_cour || !combo_centre || !combo_salle)
        return;

    /* ---------- ID obligatoire ---------- */
    id = gtk_entry_get_text(GTK_ENTRY(entry_id));
    if (id == NULL || id[0] == '\0')
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                     GTK_DIALOG_MODAL,
                                     GTK_MESSAGE_ERROR,
                                     GTK_BUTTONS_OK,
                                     "Erreur : ID obligatoire.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ---------- ID numérique et max 8 chiffres ---------- */
    len = strlen(id);
    if (len > 8)
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                     GTK_DIALOG_MODAL,
                                     GTK_MESSAGE_ERROR,
                                     GTK_BUTTONS_OK,
                                     "Erreur : l'ID ne doit pas dépasser 8 chiffres.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    for (i = 0; id[i] != '\0'; ++i)
    {
        if (!g_ascii_isdigit(id[i]))
        {
            dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                         GTK_DIALOG_MODAL,
                                         GTK_MESSAGE_ERROR,
                                         GTK_BUTTONS_OK,
                                         "Erreur : l'ID doit contenir uniquement des chiffres.");
            gtk_dialog_run(GTK_DIALOG(dlg));
            gtk_widget_destroy(dlg);
            return;
        }
    }

    /* ---------- Récupérer date / heure ---------- */
    j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    h = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_heure));

    /* ---------- Récupérer cours / centre / salle ---------- */
    cour   = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_cour));
    centre = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_centre));
    salle  = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_salle));

    if (!cour || !centre || !salle)
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                     GTK_DIALOG_MODAL,
                                     GTK_MESSAGE_WARNING,
                                     GTK_BUTTONS_OK,
                                     "Veuillez choisir le cours, le centre et la salle.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);

        if (cour)   g_free(cour);
        if (centre) g_free(centre);
        if (salle)  g_free(salle);
        return;
    }

    /* ---------- Boîte de confirmation ---------- */
    dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                 GTK_DIALOG_MODAL,
                                 GTK_MESSAGE_QUESTION,
                                 GTK_BUTTONS_YES_NO,
                                 "Voulez-vous vraiment vous inscrire à ce cours ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
    {
        if (cour)   g_free(cour);
        if (centre) g_free(centre);
        if (salle)  g_free(salle);
        return;
    }

    /* ---------- Écriture dans inscription_cours.txt ---------- */
    f = fopen("inscription_cours.txt", "a");
    if (!f)
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                     GTK_DIALOG_MODAL,
                                     GTK_MESSAGE_ERROR,
                                     GTK_BUTTONS_OK,
                                     "Erreur : impossible d'ouvrir inscription_cours.txt.");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);

        if (cour)   g_free(cour);
        if (centre) g_free(centre);
        if (salle)  g_free(salle);
        return;
    }

    /* Format : id;cour;j;m;a;h;centre;salle */
    fprintf(f, "%s;%s;%d;%d;%d;%d;%s;%s\n",
            id, cour, j, m, a, h, centre, salle);
    fclose(f);

    if (cour)   g_free(cour);
    if (centre) g_free(centre);
    if (salle)  g_free(salle);

    dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                                 GTK_DIALOG_MODAL,
                                 GTK_MESSAGE_INFO,
                                 GTK_BUTTONS_OK,
                                 "Inscription enregistrée avec succès.");
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
}



void
on_sabuttonannuler_clicked             (GtkWidget *button, gpointer user_data)

{
    GtkWidget *entry_id;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_heure;
    GtkWidget *combo_cour, *combo_centre, *combo_salle;
    GtkWidget *label_msg;
    GtkWidget *parent;
    GtkWidget *dlg;

    parent       = gtk_widget_get_toplevel(button);
    entry_id     = lookup_widget(button, "entry49");
    spin_jour    = lookup_widget(button, "SMspinbuttonJOUR");
    spin_mois    = lookup_widget(button, "SMspinbuttonMOIS");
    spin_annee   = lookup_widget(button, "SMspinbuttonANNEE");
    spin_heure   = lookup_widget(button, "SMspinbuttonHEURE");
    combo_cour   = lookup_widget(button, "SMcomboboxCOUR");
    combo_centre = lookup_widget(button, "SMcomboboxCENTRE");
    combo_salle  = lookup_widget(button, "SMcomboboxSALLE");
    label_msg    = lookup_widget(button, "SMlabelinscr");

    if (!entry_id || !spin_jour || !spin_mois || !spin_annee ||
        !spin_heure || !combo_cour || !combo_centre || !combo_salle)
        return;

    /* Confirmation */
    dlg = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Voulez-vous vraiment annuler et vider le formulaire ?");
    gint rep = gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);

    if (rep != GTK_RESPONSE_YES)
        return;

    /* Vider / réinitialiser */
    gtk_entry_set_text(GTK_ENTRY(entry_id), "");

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour),  1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois),  1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2025);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_heure), 8);

    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_cour),   -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_salle),  -1);

    if (label_msg)
        gtk_label_set_text(GTK_LABEL(label_msg), "");
}


void
on_SAbuttonannuler_clicked             (GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *combo_cours, *combo_centre, *combo_equi, *combo_salle;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_heure, *spin_qte;

    /* 🔹 Récupération des widgets */
    entry_id     = lookup_widget(GTK_WIDGET(button), "saentryid");

    combo_cours  = lookup_widget(GTK_WIDGET(button), "sacomboboxcour");
    combo_centre = lookup_widget(GTK_WIDGET(button), "sacomboboxcentre");
    combo_equi   = lookup_widget(GTK_WIDGET(button), "sacomboboxequi");
    combo_salle  = lookup_widget(GTK_WIDGET(button), "sacomboboxsalle");

    spin_jour  = lookup_widget(GTK_WIDGET(button), "saspinbuttonjour");
    spin_mois  = lookup_widget(GTK_WIDGET(button), "saspinbuttonmois");
    spin_annee = lookup_widget(GTK_WIDGET(button), "saspinbuttonannee");
    spin_heure = lookup_widget(GTK_WIDGET(button), "saspinbuttonheure");
    spin_qte   = lookup_widget(GTK_WIDGET(button), "saspinbuttonquantite");

    /* 🔹 Vider l’ID */
    if (entry_id)
        gtk_entry_set_text(GTK_ENTRY(entry_id), "");

    /* 🔹 Remettre les combos vides (-1 = aucune sélection) */
    if (combo_cours)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_cours), -1);
    if (combo_centre)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);
    if (combo_equi)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_equi), -1);
    if (combo_salle)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_salle), -1);

    /* 🔹 Remettre les spin buttons aux valeurs par défaut */
    if (spin_jour)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), 1);
    if (spin_mois)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), 1);
    if (spin_annee)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2025);  // ou 1 si t7eb
    if (spin_heure)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_heure), 1);
    if (spin_qte)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_qte), 1);
}



void
on_SAbuttonR__server_clicked(GtkWidget *button, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *combo_cours, *combo_centre, *combo_equi, *combo_salle;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_heure, *spin_qte;

    const gchar *id;
    gchar *cours, *centre, *equi, *salle;
    int j, m, a, h, q;

    FILE *f;

    /* 🔹 Récupération des widgets */
    entry_id     = lookup_widget(GTK_WIDGET(button), "saentryid");

    combo_cours  = lookup_widget(GTK_WIDGET(button), "sacomboboxcour");
    combo_centre = lookup_widget(GTK_WIDGET(button), "sacomboboxcentre");
    combo_equi   = lookup_widget(GTK_WIDGET(button), "sacomboboxequi");
    combo_salle  = lookup_widget(GTK_WIDGET(button), "sacomboboxsalle");

    spin_jour  = lookup_widget(GTK_WIDGET(button), "saspinbuttonjour");
    spin_mois  = lookup_widget(GTK_WIDGET(button), "saspinbuttonmois");
    spin_annee = lookup_widget(GTK_WIDGET(button), "saspinbuttonannee");
    spin_heure = lookup_widget(GTK_WIDGET(button), "saspinbuttonheure");
    spin_qte   = lookup_widget(GTK_WIDGET(button), "saspinbuttonquantite");

    /* 🔹 Valeurs des combos */
    cours  = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_cours));
    centre = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_centre));
    equi   = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_equi));
    salle  = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_salle));

    /* 🔹 Texte de l’ID entraineur */
    if (!entry_id) {
        if (cours)  g_free(cours);
        if (centre) g_free(centre);
        if (equi)   g_free(equi);
        if (salle)  g_free(salle);
        return;
    }
    id = gtk_entry_get_text(GTK_ENTRY(entry_id));

    /* 🔹 Vérifications simples */
    if (!spin_jour || !spin_mois || !spin_annee || !spin_heure || !spin_qte ||
        id == NULL || strlen(id) == 0 ||
        cours == NULL || centre == NULL || equi == NULL || salle == NULL)
    {
        if (cours)  g_free(cours);
        if (centre) g_free(centre);
        if (equi)   g_free(equi);
        if (salle)  g_free(salle);
        return;
    }

    /* 🔹 Récupération des valeurs numériques */
    j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    h = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_heure));
    q = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_qte));

    /* 🔹 Ouverture fichier */
    f = fopen("reservation.txt", "a");
    if (f == NULL)
    {
        if (cours)  g_free(cours);
        if (centre) g_free(centre);
        if (equi)   g_free(equi);
        if (salle)  g_free(salle);
        return;
    }

    /* 🔹 Écriture avec ID en premier */
    fprintf(f, "%s;%s;%02d/%02d/%04d;%02d;%s;%s;%d;%s\n",
            id, cours, j, m, a, h, centre, equi, q, salle);

    fclose(f);

    /* 🔹 Libérer la mémoire des strings des combos */
    if (cours)  g_free(cours);
    if (centre) g_free(centre);
    if (equi)   g_free(equi);
    if (salle)  g_free(salle);
}



void
on_SMcheckbuttonactif_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_SMcheckbuttoninactif_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}



void on_smcheckbuttonactif_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{
    GtkWidget *check_inactif = lookup_widget(GTK_WIDGET(togglebutton), "SMcheckbuttoninactif");

    if (gtk_toggle_button_get_active(togglebutton))
    {
        strcpy(statut_modif, "actif");
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inactif), FALSE);
    }
}

void on_smcheckbuttoninactif_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{
    GtkWidget *check_actif = lookup_widget(GTK_WIDGET(togglebutton), "SMcheckbuttonactif");

    if (gtk_toggle_button_get_active(togglebutton))
    {
        strcpy(statut_modif, "inactif");
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_actif), FALSE);
    }
}



void
on_SMbuttonRetour_clicked              (GtkButton       *button,
                                        gpointer         user_data)
{

    GtkWidget *notebook;

    /* notebook elli fih Ajouter / Modifier / Supprimer / Afficher */
    notebook = lookup_widget(GTK_WIDGET(button), "notebook3");  /* esm notebook mte3ek */

    if (notebook != NULL)
    {
        /* page 0 = Ajouter (badelha si andek ordre okhr) */
        gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), 0);
	gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), 1);
	gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), 2);

    }


}


void
on_SMbuttonActualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
   GtkWidget *tree;


    tree = lookup_widget(GTK_WIDGET(button), "SMtreevieW");

    if (tree != NULL)
        afficher_entraineurs(tree);
}




void
on_FOradiobuttonind_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_FOradiobuttoncollectif_toggled      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_FOcheckbuttondeb_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_FOcheckbuttoninter_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_FOcheckbuttonava_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_FObuttonannuler_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_FObuttonajouter_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_radiobuttonind_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_foradiobuttoncolle_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_focheckbuttondeb_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_focheckbuttonint_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_focheckbuttonav_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_FObuttonmodifier_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_fobuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_FObuttonsupprimer_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_FObuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_FObuttonretourner_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_FObuttonractualiser_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_fobuttonannuler_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_PabuttonAdm_clicked                 (GtkButton *button, gpointer user_data)
{
  if (win_admin == NULL || !GTK_IS_WIDGET(win_admin))
        win_admin = create_Administrateur();   // fenêtre admin

    gtk_widget_show(win_admin);
    gtk_window_present(GTK_WINDOW(win_admin));


}


void
on_PabuttonEnt_clicked                 (GtkButton *button, gpointer user_data)
{

if (win_entraineur == NULL || !GTK_IS_WIDGET(win_entraineur))
        win_entraineur = create_Page_Entraineurs();  // <-- ism sahih (pluriel)

    gtk_widget_show(win_entraineur);
    gtk_window_present(GTK_WINDOW(win_entraineur));

}


void
on_PabuttonMem_clicked                 (GtkButton *button, gpointer user_data)
{
   /* 👉 HOUNI naadiw lel PAGE_MEMBRE, pas Espace */
    if (win_membre == NULL || !GTK_IS_WIDGET(win_membre))
        win_membre = create_Page_membre();     // <--- IMPORTANT

    gtk_widget_show(win_membre);
    gtk_window_present(GTK_WINDOW(win_membre));

}


void
on_PabuttonQUI_clicked                 (GtkButton *button, gpointer user_data)
{
    gtk_main_quit();
}





void
on_SMradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_SMradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_smradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_smradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_buttonAC_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{

    FILE *f = fopen("entraineur.txt", "r");
    if (!f) return;

    /* Compteurs globaux */
    int total = 0, nbF = 0, nbM = 0;
    int age_sum = 0, age_min = 200, age_max = 0;

    /* Types cours */
    int n_gym = 0, n_fit = 0, n_cardio = 0, n_grit = 0, n_box = 0;

    /* Centres */
    int cA=0, cB=0, cC=0, cD=0, cE=0, cF=0;

    /* Statut */
    int n_actifs = 0, n_inactifs = 0;

    /* Dispo principale (on va compter la + fréquente) */
    int d_matin=0, d_apm=0, d_soir=0, d_we=0;

    char id[32], nom[32], prenom[32];
    int jr, ms, an, age;
    char sexe[8], centre[8], type_cours[32];
    char statut[16], exp[32], diplome[32], dispo[16], tel[32];

    char ligne[256];

    while (fgets(ligne, sizeof(ligne), f)) {
        /* ignorer lignes de log */
        if (strncmp(ligne, "Entraineur", 10) == 0)
            continue;

        /* adapter le format sscanf EXACTEMENT à ton fichier */
        if (sscanf(ligne,
                   "%31[^;];%31[^;];%31[^;];%d;%d;%d;%d;%7[^;];%7[^;];%31[^;];"
                   "%15[^;];%31[^;];%31[^;];%15[^;];%31[^;\n]",
                   id, nom, prenom, &jr, &ms, &an, &age, sexe, centre,
                   type_cours, statut, exp, diplome, dispo, tel) != 15)
            continue;

        total++;
        /* sexe */
        if (sexe[0] == 'F') nbF++;
        else if (sexe[0] == 'M') nbM++;

        /* age */
        age_sum += age;
        if (age < age_min) age_min = age;
        if (age > age_max) age_max = age;

        /* type cours */
        if (strcmp(type_cours, "gymnastique") == 0) n_gym++;
        else if (strcmp(type_cours, "fitness") == 0) n_fit++;
        else if (strcmp(type_cours, "cardio") == 0) n_cardio++;
        else if (strcmp(type_cours, "grit") == 0) n_grit++;
        else if (strcmp(type_cours, "box") == 0) n_box++;

        /* centre */
        if (centre[0] == 'A') cA++;
        else if (centre[0] == 'B') cB++;
        else if (centre[0] == 'C') cC++;
        else if (centre[0] == 'D') cD++;
        else if (centre[0] == 'E') cE++;
        else if (centre[0] == 'F') cF++;

        /* statut */
        if (strcmp(statut, "Actif") == 0) n_actifs++;
        else n_inactifs++;

        /* dispo */
        if (strcmp(dispo, "Matin") == 0) d_matin++;
        else if (strcmp(dispo, "Après-midi") == 0) d_apm++;
        else if (strcmp(dispo, "Soir") == 0) d_soir++;
        else if (strcmp(dispo, "Week-end") == 0) d_we++;
    }
    fclose(f);

    /* calculs */
    double pctF = (total ? (100.0*nbF)/total : 0.0);
    double pctM = (total ? (100.0*nbM)/total : 0.0);
    double age_moy = (total ? (double)age_sum/total : 0.0);

    /* remplir les widgets */
    GtkWidget *w;

    w = lookup_widget(GTK_WIDGET(button), "SMentryTotalEnt");
    gtk_entry_set_text(GTK_ENTRY(w), g_strdup_printf("%d", total));

    w = lookup_widget(GTK_WIDGET(button), "SMentryTotalF");
    gtk_entry_set_text(GTK_ENTRY(w), g_strdup_printf("%d", nbF));

    w = lookup_widget(GTK_WIDGET(button), "SMentryTotalM");
    gtk_entry_set_text(GTK_ENTRY(w), g_strdup_printf("%d", nbM));

    w = lookup_widget(GTK_WIDGET(button), "entryFe");
    gtk_entry_set_text(GTK_ENTRY(w), g_strdup_printf("%.1f %%", pctF));

    w = lookup_widget(GTK_WIDGET(button), "entryHO");
    gtk_entry_set_text(GTK_ENTRY(w), g_strdup_printf("%.1f %%", pctM));

    /* ages */
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinAgeMoyen")), age_moy);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinAgeMin")), age_min);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinAgeMax")), age_max);

    /* types cours */
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinGym")), n_gym);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinFitness")), n_fit);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCardio")), n_cardio);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinGrit")), n_grit);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinBox")), n_box);

    /* centres */
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCentreA")), cA);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCentreB")), cB);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCentreC")), cC);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCentreD")), cD);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCentreE")), cE);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinCentreF")), cF);

    /* actifs / inactifs */
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinActifs")), n_actifs);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(
        lookup_widget(GTK_WIDGET(button),"SMspinInactifs")), n_inactifs);

    /* dispo principale dans le combobox (exemple: le plus fréquent) */
    const char *best = "Matin";
    int bestv = d_matin;
    if (d_apm > bestv){ best="Après-midi"; bestv=d_apm; }
    if (d_soir > bestv){ best="Soir"; bestv=d_soir; }
    if (d_we > bestv){ best="Week-end"; bestv=d_we; }

    GtkComboBox *cb = GTK_COMBO_BOX(lookup_widget(GTK_WIDGET(button),
                                                  "SMcomboDispo"));
    /* ici selon comment 3amlt le modèle du combobox (text simple),
       tnfaa gtk_combo_box_set_active() b index ou gtk_combo_box_set_active_iter() */
    if (cb) {
    gint idx = -1;

    /* IMPORTANT : nafs tartib el items fi Glade :
       0: Matin
       1: Après-midi
       2: Soir
       3: Tous les jours
       4: Week-end
       5: Lundi – Vendredi
    */

    if (strcmp(best, "Matin") == 0)
        idx = 0;
    else if (strcmp(best, "Après-midi") == 0 || strcmp(best, "Apres-midi") == 0)
        idx = 1;
    else if (strcmp(best, "Soir") == 0)
        idx = 2;
    else if (strcmp(best, "Tous les jours") == 0 ||
             strcmp(best, "Tous_les_jours") == 0)
        idx = 3;
    else if (strcmp(best, "Week-end") == 0 || strcmp(best, "Weekend") == 0)
        idx = 4;
    else if (strcmp(best, "Lundi – Vendredi") == 0 ||   /* tiret long */
             strcmp(best, "Lundi - Vendredi") == 0)     /* tiret normal */
        idx = 5;

    if (idx >= 0)
        gtk_combo_box_set_active(GTK_COMBO_BOX(cb), idx);   /* ykhtar l–item automatiquement */
    else
        gtk_combo_box_set_active(GTK_COMBO_BOX(cb), -1);    /* ma ykhtar chay si ma fama hata dispo */
}

}


void
on_buttonEX_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
    StatsEntraineur st;
    FILE *f;

    /* 1) Calculer les stats à partir de entraineur.txt */
    calculer_stats_entraineurs(&st);

    /* 2) Ouvrir le fichier CSV en écriture (écrase l'ancien) */
    f = fopen("stat_entraineurs.csv", "w");
    if (!f) {
        g_print("Erreur : impossible d'ouvrir stat_entraineurs.csv\n");
        return;
    }

    /* 3) Entête du fichier */
    fprintf(f, "Libelle;Valeur\n");

    /* 4) Lignes de statistiques */
    fprintf(f, "Nombre total d'entraineurs;%d\n",        st.total);
    fprintf(f, "Nombre de femmes;%d\n",                  st.nbF);
    fprintf(f, "Nombre d'hommes;%d\n",                   st.nbM);
    fprintf(f, "Nombre d'entraineurs actifs;%d\n",       st.nbActifs);
    fprintf(f, "Nombre d'entraineurs inactifs;%d\n",     st.nbInactifs);

    fprintf(f, "Centre A;%d\n",                          st.nbCentreA);
    fprintf(f, "Centre B;%d\n",                          st.nbCentreB);
    fprintf(f, "Centre C;%d\n",                          st.nbCentreC);
    fprintf(f, "Centre D;%d\n",                          st.nbCentreD);
    fprintf(f, "Centre E;%d\n",                          st.nbCentreE);
    fprintf(f, "Centre F;%d\n",                          st.nbCentreF);

    fprintf(f, "Disponibilite Matin;%d\n",               st.nbMatin);
    fprintf(f, "Disponibilite Apres-midi;%d\n",          st.nbApresMidi);
    fprintf(f, "Disponibilite Soir;%d\n",                st.nbSoir);
    fprintf(f, "Disponibilite Tous les jours;%d\n",      st.nbTousLesJours);
    fprintf(f, "Disponibilite Week-end;%d\n",            st.nbWeekEnd);
    fprintf(f, "Disponibilite Lundi - Vendredi;%d\n",    st.nbLundiVendredi);

    fclose(f);

    /* 5) Petit message dans le terminal pour confirmer */
    g_print("Statistiques des entraineurs exportees dans stat_entraineurs.csv\n");
}


void
on_ykbuttonActualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
    FILE *f;
    char line[512];

    int total = 0;
    int nb_femme = 0, nb_homme = 0;

    int age, age_min = 999, age_max = 0, age_sum = 0;

    int annuel = 0, trimestriel = 0, mensuel = 0;

    int centreA = 0, centreB = 0, centreC = 0,
        centreD = 0, centreE = 0, centreF = 0;

    char sexe;
    char centre[10], abonnement[20];

    /* === Lecture du fichier === */
    f = fopen("membre.txt", "r");
    if (!f) return;

    while (fgets(line, sizeof(line), f))
    {
        if (sscanf(line,
            "%*[^;];%*[^;];%*[^;];%*d;%*d;%*d;%d;%c;%*[^;];%*[^;];%*[^;];%*[^;];%*[^;];%9[^;];%19[^\n]",
            &age, &sexe, centre, abonnement) != 4)
            continue;

        total++;

        /* Sexe */
        if (sexe == 'F') nb_femme++;
        else if (sexe == 'M') nb_homme++;

        /* Age */
        age_sum += age;
        if (age < age_min) age_min = age;
        if (age > age_max) age_max = age;

        /* Abonnement */
        if (strcmp(abonnement, "Annuel") == 0)
            annuel++;
        else if (strcmp(abonnement, "Trimestriel") == 0)
            trimestriel++;
        else if (strcmp(abonnement, "Mensuel") == 0)
            mensuel++;

        /* Centre */
        if (strcmp(centre, "A") == 0) centreA++;
        else if (strcmp(centre, "B") == 0) centreB++;
        else if (strcmp(centre, "C") == 0) centreC++;
        else if (strcmp(centre, "D") == 0) centreD++;
        else if (strcmp(centre, "E") == 0) centreE++;
        else if (strcmp(centre, "F") == 0) centreF++;
    }
    fclose(f);

    /* === Calculs === */
    float p_femme = 0, p_homme = 0;
    float p_annuel = 0, p_tri = 0, p_mensuel = 0;
    int age_moy = 0;

    if (total > 0)
    {
        p_femme  = (nb_femme * 100.0) / total;
        p_homme  = (nb_homme * 100.0) / total;

        p_annuel  = (annuel * 100.0) / total;
        p_tri     = (trimestriel * 100.0) / total;
        p_mensuel = (mensuel * 100.0) / total;

        age_moy = age_sum / total;
    }

    /* === Widgets === */
    GtkWidget *e_total   = lookup_widget(GTK_WIDGET(button), "ykentrynombre");
    GtkWidget *e_femme   = lookup_widget(GTK_WIDGET(button), "ykentryfemme");
    GtkWidget *e_homme   = lookup_widget(GTK_WIDGET(button), "ykentryhomme");

    GtkWidget *e_pfemme  = lookup_widget(GTK_WIDGET(button), "ykentryFemme");
    GtkWidget *e_phomme  = lookup_widget(GTK_WIDGET(button), "ykentryHomme");

    GtkWidget *sb_moy = lookup_widget(GTK_WIDGET(button), "yospinbuttonmoy");
    GtkWidget *sb_min = lookup_widget(GTK_WIDGET(button), "yospinbuttonmin");
    GtkWidget *sb_max = lookup_widget(GTK_WIDGET(button), "yospinbuttonmax");

    GtkWidget *e_ann = lookup_widget(GTK_WIDGET(button), "yoentryannuel");
    GtkWidget *e_tri = lookup_widget(GTK_WIDGET(button), "yoentrytri");
    GtkWidget *e_men = lookup_widget(GTK_WIDGET(button), "yoentrymensuel");

    GtkWidget *e_pann = lookup_widget(GTK_WIDGET(button), "entry53");
    GtkWidget *e_ptri = lookup_widget(GTK_WIDGET(button), "entry54");
    GtkWidget *e_pmen = lookup_widget(GTK_WIDGET(button), "entry55");

    char buf[50];

    /* === Affichage === */
    sprintf(buf, "%d", total);
    gtk_entry_set_text(GTK_ENTRY(e_total), buf);

    sprintf(buf, "%d", nb_femme);
    gtk_entry_set_text(GTK_ENTRY(e_femme), buf);

    sprintf(buf, "%d", nb_homme);
    gtk_entry_set_text(GTK_ENTRY(e_homme), buf);

    sprintf(buf, "%.2f %%", p_femme);
    gtk_entry_set_text(GTK_ENTRY(e_pfemme), buf);

    sprintf(buf, "%.2f %%", p_homme);
    gtk_entry_set_text(GTK_ENTRY(e_phomme), buf);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(sb_moy), age_moy);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(sb_min), age_min);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(sb_max), age_max);

    sprintf(buf, "%d", annuel);
    gtk_entry_set_text(GTK_ENTRY(e_ann), buf);

    sprintf(buf, "%d", trimestriel);
    gtk_entry_set_text(GTK_ENTRY(e_tri), buf);

    sprintf(buf, "%d", mensuel);
    gtk_entry_set_text(GTK_ENTRY(e_men), buf);

    sprintf(buf, "%.2f %%", p_annuel);
    gtk_entry_set_text(GTK_ENTRY(e_pann), buf);

    sprintf(buf, "%.2f %%", p_tri);
    gtk_entry_set_text(GTK_ENTRY(e_ptri), buf);

    sprintf(buf, "%.2f %%", p_mensuel);
    gtk_entry_set_text(GTK_ENTRY(e_pmen), buf);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(GTK_WIDGET(button), "ykspinbuttonA")), centreA);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(GTK_WIDGET(button), "ykspinbuttonB")), centreB);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(GTK_WIDGET(button), "ykspinbuttonC")), centreC);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(GTK_WIDGET(button), "ykspinbuttonD")), centreD);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(GTK_WIDGET(button), "ykspinbuttonE")), centreE);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lookup_widget(GTK_WIDGET(button), "ykspinbuttonF")), centreF);
}

void
on_ykbuttonexporter_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
    FILE *f, *csv;
    char line[512];

    int total = 0;
    int nb_femme = 0, nb_homme = 0;

    int age, age_min = 999, age_max = 0, age_sum = 0;

    int annuel = 0, trimestriel = 0, mensuel = 0;

    int centreA = 0, centreB = 0, centreC = 0,
        centreD = 0, centreE = 0, centreF = 0;

    char sexe;
    char centre[10], abonnement[20];

    /* قراءة fichier membres */
    f = fopen("membre.txt", "r");
    if (!f) return;

    while (fgets(line, sizeof(line), f))
    {
        if (sscanf(line,
            "%*[^;];%*[^;];%*[^;];%*d;%*d;%*d;%d;%c;%*[^;];%*[^;];%*[^;];%*[^;];%*[^;];%9[^;];%19[^\n]",
            &age, &sexe, centre, abonnement) != 4)
            continue;

        total++;

        if (sexe == 'F') nb_femme++;
        else if (sexe == 'M') nb_homme++;

        age_sum += age;
        if (age < age_min) age_min = age;
        if (age > age_max) age_max = age;

        if (strcmp(abonnement, "Annuel") == 0) annuel++;
        else if (strcmp(abonnement, "Trimestriel") == 0) trimestriel++;
        else if (strcmp(abonnement, "Mensuel") == 0) mensuel++;

        if (strcmp(centre, "A") == 0) centreA++;
        else if (strcmp(centre, "B") == 0) centreB++;
        else if (strcmp(centre, "C") == 0) centreC++;
        else if (strcmp(centre, "D") == 0) centreD++;
        else if (strcmp(centre, "E") == 0) centreE++;
        else if (strcmp(centre, "F") == 0) centreF++;
    }

    fclose(f);

    if (total == 0) return;

    float p_femme = (nb_femme * 100.0) / total;
    float p_homme = (nb_homme * 100.0) / total;

    float p_ann = (annuel * 100.0) / total;
    float p_tri = (trimestriel * 100.0) / total;
    float p_men = (mensuel * 100.0) / total;

    int age_moy = age_sum / total;

    /* إنشاء CSV */
    csv = fopen("statistiques_membres.csv", "w");
    if (!csv) return;

    fprintf(csv, "Type;Valeur\n");

    fprintf(csv, "Nombre total des membres;%d\n", total);
    fprintf(csv, "Femmes;%d\n", nb_femme);
    fprintf(csv, "Hommes;%d\n", nb_homme);

    write_percent(csv, "% Femmes", p_femme);
    write_percent(csv, "% Hommes", p_homme);

    fprintf(csv, "Age moyen;%d\n", age_moy);
    fprintf(csv, "Age min;%d\n", age_min);
    fprintf(csv, "Age max;%d\n", age_max);

    fprintf(csv, "Annuel;%d\n", annuel);
    write_percent(csv, "% Annuel", p_ann);

    fprintf(csv, "Trimestriel;%d\n", trimestriel);
    write_percent(csv, "% Trimestriel", p_tri);

    fprintf(csv, "Mensuel;%d\n", mensuel);
    write_percent(csv, "% Mensuel", p_men);

    fprintf(csv, "Centre A;%d\n", centreA);
    fprintf(csv, "Centre B;%d\n", centreB);
    fprintf(csv, "Centre C;%d\n", centreC);
    fprintf(csv, "Centre D;%d\n", centreD);
    fprintf(csv, "Centre E;%d\n", centreE);
    fprintf(csv, "Centre F;%d\n", centreF);

    fclose(csv);
}

void colorer_labels_inscription(GtkWidget *widget_de_la_page)
{
    GdkColor blanc;
    gdk_color_parse("#FFFFFF", &blanc);

    GtkWidget *l_id      = lookup_widget(widget_de_la_page, "SMlabelID");
    GtkWidget *l_nom     = lookup_widget(widget_de_la_page, "SMlabelnompr");
    GtkWidget *l_email   = lookup_widget(widget_de_la_page, "SMlabelemail");
    GtkWidget *l_mot     = lookup_widget(widget_de_la_page, "SMlabelmot");
    GtkWidget *l_confi   = lookup_widget(widget_de_la_page, "SMlabelconfi");
    GtkWidget *l_ins     = lookup_widget(widget_de_la_page, "SMlabelins");
    GtkWidget *l_inscrit = lookup_widget(widget_de_la_page, "SMlabelinscrit");
    GtkWidget *l_conn    = lookup_widget(widget_de_la_page, "SMlabelconnecter");

    GtkWidget *labels[] = {
        l_id, l_nom, l_email, l_mot,
        l_confi, l_ins, l_inscrit, l_conn
    };

    for (int i = 0; i < (int)(sizeof(labels)/sizeof(labels[0])); ++i)
    {
        if (labels[i])
            gtk_widget_modify_fg(labels[i], GTK_STATE_NORMAL, &blanc);
    }
}


void
on_checkbuttonafficher2_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

    GtkWidget *entry_mot;
    GtkWidget *entry_conf;
    gboolean   active;

    /* récupérer les deux champs mot de passe */
    entry_mot  = lookup_widget(GTK_WIDGET(togglebutton), "SMentrymot");
    entry_conf = lookup_widget(GTK_WIDGET(togglebutton), "SMentryconf");

    if (!entry_mot || !entry_conf)
        return;

    /* état du checkbutton : TRUE = coché, FALSE = décoché */
    active = gtk_toggle_button_get_active(togglebutton);

    /* si coché → on rend le texte visible
       si décoché → on le masque (mode mot de passe) */
    gtk_entry_set_visibility(GTK_ENTRY(entry_mot),  active);
    gtk_entry_set_visibility(GTK_ENTRY(entry_conf), active);

}


void
on_checkbuttonafficher_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
{
    GtkWidget *entry_mot;
    gboolean   active;

    /* récupérer le champ mot de passe de la page Se connecter */
    entry_mot = lookup_widget(GTK_WIDGET(togglebutton), "smentrymot");
    if (!entry_mot)
        return;

    /* état du checkbutton : TRUE = coché → texte visible
                             FALSE = décoché → texte masqué */
    active = gtk_toggle_button_get_active(togglebutton);

    gtk_entry_set_visibility(GTK_ENTRY(entry_mot), active);
}

}


void
on_fixed19_show                        (GtkWidget       *widget,
                                        gpointer         user_data)
{
    GtkWidget *entry_mot;
    GtkWidget *entry_conf;

    /* Récupérer les 2 champs mot de passe */
    entry_mot  = lookup_widget(widget, "SMentrymot");
    entry_conf = lookup_widget(widget, "SMentryconf");

    if (!entry_mot || !entry_conf)
        return;

    /* Cacher par défaut + utiliser '*' comme caractère invisible */
    gtk_entry_set_visibility(GTK_ENTRY(entry_mot), FALSE);
    gtk_entry_set_invisible_char(GTK_ENTRY(entry_mot), '*');

    gtk_entry_set_visibility(GTK_ENTRY(entry_conf), FALSE);
    gtk_entry_set_invisible_char(GTK_ENTRY(entry_conf), '*');

}


void
on_SMentrymot_hide                     (GtkWidget       *widget,
                                        gpointer         user_data)
{

}


void
on_SMentryconf_hide                    (GtkWidget       *widget,
                                        gpointer         user_data)
{

}


void
on_smentrymot_hide                     (GtkWidget       *widget,
                                        gpointer         user_data)
{

}


void
on_buttonclear1_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *entry_id;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_heure;
    GtkWidget *combo_cour, *combo_centre, *combo_salle;
    GtkWidget *treeview;
    GtkListStore *store;

    /* 1) Récupérer les widgets du formulaire */
    entry_id     = lookup_widget(GTK_WIDGET(button), "entry49");
    spin_jour    = lookup_widget(GTK_WIDGET(button), "SMspinbuttonJOUR");
    spin_mois    = lookup_widget(GTK_WIDGET(button), "SMspinbuttonMOIS");
    spin_annee   = lookup_widget(GTK_WIDGET(button), "SMspinbuttonANNEE");
    spin_heure   = lookup_widget(GTK_WIDGET(button), "SMspinbuttonHEURE");
    combo_cour   = lookup_widget(GTK_WIDGET(button), "SMcomboboxCOUR");
    combo_centre = lookup_widget(GTK_WIDGET(button), "SMcomboboxCENTRE");
    combo_salle  = lookup_widget(GTK_WIDGET(button), "SMcomboboxSALLE");
    treeview     = lookup_widget(GTK_WIDGET(button), "treeview4");

    /* 2) Vider / réinitialiser les champs du formulaire */
    if (entry_id)
        gtk_entry_set_text(GTK_ENTRY(entry_id), "");

    if (spin_jour)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), 1);
    if (spin_mois)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), 1);
    if (spin_annee)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), 2025); /* ta valeur par défaut */
    if (spin_heure)
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_heure), 1);    /* heure par défaut = 1 */

    if (combo_cour)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_cour), -1);
    if (combo_centre)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), -1);
    if (combo_salle)
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_salle), -1);

    /* 3) Vider le treeview (cours disponibles) */
    if (treeview != NULL)
    {
        store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
        if (store != NULL)
            gtk_list_store_clear(store);
    }

    /* ⚠️ IMPORTANT : on ne touche à AUCUN GtkLabel ici
       => ton titre "* Formulaire d'inscription à un cours *" reste affiché. */

}



void
on_buttonAct1_clicked                  (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *treeview;

    treeview = lookup_widget(GTK_WIDGET(button), "treeview4");
    if (!treeview)
        return;

    /* ICI : utiliser le vrai nom de la fonction */
    afficher_inscriptions_cours(treeview);
}


void
on_button3_clicked                     (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget    *treeview;
    GtkListStore *store;

    treeview = lookup_widget(GTK_WIDGET(button), "treeview5");
    store    = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));

    if (store != NULL)
        gtk_list_store_clear(store);

}


void
on_buttonAct12_clicked                 (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *treeview;

    treeview = lookup_widget(GTK_WIDGET(button), "treeview5");

    /* Remplir la treeview à partir de reservation.txt */
    remplir_treeview_reservations(treeview);    
}
 




void
on_buttongoogle_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{
open_url("https://accounts.google.com/signin");

}


void
on_buttonApple_clicked                 (GtkButton       *button,
                                        gpointer         user_data)
{
open_url("https://appleid.apple.com/sign-in");
}


void
on_buttonFacebook_clicked              (GtkButton       *button,
                                        gpointer         user_data)
{
open_url("https://www.facebook.com/login/");
}


void
on_buttonaide_clicked                  (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_buttonfermer_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{
 gtk_main_quit();
}



void
on_btn_maps_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
   open_url("https://www.google.com/maps/search/?api=1&query=ESPRIT%20Ariana%20Tunisie");
}


void
on_buttonretour_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{
  GtkWidget *w_contact;
    GtkWidget *w_accueil;

    w_contact = gtk_widget_get_toplevel(GTK_WIDGET(button));

    w_accueil = create_Page_d_acceuil();
    gtk_widget_show(w_accueil);

    gtk_widget_hide(w_contact);


}


void
on_Fitnes_Center_Contact_Screen_show   (GtkWidget       *widget,
                                        gpointer         user_data)
{

}


void
on_buttoncode_clicked                  (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *w_contact;

    /* Créer la fenêtre Contact */
    w_contact = create_Fitnes_Center_Contact_Screen();

    /* Afficher */
    gtk_widget_show(w_contact);

}




void
on_YKradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_YKradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_YKcheckbuttonannuel_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_YKcheckbuttontri_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_YKcheckbuttonmensuel_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_ykradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_ykradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_ykcheckbuttonmensuel_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_ykcheckbuttontri_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_ykcheckbuttonannuel_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_YKbuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *entry_id;
    GtkWidget *parent;
    GtkWidget *dlg;
    const gchar *id_rech;
    char ligne[512];
    char old_id[30];
    int trouve = 0;
    FILE *f;
    int i;

    parent   = gtk_widget_get_toplevel(GTK_WIDGET(button));
    entry_id = lookup_widget(GTK_WIDGET(button), "YKentryidentifiant");
    if (!entry_id)
        return;

    id_rech = gtk_entry_get_text(GTK_ENTRY(entry_id));

    /* ID obligatoire */
    if (id_rech == NULL || *id_rech == '\0')
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
            "Erreur : ID obligatoire !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    /* ID chiffres seulement */
    for (i = 0; id_rech[i]; i++)
    {
        if (!g_ascii_isdigit(id_rech[i]))
        {
            dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Erreur : ID doit contenir uniquement des chiffres !");
            gtk_dialog_run(GTK_DIALOG(dlg));
            gtk_widget_destroy(dlg);
            return;
        }
    }

    /* Recherche dans membre.txt */
    f = fopen("membre.txt", "r");
    if (f)
    {
        while (fgets(ligne, sizeof(ligne), f))
        {
            if (sscanf(ligne, "%29[^;];", old_id) == 1 &&
                strcmp(old_id, id_rech) == 0)
            {
                trouve = 1;
                break;
            }
        }
        fclose(f);
    }

    if (trouve)
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_YES_NO,
            "Membre trouvé.\nVoulez-vous continuer ?");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
    }
    else
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Membre introuvable !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
    }
}


void
on_YObuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *entry_id, *entry_nom, *entry_prenom, *entry_adress, *entry_email;
    GtkWidget *spin_jour, *spin_mois, *spin_annee, *spin_age;
    GtkWidget *spin_poids, *spin_taille;
    GtkWidget *combo_maladie, *combo_centre;
    GtkWidget *radio_f, *radio_m;
    GtkWidget *check_annuel, *check_tri, *check_mensuel;
    GtkWidget *parent, *dlg;

    const gchar *id_rech;
    char id[30], nom[30], prenom[30];
    char maladie[50], adress[100], email[100], centre[10], abonnement[20];
    char sexe[5];
    int jour, mois, annee, age;
    float poids, taille;

    FILE *f;
    char ligne[512];
    int trouve = 0;

    parent = gtk_widget_get_toplevel(GTK_WIDGET(button));

    entry_id      = lookup_widget(GTK_WIDGET(button), "ykentryid");
    entry_nom     = lookup_widget(GTK_WIDGET(button), "ykentrynom");
    entry_prenom  = lookup_widget(GTK_WIDGET(button), "ykentryprenom");
    entry_adress  = lookup_widget(GTK_WIDGET(button), "ykentryadress");
    entry_email   = lookup_widget(GTK_WIDGET(button), "ykentryemail");

    spin_jour   = lookup_widget(GTK_WIDGET(button), "ykspinbuttonjour");
    spin_mois   = lookup_widget(GTK_WIDGET(button), "ykspinbuttonmois");
    spin_annee  = lookup_widget(GTK_WIDGET(button), "ykspinbuttonannee");
    spin_age    = lookup_widget(GTK_WIDGET(button), "ykspinbuttonage");
    spin_poids  = lookup_widget(GTK_WIDGET(button), "ykspinbuttonpoids");
    spin_taille = lookup_widget(GTK_WIDGET(button), "ykspinbuttontaille");

    combo_maladie = lookup_widget(GTK_WIDGET(button), "ykcomboboxmaladie");
    combo_centre  = lookup_widget(GTK_WIDGET(button), "ykcomboboxcentre");

    radio_f = lookup_widget(GTK_WIDGET(button), "ykradiobuttonf");
    radio_m = lookup_widget(GTK_WIDGET(button), "ykradiobuttonm");

    check_annuel  = lookup_widget(GTK_WIDGET(button), "ykcheckbuttonannuel");
    check_tri     = lookup_widget(GTK_WIDGET(button), "ykcheckbuttontri");
    check_mensuel = lookup_widget(GTK_WIDGET(button), "ykcheckbuttonmensuel");

    if (!entry_id) return;

    id_rech = gtk_entry_get_text(GTK_ENTRY(entry_id));
    if (!id_rech || *id_rech == '\0') return;

    f = fopen("membre.txt", "r");
    if (!f) return;

    while (fgets(ligne, sizeof(ligne), f))
    {
        if (sscanf(ligne,
            "%29[^;];%29[^;];%29[^;];%d;%d;%d;%d;%4[^;];%f;%f;%49[^;];%99[^;];%99[^;];%9[^;];%19[^\n]",
            id, nom, prenom,
            &jour, &mois, &annee,
            &age, sexe,
            &poids, &taille,
            maladie, adress, email,
            centre, abonnement) == 15)
        {
            if (strcmp(id, id_rech) == 0)
            {
                trouve = 1;
                break;
            }
        }
    }
    fclose(f);

    if (!trouve)
    {
        dlg = gtk_message_dialog_new(GTK_WINDOW(parent),
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Membre non trouvé !");
        gtk_dialog_run(GTK_DIALOG(dlg));
        gtk_widget_destroy(dlg);
        return;
    }

    gtk_entry_set_text(GTK_ENTRY(entry_nom), nom);
    gtk_entry_set_text(GTK_ENTRY(entry_prenom), prenom);
    gtk_entry_set_text(GTK_ENTRY(entry_adress), adress);
    gtk_entry_set_text(GTK_ENTRY(entry_email), email);

    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), jour);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), mois);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), annee);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_age), age);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_poids), poids);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_taille), taille);


    if (strcmp(sexe, "F") == 0)
    {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), TRUE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), FALSE);
    }
    else
    {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_m), TRUE);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_f), FALSE);
    }

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_annuel), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_tri), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_mensuel), FALSE);


       
    if      (strcmp(maladie,"Chronique")==0)    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),0);
    else if (strcmp(maladie,"genetique")==0)    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),1);
    else if (strcmp(maladie,"metaboliques")==0) gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),2);
    else if (strcmp(maladie,"cancer")==0)       gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),3);
    else if (strcmp(maladie,"traumatique")==0)  gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),4);
    else if (strcmp(maladie,"Handicape")==0)    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),5);
    else if (strcmp(maladie,"Sein")==0)         gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie),6);
    else gtk_combo_box_set_active(GTK_COMBO_BOX(combo_maladie), -1);


    if (strcmp(abonnement,"Annuel")==0)
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_annuel), TRUE);
    else if (strcmp(abonnement,"Trimestriel")==0)
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_tri), TRUE);
    else if (strcmp(abonnement,"Mensuel")==0)
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_mensuel), TRUE);

    if (centre[0]>='A' && centre[0]<='F')
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo_centre), centre[0]-'A');
}

void
on_YKbuttonretourner_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *notebook;

    /* نجيب notebook2 من الواجهة */
    notebook = lookup_widget(GTK_WIDGET(button), "notebook2");
    if (!notebook) return;

    /* نرجّع لصفحة Ajouter (page 0) */
    gtk_notebook_set_current_page(GTK_NOTEBOOK(notebook), 0);
}

void
on_YObuttonactualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *treeview;
    treeview = lookup_widget(GTK_WIDGET(button), "YKtreeview");
    remplir_treeview_membres(treeview);
}


void
on_ykentrymot_hide                     (GtkWidget       *widget,
                                        gpointer         user_data)
{

}


void
on_ykentrycon_hide                     (GtkWidget       *widget,
                                        gpointer         user_data)
{

}




void
on_yobuttonenregistrer_clicked         (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *e_id    = lookup_widget(GTK_WIDGET(button), "ykentryid");
    GtkWidget *e_nom   = lookup_widget(GTK_WIDGET(button), "ykentrynompr");
    GtkWidget *e_email = lookup_widget(GTK_WIDGET(button), "ykentryemail");
    GtkWidget *e_mdp   = lookup_widget(GTK_WIDGET(button), "ykentrymot");
    GtkWidget *e_conf  = lookup_widget(GTK_WIDGET(button), "ykentrycon");

    const char *id    = gtk_entry_get_text(GTK_ENTRY(e_id));
    const char *nom   = gtk_entry_get_text(GTK_ENTRY(e_nom));
    const char *email = gtk_entry_get_text(GTK_ENTRY(e_email));
    const char *mdp   = gtk_entry_get_text(GTK_ENTRY(e_mdp));
    const char *conf  = gtk_entry_get_text(GTK_ENTRY(e_conf));

    /* Vérification champs vides */
    if (strlen(id) == 0 || strlen(nom) == 0 ||
        strlen(email) == 0 || strlen(mdp) == 0 || strlen(conf) == 0)
    {
        GtkWidget *d = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Veuillez remplir tous les champs !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* Vérification mot de passe */
    if (strcmp(mdp, conf) != 0)
    {
        GtkWidget *d = gtk_message_dialog_new(
            NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Les mots de passe ne correspondent pas !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* Enregistrement fichier */
    FILE *f = fopen("membre_login.txt", "a");
    if (!f)
        return;

    fprintf(f, "%s;%s;%s;%s\n", id, nom, email, mdp);
    fclose(f);

    GtkWidget *d = gtk_message_dialog_new(
        NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Inscription réussie !");
    gtk_dialog_run(GTK_DIALOG(d));
    gtk_widget_destroy(d);


}


void
on_YObuttonannuler_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(GTK_WIDGET(button), "ykentryid")), "");
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(GTK_WIDGET(button), "ykentrynompr")), "");
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(GTK_WIDGET(button), "ykentryemail")), "");
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(GTK_WIDGET(button), "ykentrymot")), "");
    gtk_entry_set_text(GTK_ENTRY(lookup_widget(GTK_WIDGET(button), "ykentrycon")), "");
}


void
on_YOcheckbuttonaffichage_toggled      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
    GtkWidget *entry_mdp  = lookup_widget(GTK_WIDGET(togglebutton), "ykentrymot");
    GtkWidget *entry_conf = lookup_widget(GTK_WIDGET(togglebutton), "ykentrycon");

    gboolean active = gtk_toggle_button_get_active(togglebutton);

    gtk_entry_set_visibility(GTK_ENTRY(entry_mdp), active);
    gtk_entry_set_visibility(GTK_ENTRY(entry_conf), active);
}



void
on_ykbuttonapple_clicked               (GtkButton       *button,
                                        gpointer         user_data)
{
open_url("https://appleid.apple.com/sign-in");
}


void
on_ykbuttongoogle_clicked              (GtkButton       *button,
                                        gpointer         user_data)
{
open_url("https://accounts.google.com/signin");
}


void
on_ykbuttonfacebook_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
open_url("https://www.facebook.com/login/");
}


void
on_yocheckbuttonaffiche_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
    GtkWidget *entry_pass;

    entry_pass = lookup_widget(GTK_WIDGET(togglebutton), "YKentrypass");

    gtk_entry_set_visibility(GTK_ENTRY(entry_pass),
                             gtk_toggle_button_get_active(togglebutton));
}


int email_valide(const char *email)
{
    const char *at, *dot;

    if (!email || *email == '\0')
        return 0;

    at  = strchr(email, '@');
    dot = strrchr(email, '.');

    if (!at || !dot || at > dot)
        return 0;

    return 1;
}

/* =======================
   Changer couleur entry
   ======================= */
void set_entry_color(GtkWidget *entry, const char *color)
{
    GdkColor col;
    gdk_color_parse(color, &col);
    gtk_widget_modify_base(entry, GTK_STATE_NORMAL, &col);
}

/* =======================
   Dialog erreur
   ======================= */
void show_error(GtkWidget *parent, const char *msg)
{
    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_ERROR,
        GTK_BUTTONS_OK,
        "%s", msg);

    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

int verifier_login(const char *email, const char *pass)
{
    FILE *f;
    char id[50], nom[100], e[100], p[100];

    f = fopen("membre_login.txt", "r");
    if (f == NULL)
        return 0;

    while (fscanf(f, "%49[^;];%99[^;];%99[^;];%99[^\n]\n",
                  id, nom, e, p) == 4)
    {
        if (strcmp(e, email) == 0 && strcmp(p, pass) == 0)
        {
            fclose(f);
            return 1; // ✔️ email + mot de passe صحيحين
        }
    }

    fclose(f);
    return 0; // ❌ غلط
}







/* =======================
   Bouton CONNECTER
   ======================= */
void
on_YObuttonconnecter_clicked(GtkButton *button, gpointer user_data)

{
    GtkWidget *entry_email;
    GtkWidget *entry_pass;
    GtkWidget *win_login;
    GtkWidget *win_espace;

    const char *email;
    const char *pass;

    entry_email = lookup_widget(GTK_WIDGET(button), "YKentryemail");
    entry_pass  = lookup_widget(GTK_WIDGET(button), "YKentrypass");

    email = gtk_entry_get_text(GTK_ENTRY(entry_email));
    pass  = gtk_entry_get_text(GTK_ENTRY(entry_pass));

    // ✔️ إذا صحيحين → افتح espace membre
    if (verifier_login(email, pass))
    {
        win_espace = create_Espace_membre(); // أو create_Espace_entraineur
        gtk_widget_show(win_espace);

        win_login = gtk_widget_get_toplevel(GTK_WIDGET(button));
        gtk_widget_hide(win_login);
    }
    else
    {
        // ❌ غالط → رسالة خطأ
        GtkWidget *dialog;
        dialog = gtk_message_dialog_new(
            GTK_WINDOW(gtk_widget_get_toplevel(GTK_WIDGET(button))),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Email ou mot de passe incorrect"
        );
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

void
on_radiobuttonmatin_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_radiobuttonapres_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_radiobuttonsoir_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_checkbuttondebutant_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_checkbuttonintermediaire_toggled    (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_checkbuttonavancee_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}
static void coach_treeview_init(GtkWidget *treeview);
static void remplir_treeview_coach(GtkWidget *treeview);

enum {
    YK_COL_COACH = 0,
    YK_COL_SEANCES,
    YK_COL_DUREE,
    YK_COL_DISPO,
    YK_COL_TYPE,
    YK_COL_OBJECTIF,
    YK_N_COLS
};

static void coach_treeview_init(GtkWidget *treeview)
{
    GtkCellRenderer   *renderer;
    GtkTreeViewColumn *column;
    GtkListStore      *store;
    GList             *cols;

    if (!treeview) return;

    /* ما نعاودوش إنشاء الأعمدة */
    cols = gtk_tree_view_get_columns(GTK_TREE_VIEW(treeview));
    if (cols != NULL)
    {
        g_list_free(cols);
        return;
    }
    g_list_free(cols);

    /* model */
    store = gtk_list_store_new(
        YK_N_COLS,
        G_TYPE_STRING, /* Coach */
        G_TYPE_STRING, /* Séances */
        G_TYPE_STRING, /* Durée */
        G_TYPE_STRING, /* Dispo */
        G_TYPE_STRING, /* Type */
        G_TYPE_STRING  /* Objectif */
    );

    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);

    /* Coach */
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes(
        "Coach", renderer, "text", YK_COL_COACH, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    /* Séances */
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes(
        "Séances", renderer, "text", YK_COL_SEANCES, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    /* Durée */
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes(
        "Durée", renderer, "text", YK_COL_DUREE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    /* Disponibilité */
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes(
        "Dispo", renderer, "text", YK_COL_DISPO, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    /* Type */
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes(
        "Type", renderer, "text", YK_COL_TYPE, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    /* Objectif */
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes(
        "Objectif", renderer, "text", YK_COL_OBJECTIF, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
}


static void remplir_treeview_coach(GtkWidget *treeview)
{
    GtkListStore *store;
    GtkTreeIter iter;
    FILE *f;
    char line[512];

    if (!treeview) return;

    coach_treeview_init(treeview);

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
    if (!store) return;

    gtk_list_store_clear(store);

    f = fopen("demande_coach.txt", "r");
    if (!f) return;

    while (fgets(line, sizeof(line), f))
    {
        char coach[50], seances[10], duree[10];
        char dispo[30], type[50], objectif[100];

        if (line[0] == '\n' || line[0] == '#')
            continue;

        if (sscanf(line,
            "%49[^;];%9[^;];%9[^;];%29[^;];%49[^;];%99[^\n]",
            coach, seances, duree, dispo, type, objectif) != 6)
        {
            continue;
        }

        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
            YK_COL_COACH,    coach,
            YK_COL_SEANCES,  seances,
            YK_COL_DUREE,    duree,
            YK_COL_DISPO,    dispo,
            YK_COL_TYPE,     type,
            YK_COL_OBJECTIF, objectif,
            -1);
    }

    fclose(f);
}




void
on_YKbuttonactulise_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *treeview;
    treeview = lookup_widget(GTK_WIDGET(button), "yktreeviewcoach");
    remplir_treeview_coach(treeview);
}

void
on_YKentrypass_hide                    (GtkWidget       *widget,
                                        gpointer         user_data)
{

}



static gchar* get_active_text_from_combobox(GtkComboBox *combo)
{
    GtkTreeIter iter;
    GtkTreeModel *model;
    gchar *text = NULL;

    if (!combo) return NULL;

    model = gtk_combo_box_get_model(combo);
    if (gtk_combo_box_get_active_iter(combo, &iter))
        gtk_tree_model_get(model, &iter, 0, &text, -1); // column 0

    return text; // لازم g_free بعد الاستعمال
}



void
on_buttondemander_clicked              (GtkButton       *button,
                                        gpointer         user_data)
{
  
}


void on_buttonannuler_clicked(GtkButton *button, gpointer user_data)

{
    GtkWidget *spin_seance, *spin_duree;
    GtkWidget *entry_objectif;
    GtkWidget *radio_matin;
    GtkWidget *check_debutant, *check_inter, *check_avance;

    /* نجيب الwidgets */
    spin_seance = lookup_widget(GTK_WIDGET(button), "spinbuttonseance");
    spin_duree  = lookup_widget(GTK_WIDGET(button), "spinbuttonduree");
    entry_objectif = lookup_widget(GTK_WIDGET(button), "entry56");

    radio_matin = lookup_widget(GTK_WIDGET(button), "radiobuttonmatin");

    check_debutant = lookup_widget(GTK_WIDGET(button), "checkbuttondebutant");
    check_inter    = lookup_widget(GTK_WIDGET(button), "checkbuttonintermediaire");
    check_avance   = lookup_widget(GTK_WIDGET(button), "checkbuttonavancee");

    /* reset */
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_seance), 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_duree), 1);

    gtk_entry_set_text(GTK_ENTRY(entry_objectif), "");

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_matin), TRUE);

    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_debutant), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_inter), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_avance), FALSE);

}



void
on_buttonover_clicked                  (GtkButton       *button,
                                        gpointer         user_data)
{
 
}


void
on_YKbuttondemander_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
    GtkWidget *wcoach, *wtype, *wspin_seance, *wspin_duree, *wobj;
    GtkWidget *rmatin, *rapres, *rsoir;
    GtkWidget *cdeb, *cinter, *cav;
    gchar *coach = NULL, *type = NULL;
    const gchar *objectif;
    int nb_seances, duree;
    const char *dispo = "Matin";
    char niveau[64] = "";

    // widgets (بالـ names متاع Glade اللي في الصور)
    wcoach       = lookup_widget(GTK_WIDGET(button), "comboboxcoach");
    wtype        = lookup_widget(GTK_WIDGET(button), "comboboxtype");
    wspin_seance = lookup_widget(GTK_WIDGET(button), "spinbuttonseance");
    wspin_duree  = lookup_widget(GTK_WIDGET(button), "spinbuttonduree");
    wobj         = lookup_widget(GTK_WIDGET(button), "entry56");

    rmatin = lookup_widget(GTK_WIDGET(button), "radiobuttonmatin");
    rapres = lookup_widget(GTK_WIDGET(button), "radiobuttonapres");
    rsoir  = lookup_widget(GTK_WIDGET(button), "radiobuttonsoir");

    cdeb   = lookup_widget(GTK_WIDGET(button), "checkbuttondebutant");
    cinter = lookup_widget(GTK_WIDGET(button), "checkbuttonintermediaire");
    cav    = lookup_widget(GTK_WIDGET(button), "checkbuttonavancee");

    // values
    coach = get_active_text_from_combobox(GTK_COMBO_BOX(wcoach));
    type  = get_active_text_from_combobox(GTK_COMBO_BOX(wtype));

    nb_seances = (int)gtk_spin_button_get_value(GTK_SPIN_BUTTON(wspin_seance));
    duree      = (int)gtk_spin_button_get_value(GTK_SPIN_BUTTON(wspin_duree));
    objectif   = gtk_entry_get_text(GTK_ENTRY(wobj));

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(rapres))) dispo = "Apres-midi";
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(rsoir)))  dispo = "Soir";

    // niveau (checkbuttons)
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(cdeb)))   strcat(niveau, "Debutant ");
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(cinter))) strcat(niveau, "Intermediaire ");
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(cav)))    strcat(niveau, "Avancee ");

    // validation بسيطة
    if (!coach || strlen(coach) == 0 || !type || strlen(type) == 0) {
        GtkWidget *md = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                           GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
                           "Choisissez un coach et un type.");
        gtk_dialog_run(GTK_DIALOG(md));
        gtk_widget_destroy(md);
        if (coach) g_free(coach);
        if (type)  g_free(type);
        return;
    }
    if (strlen(niveau) == 0) strcpy(niveau, "Non precise");

    // write to demande_coach.txt فقط (ما نزيدوش في coach.txt)
    FILE *f = fopen("demande_coach.txt", "a");
    if (!f) {
        GtkWidget *md = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                           GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                           "Impossible d'ouvrir demande_coach.txt");
        gtk_dialog_run(GTK_DIALOG(md));
        gtk_widget_destroy(md);
        if (coach) g_free(coach);
        if (type)  g_free(type);
        return;
    }

    // سطر واحد واضح
    fprintf(f, "%s;%d;%d;%s;%s;%s\n",
            coach, nb_seances, duree, dispo, type, objectif);
    fclose(f);

    GtkWidget *ok = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL,
                    GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                    "Demande envoyee !");
    gtk_dialog_run(GTK_DIALOG(ok));
    gtk_widget_destroy(ok);



    g_free(coach);
    g_free(type);
}


