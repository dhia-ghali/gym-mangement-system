
#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <gtk/gtk.h>
#include "centre.h"

// ============================================================================

// CALLBACKS POUR AJOUTER UN CENTRE
// ==============================
//==============================================


void on_button100_clicked(GtkWidget *objet_graphique, gpointer user_data);

// ==============================
//==============================================

// CALLBACKS POUR MODIFIER UN CENTRE
// ==============================
//==============================================


void setup_treeview18(GtkWidget *treeview);

void afficher_centres_treeview18(
GtkWidget *treeview);

void on_Modifier_centre_show(GtkWidget *objet_graphique, gpointer user_data);

void ouvrir_dialogue_modification(GtkWidget *parent_window, centre c, GtkWidget *treeview);


void on_button111_clicked(GtkWidget *objet_graphique, gpointer user_data);

// ==============================
//==============================================

// CALLBACKS POUR SUPPRIMER UN CENTRE
// ==============================
//==============================================


void setup_treeview20(GtkWidget *treeview);

void afficher_centres_treeview20_filtre(GtkWidget *objet_graphique);

void on_supprimer_centre_show(GtkWidget *objet_graphique, gpointer user_data);


void on_button86_clicked(GtkWidget *objet_graphique, gpointer user_data);

void on_entry110_activate(GtkWidget *entry, gpointer user_data);

// ==============================
//==============================================

// CALLBACKS POUR RECHERCHER UN CENTRE
// ==============================
//==============================================


void setup_treeview15(GtkWidget *treeview);

void afficher_centres_treeview15(
GtkWidget *treeview);

void remplir_combobox8_villes(GtkWidget *combo);

void filtrer_treeview15_par_ville(GtkWidget *objet_graphique);

void on_Recherche_centre_show(GtkWidget *objet_graphique, gpointer user_data);

void on_combobox8_changed(GtkComboBox *combobox, gpointer user_data);


void on_button87_clicked(GtkWidget *objet_graphique, gpointer user_data);

// ============================================================================
// CALLBACKS POUR LA FENÊTRE ENTRAINEUR
// ============================================================================

gboolean verifier_centre_existe(const gchar *nom_centre);

void remplir_combobox5_centres(GtkWidget *combo);

void remplir_combobox6_specialites(GtkWidget *combo);

void on_ENTRAINEUR_show(GtkWidget *objet_graphique, gpointer user_data);

void on_combobox5_changed(GtkComboBox *combobox, gpointer user_data);

void on_combobox6_changed(GtkComboBox *combobox, gpointer user_data);

void on_radiobutton17_toggled(GtkToggleButton *togglebutton, gpointer user_data);

void on_radiobutton18_toggled(GtkToggleButton *togglebutton, gpointer user_data);

void on_button88_clicked(GtkWidget *objet_graphique, gpointer user_data);
// ============================================================================
// CALLBACKS POUR NAVIGATION DEPUIS LA FENÊTRE ADMIN
// ============================================================================

void on_button121_clicked(GtkWidget *objet_graphique, gpointer user_data);

void on_button122_clicked(GtkWidget *objet_graphique, gpointer user_data);

void on_button123_clicked(GtkWidget *objet_graphique, gpointer user_data);

void on_button120_clicked(GtkWidget *objet_graphique, gpointer user_data);



// ============================================================================
// CALLBACKS POUR ROW ACTIVATED (TREEVIEWS)
// ============================================================================

void on_treeview20_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data);

void on_treeview18_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data);

void on_treeview15_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data);
#endif /* CALLBACKS_H */
