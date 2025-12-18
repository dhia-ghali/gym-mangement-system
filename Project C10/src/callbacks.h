#ifndef CALLBACKS_H
#define CALLBACKS_H
#include <gtk/gtk.h>
#include "membre.h"

void
on_buttonValiderAjout_clicked         (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_button146_clicked                   (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_button147_clicked                   (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_button110_clicked                   (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_treeview19_row_activated            (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);

void
on_treeview19_selection_changed        (GtkTreeSelection *selection,
                                        gpointer         user_data);

void
on_treeview12_row_activated            (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);
void
on_button94_clicked                    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_button68_clicked                    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_button69_clicked                    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_button70_clicked                    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_modif_membre_show                   (GtkWidget       *widget,
                                        gpointer         user_data);
void
on_recherche_membre_show               (GtkWidget       *widget,
                                        gpointer         user_data);

/* New MEMBRE window functions */
void
on_MEMBRE_show                         (GtkWidget       *widget,
                                        gpointer         user_data);
void
on_button90_clicked                    (GtkWidget       *objet_graphique,
                                        gpointer         user_data);
void
on_treeview9_row_activated             (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data);
void
on_checkbutton9_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
void
on_checkbutton10_toggled               (GtkToggleButton *togglebutton,
                                        gpointer         user_data);
void
on_combobox7_changed                   (GtkComboBox     *combobox,
                                        gpointer         user_data);

/* Window delete event handlers */
gboolean
on_ajout_membre_delete_event          (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);
gboolean
on_modif_membre_delete_event          (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);
gboolean
on_recherche_membre_delete_event      (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);
gboolean
on_ADMIN__delete_event                (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);
gboolean
on_MEMBRE_delete_event                (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);
gboolean
on_ENTRAINEUR_delete_event            (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);
gboolean
on_login_delete_event                 (GtkWidget       *widget,
                                       GdkEvent        *event,
                                       gpointer         user_data);

/* Helper function */
void populate_treeview(GtkWidget *treeview, Member *members, int count);

/* Helper function to load all members */
int load_all_members(Member **members);

/* Helper function to populate entraineurs treeview */
void populate_entraineurs_treeview(GtkWidget *treeview, Entraineur *entraineurs, int count);

/* Helper function to filter and display entraineurs */
void filter_and_display_entraineurs(GtkWidget *window);

/* Background function */
void set_window_background_simple(GtkWidget *window, const char *image_path);
void on_button67_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button115_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button121_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button62_clicked(GtkWidget *objet_graphique, gpointer user_data);
#endif
