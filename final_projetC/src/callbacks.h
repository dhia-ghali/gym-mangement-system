#ifndef CALLBACKS_H
#define CALLBACKS_H

#include <gtk/gtk.h>

// Global variable for member ID - ADD THIS
extern int current_member_id;


// Course management functions
void charger_cours_dans_treeview(GtkWidget *treeview);
void on_btn_login_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_register_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_admin_rechercher_cours_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_admin_supprimer_cours_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_admin_modifier_cours_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_admin_ajouter_cours_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_admin_cours_back_login_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_modifier_cours_chercher_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_modifier_cours_enregistrer_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_modifier_cours_annuler_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_ajouter_cours_enregistrer_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_ajouter_cours_annuler_clicked(GtkWidget *objet, gpointer user_data);
void on_treeview_cours_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                     GtkTreeViewColumn *column, gpointer user_data);

// Member interface functions
void on_btn_member_view_courses_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_member_register_course_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_member_view_my_courses_clicked(GtkWidget *objet, gpointer user_data);
void on_btn_member_logout_clicked(GtkWidget *objet, gpointer user_data);

// Utility functions
void treeview_vider(GtkWidget *treeview);
void treeview_init_columns(GtkWidget *treeview, 
                          const char *column_titles[], 
                          int num_columns);
void treeview_ajouter_ligne(GtkWidget *treeview, gchar *valeurs[], int num_columns);
gboolean treeview_get_selected_row(GtkWidget *treeview, gchar *values[], int num_columns);
void treeview_supprimer_selection(GtkWidget *treeview);
void afficher_message(GtkWidget *widget, const char *type, const char *message);
void vider_formulaire(GtkWidget *parent);
void fermer_fenetre(GtkWidget *widget);
void retour_vers_login(GtkWidget *widget);
gboolean demander_confirmation(GtkWidget *parent, const char *titre, const char *message);

#endif /* CALLBACKS_H */
