#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <gtk/gtk.h>

/* Callbacks pour Ajouter */
void on_button17_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button16_clicked(GtkWidget *objet_graphique, gpointer user_data);

/* Callbacks pour Rechercher */
void on_button151_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_treeview22_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                  GtkTreeViewColumn *column, gpointer user_data);

/* Callbacks pour Modifier/Supprimer */
void on_treeview21_realize(GtkWidget *widget, gpointer user_data);
void on_treeview21_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                  GtkTreeViewColumn *column, gpointer user_data);
void on_button148_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button149_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_modif_entraineur_show(GtkWidget *widget, gpointer user_data);
void on_Recherche_entraineur_show(GtkWidget *widget, gpointer user_data);

/* Inscription cours (coach) */
void on_inscrire_cours_show(GtkWidget *widget, gpointer user_data);
void on_treeview_cours_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                     GtkTreeViewColumn *column, gpointer user_data);
void on_button_inscrire_cours_clicked(GtkWidget *objet_graphique, gpointer user_data);
void configurer_treeview_inscrire(GtkWidget *treeview);
void afficher_cours_inscrire(GtkWidget *treeview);


void on_button115_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button116_clicked(GtkWidget *objet_graphique, gpointer user_data);
void on_button67_clicked(GtkWidget *objet_graphique, gpointer user_data);
#endif /* CALLBACKS_H */
