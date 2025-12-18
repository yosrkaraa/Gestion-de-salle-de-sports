#ifndef CALLBACKS_H
#define CALLBACKS_H
#include <gtk/gtk.h>
#include "membre.h"
#include "entraineur.h"




void on_YKbuttonajouter_clicked (GtkWidget *button, gpointer user_data);
void on_YKbuttonAnnuler_clicked (GtkWidget *button, gpointer user_data);

void
on_YKbuttonrechercher_clicked          (GtkButton *button, gpointer  user_data);



void
on_YKbuttoned_clicked                  (GtkButton       *button,
                                        gpointer         user_data);



void
on_Ykbuttonann_clicked                  (GtkButton *button, gpointer user_data);



void
on_YKbuttonsupprimer_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_YKbuttonraf_clicked                 (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonannuler_clicked               (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonenregistrer_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonconnecter_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttondemander_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_SMbuttonajouter_clicked             (GtkWidget *button, gpointer user_data);

void
on_SMbuttonannuler_clicked             (GtkWidget *button, gpointer user_data);

void
on_smbuttonmodifier_clicked            (GtkWidget *button, gpointer user_data);

void
on_smbuttonrechercher_clicked          (GtkWidget *button, gpointer user_data);

void
on_smbuttonannuler_clicked             (GtkWidget *button, gpointer user_data);

void
on_SMbuttonrechercher_clicked          (GtkWidget *button, gpointer user_data);

void
on_SMbuttonsupprimer_clicked           (GtkWidget *button, gpointer user_data);

void
on_SMbuttonAnnuler_clicked             (GtkWidget *button, gpointer user_data);

void
on_SMbuttonenregistrer_clicked         (GtkWidget *button, gpointer user_data);

void
on_SMbuttonconnecter_clicked           (GtkWidget *button, gpointer user_data);

void
on_sabuttoninscrire_clicked            (GtkWidget *button, gpointer user_data);

void
on_sabuttonannuler_clicked             (GtkWidget *button, gpointer user_data);

void
on_SAbuttonannuler_clicked             (GtkWidget *button, gpointer user_data);

void
on_SAbuttonR__server_clicked           (GtkWidget *button, gpointer user_data);


void
on_SMradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_SMradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_SMcheckbuttonactif_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_SMcheckbuttoninactif_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smcheckbuttonactif_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smcheckbuttoninactif_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

#endif






void
on_SMbuttonRetour_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_SMbuttonActualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data);


void
on_FOradiobuttonind_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_FOradiobuttoncollectif_toggled      (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_FOcheckbuttondeb_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_FOcheckbuttoninter_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_FOcheckbuttonava_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_FObuttonannuler_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_FObuttonajouter_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_radiobuttonind_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_foradiobuttoncolle_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_focheckbuttondeb_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_focheckbuttonint_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_focheckbuttonav_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_FObuttonmodifier_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_fobuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_FObuttonsupprimer_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_FObuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_FObuttonretourner_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_FObuttonractualiser_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_fobuttonannuler_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_PabuttonAdm_clicked                 (GtkButton *button, gpointer user_data);

void
on_PabuttonEnt_clicked                 (GtkButton *button, gpointer user_data);

void
on_PabuttonMem_clicked                 (GtkButton *button, gpointer user_data);

void
on_PabuttonQUI_clicked                 (GtkButton *button, gpointer user_data);

void
on_SMradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_SMradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_SMradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_smradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_buttonAC_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonEX_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_ykbuttonActualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_ykbuttonexporter_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_checkbuttonafficher2_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_checkbuttonafficher_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
void
on_fixed19_show(GtkWidget *widget, gpointer user_data);

void
on_fixed19_show                        (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_SMentrymot_hide                     (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_SMentryconf_hide                    (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_smentrymot_hide                     (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_buttonclear1_clicked                (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonAct1_clicked                  (GtkButton       *button,
                                        gpointer         user_data);

void
on_button3_clicked                     (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonAct12_clicked                 (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttongoogle_clicked                (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonApple_clicked                 (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonFacebook_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonaide_clicked                  (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonfermer_clicked                (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_maps_enter                      (GtkButton       *button,
                                        gpointer         user_data);

void
on_btn_maps_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_buttonretour_clicked                (GtkButton       *button,
                                        gpointer         user_data);

void
on_Fitnes_Center_Contact_Screen_show   (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_buttoncode_clicked                  (GtkButton       *button,
                                        gpointer         user_data);

/*void
on_sabuttoninscrire_clicked            (GtkButton       *button,
                                        gpointer         user_data);*/

void
on_YKradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YKradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YKcheckbuttonannuel_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YKcheckbuttontri_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YKcheckbuttonmensuel_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ykradiobuttonf_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ykradiobuttonm_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ykcheckbuttonmensuel_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ykcheckbuttontri_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ykcheckbuttonannuel_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YObuttonrechercher_clicked          (GtkButton       *button,
                                        gpointer         user_data);

void
on_YKbuttonretourner_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_YObuttonactualiser_clicked          (GtkButton       *button,
                                        gpointer         user_data);

static void membres_treeview_init(GtkWidget *treeview);
static void remplir_treeview_membres(GtkWidget *treeview);

void
on_ykentrymot_hide                     (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_ykentrycon_hide                     (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_yobuttonenregistrer_clicked         (GtkButton       *button,
                                        gpointer         user_data);

void
on_YObuttonannuler_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_YOcheckbuttonaffichage_toggled      (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_ykbuttonapple_clicked               (GtkButton       *button,
                                        gpointer         user_data);

void
on_ykbuttongoogle_clicked              (GtkButton       *button,
                                        gpointer         user_data);

void
on_ykbuttonfacebook_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_yocheckbuttonaffiche_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YObuttonconnecter_clicked           (GtkButton       *button,
                                        gpointer         user_data);

void
on_radiobuttonmatin_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_radiobuttonapres_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_radiobuttonsoir_clicked             (GtkButton       *button,
                                        gpointer         user_data);

void
on_checkbuttondebutant_toggled         (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_checkbuttonintermediaire_toggled    (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_checkbuttonavancee_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data);

void
on_YKbuttonactulise_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_YKentrypass_hide                    (GtkWidget       *widget,
                                        gpointer         user_data);

void
on_buttonover_clicked                  (GtkButton       *button,
                                        gpointer         user_data);

void
on_YKbuttondemander_clicked            (GtkButton       *button,
                                        gpointer         user_data);
