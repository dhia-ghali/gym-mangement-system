#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "common.h"
#include "cours.h"

int current_member_id = 0;

// Utility functions
void treeview_vider(GtkWidget *treeview)
{
    GtkTreeModel *model = gtk_tree_view_get_model(GTK_TREE_VIEW(treeview));
    if (model != NULL) {
        if (GTK_IS_LIST_STORE(model)) {
            gtk_list_store_clear(GTK_LIST_STORE(model));
        } else if (GTK_IS_TREE_STORE(model)) {
            gtk_tree_store_clear(GTK_TREE_STORE(model));
        }
    }
}

void treeview_init_columns(GtkWidget *treeview, 
                          const char *column_titles[], 
                          int num_columns)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkListStore *store;
    int i;
    
    // Remove existing columns
    GList *columns = gtk_tree_view_get_columns(GTK_TREE_VIEW(treeview));
    GList *iter;
    for (iter = columns; iter != NULL; iter = iter->next) {
        gtk_tree_view_remove_column(GTK_TREE_VIEW(treeview), GTK_TREE_VIEW_COLUMN(iter->data));
    }
    g_list_free(columns);
    
    // Create column types
    GType *column_types = g_new(GType, num_columns);
    for (i = 0; i < num_columns; i++) {
        column_types[i] = G_TYPE_STRING;
    }
    
    store = gtk_list_store_newv(num_columns, column_types);
    g_free(column_types);
    
    // Add new columns
    for (i = 0; i < num_columns; i++) {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes(
            column_titles[i], 
            renderer, 
            "text", i, 
            NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
    }
    
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

void treeview_ajouter_ligne(GtkWidget *treeview, gchar *valeurs[], int num_columns)
{
    GtkTreeIter iter;
    GtkListStore *store;
    int i;
    
    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
    gtk_list_store_append(store, &iter);
    
    for (i = 0; i < num_columns; i++) {
        gtk_list_store_set(store, &iter, i, valeurs[i], -1);
    }
}

gboolean treeview_get_selected_row(GtkWidget *treeview, gchar *values[], int num_columns)
{
    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;
    int i;
    
    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        for (i = 0; i < num_columns; i++) {
            gchar *value = NULL;
            gtk_tree_model_get(model, &iter, i, &value, -1);
            values[i] = value;
        }
        return TRUE;
    }
    return FALSE;
}

void treeview_supprimer_selection(GtkWidget *treeview)
{
    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_list_store_remove(GTK_LIST_STORE(model), &iter);
    }
}

void afficher_message(GtkWidget *widget, const char *type, const char *message)
{
    GtkWidget *toplevel = gtk_widget_get_toplevel(widget);
    GtkMessageType msg_type;
    
    if (strcmp(type, "erreur") == 0)
        msg_type = GTK_MESSAGE_ERROR;
    else if (strcmp(type, "avertissement") == 0)
        msg_type = GTK_MESSAGE_WARNING;
    else
        msg_type = GTK_MESSAGE_INFO;
    
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(toplevel),
                                               GTK_DIALOG_MODAL,
                                               msg_type,
                                               GTK_BUTTONS_OK,
                                               "%s", message);
    
    gtk_window_set_title(GTK_WINDOW(dialog), "Message");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

void vider_formulaire(GtkWidget *parent)
{
    if (!parent) return;
    
    GList *children = gtk_container_get_children(GTK_CONTAINER(parent));
    GList *iter;
    
    for (iter = children; iter != NULL; iter = iter->next)
    {
        GtkWidget *widget = GTK_WIDGET(iter->data);
        if (GTK_IS_ENTRY(widget))
        {
            gtk_entry_set_text(GTK_ENTRY(widget), "");
        }
        else if (GTK_IS_COMBO_BOX(widget))
        {
            gtk_combo_box_set_active(GTK_COMBO_BOX(widget), 0);
        }
        else if (GTK_IS_SPIN_BUTTON(widget))
        {
            gtk_spin_button_set_value(GTK_SPIN_BUTTON(widget), 0);
        }
        else if (GTK_IS_TOGGLE_BUTTON(widget))
        {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(widget), FALSE);
        }
        else if (GTK_IS_TEXT_VIEW(widget))
        {
            GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(widget));
            gtk_text_buffer_set_text(buffer, "", 0);
        }
    }
    
    g_list_free(children);
}

void fermer_fenetre(GtkWidget *widget)
{
    GtkWidget *window = gtk_widget_get_toplevel(widget);
    if (GTK_IS_WINDOW(window))
    {
        gtk_widget_destroy(window);
    }
}

void retour_vers_login(GtkWidget *widget)
{
    GtkWidget *current_window = gtk_widget_get_toplevel(widget);
    GtkWidget *login_window = create_Login();
    
    if (login_window != NULL)
    {
        gtk_widget_show_all(login_window);
        if (current_window != NULL && GTK_IS_WINDOW(current_window))
        {
            gtk_widget_destroy(current_window);
        }
    }
}

gboolean demander_confirmation(GtkWidget *parent, const char *titre, const char *message)
{
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(gtk_widget_get_toplevel(parent)),
                                               GTK_DIALOG_MODAL,
                                               GTK_MESSAGE_QUESTION,
                                               GTK_BUTTONS_YES_NO,
                                               "%s", message);
    
    gtk_window_set_title(GTK_WINDOW(dialog), titre);
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    
    return (response == GTK_RESPONSE_YES);
}

// Login
void on_btn_login_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *entry_username;
    GtkWidget *entry_password;
    GtkWidget *checkbutton_robot;
    const char *username;
    const char *password;
    gboolean is_robot;
    char user_type[20];
    int user_id;
    GtkWidget *login_window;
    
    entry_username = lookup_widget(objet, "entry2");
    entry_password = lookup_widget(objet, "entry3");
    checkbutton_robot = lookup_widget(objet, "checkbutton33");
    
    if (!entry_username || !entry_password || !checkbutton_robot) {
        afficher_message(objet, "erreur", "Erreur interne: widgets non trouvés");
        return;
    }
    
    username = gtk_entry_get_text(GTK_ENTRY(entry_username));
    password = gtk_entry_get_text(GTK_ENTRY(entry_password));
    is_robot = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(checkbutton_robot));
    
    if (strlen(username) == 0 || strlen(password) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez remplir tous les champs!");
        return;
    }
    
    if (!is_robot)
    {
        afficher_message(objet, "erreur", "Veuillez confirmer que vous n'êtes pas un robot!");
        return;
    }
    
    if (verifier_login(username, password, user_type, &user_id))
    {
        login_window = lookup_widget(objet, "Login");
        if (login_window) {
            gtk_widget_hide(login_window);
        }
        
        if (strcmp(user_type, "admin") == 0)
        {
            GtkWidget *admin_window = create_Admin();
            if (admin_window != NULL) {
                gtk_widget_show_all(admin_window);
                
                // Initialize cours treeview
                GtkWidget *treeview_cours = lookup_widget(admin_window, "treeview_cours");
                if (treeview_cours != NULL && GTK_IS_TREE_VIEW(treeview_cours)) {
                    const char *titles[] = {"ID", "Cours", "Coach", "Salle", "Date/Heure", "Niveau"};
                    treeview_init_columns(treeview_cours, titles, 6);
                    charger_cours_dans_treeview(treeview_cours);
                }
            }
        }
        else if (strcmp(user_type, "membre") == 0)
        {
            current_member_id = user_id;  // Store member ID
            GtkWidget *membre_window = create_Membre_Interface();
            if (membre_window != NULL) {
                gtk_widget_show_all(membre_window);
            }
        }
        
        if (login_window) {
            vider_formulaire(login_window);
        }
    }
    else
    {
        afficher_message(objet, "erreur", "Identifiants incorrects!");
    }
}

void on_btn_register_clicked(GtkWidget *objet, gpointer user_data)
{
    afficher_message(objet, "info", "Fonctionnalité d'inscription à implémenter!");
}

// Cours functions
void charger_cours_dans_treeview(GtkWidget *treeview)
{
    FILE *f;
    Cours c;
    gchar *row_values[6];
    char id_str[20];
    
    treeview_vider(treeview);
    
    f = fopen("cours.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%d %49s %49s %49s %49s %49s", 
                     &c.id, c.cours, c.coach, c.salle, 
                     c.date_heure, c.niveau) == 6) {
            
            sprintf(id_str, "%d", c.id);
            
            row_values[0] = g_strdup(id_str);
            row_values[1] = g_strdup(c.cours);
            row_values[2] = g_strdup(c.coach);
            row_values[3] = g_strdup(c.salle);
            row_values[4] = g_strdup(c.date_heure);
            row_values[5] = g_strdup(c.niveau);
            
            treeview_ajouter_ligne(treeview, row_values, 6);
            
            for (int i = 0; i < 6; i++) {
                g_free(row_values[i]);
            }
        }
        fclose(f);
    } else {
        f = fopen("cours.txt", "w");
        if (f) fclose(f);
    }
}

void on_btn_admin_rechercher_cours_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *treeview_cours;
    const char *id_text;
    int id;
    Cours c;
    
    entry_id = lookup_widget(objet, "entry12");
    treeview_cours = lookup_widget(objet, "treeview_cours");
    
    if (!treeview_cours) {
        afficher_message(objet, "erreur", "TreeView non trouvé!");
        return;
    }
    
    id_text = gtk_entry_get_text(GTK_ENTRY(entry_id));
    
    if (strlen(id_text) > 0)
    {
        id = atoi(id_text);
        c = chercher_cours("cours.txt", id);
        
        if (c.id != -1)
        {
            treeview_vider(treeview_cours);
            
            gchar *row_values[6];
            char id_str[20];
            
            sprintf(id_str, "%d", c.id);
            
            row_values[0] = g_strdup(id_str);
            row_values[1] = g_strdup(c.cours);
            row_values[2] = g_strdup(c.coach);
            row_values[3] = g_strdup(c.salle);
            row_values[4] = g_strdup(c.date_heure);
            row_values[5] = g_strdup(c.niveau);
            
            treeview_ajouter_ligne(treeview_cours, row_values, 6);
            
            for (int i = 0; i < 6; i++) {
                g_free(row_values[i]);
            }
        }
        else
        {
            afficher_message(objet, "avertissement", "Cours non trouvé!");
        }
    }
    else
    {
        charger_cours_dans_treeview(treeview_cours);
    }
}

void on_btn_admin_supprimer_cours_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *treeview_cours;
    gchar *values[6];
    
    treeview_cours = lookup_widget(objet, "treeview_cours");
    
    if (!treeview_cours) {
        afficher_message(objet, "erreur", "TreeView non trouvé!");
        return;
    }
    
    if (treeview_get_selected_row(treeview_cours, values, 6)) {
        int id = atoi(values[0]);
        char message[200];
        
        sprintf(message, "Voulez-vous vraiment supprimer le cours:\n%s (ID: %d)?", values[1], id);
        
        if (demander_confirmation(objet, "Confirmation de suppression", message)) {
            if (supprimer_cours("cours.txt", id)) {
                treeview_supprimer_selection(treeview_cours);
                afficher_message(objet, "info", "Cours supprimé avec succès!");
                
                GtkWidget *entry_id = lookup_widget(objet, "entry12");
                if (entry_id) {
                    gtk_entry_set_text(GTK_ENTRY(entry_id), "");
                }
            } else {
                afficher_message(objet, "erreur", "Erreur lors de la suppression!");
            }
        }
        
        for (int i = 0; i < 6; i++) {
            if (values[i]) g_free(values[i]);
        }
    } else {
        afficher_message(objet, "erreur", "Veuillez sélectionner un cours dans la liste!");
    }
}

void on_btn_admin_modifier_cours_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *modifier_cours_window = create_Modifiercours();
    if (modifier_cours_window != NULL)
    {
        gtk_widget_show_all(modifier_cours_window);
    }
}
void on_btn_admin_ajouter_cours_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *ajouter_cours_window = create_Ajoutercours();
    if (ajouter_cours_window != NULL)
    {
        gtk_widget_show_all(ajouter_cours_window);
    }
}

void on_btn_admin_cours_back_login_clicked(GtkWidget *objet, gpointer user_data)
{
    retour_vers_login(objet);
}

void on_btn_modifier_cours_chercher_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *entry_nom;
    GtkWidget *entry_date;
    GtkWidget *combo_salle;
    GtkWidget *spin_niveau;
    GtkWidget *radio_avec_coach;
    const char *id_text;
    int id;
    Cours c;
    
    entry_id = lookup_widget(objet, "entry_id_cours_modif");
    
    if (!entry_id) {
        afficher_message(objet, "erreur", "Erreur: Widget non trouvé!");
        return;
    }
    
    id_text = gtk_entry_get_text(GTK_ENTRY(entry_id));
    
    if (strlen(id_text) == 0) {
        afficher_message(objet, "erreur", "Veuillez entrer un ID!");
        return;
    }
    
    id = atoi(id_text);
    if (id <= 0) {
        afficher_message(objet, "erreur", "ID invalide!");
        return;
    }
    
    c = chercher_cours("cours.txt", id);
    
    if (c.id == -1) {
        afficher_message(objet, "erreur", "Cours non trouvé!");
        return;
    }
    
    // Fill the form with course data
    entry_nom = lookup_widget(objet, "entry_nom_cours_modif");
    entry_date = lookup_widget(objet, "entry_date_cours_modif");
    combo_salle = lookup_widget(objet, "combo_salle_cours_modif");
    spin_niveau = lookup_widget(objet, "spin_niveau_cours_modif");
    radio_avec_coach = lookup_widget(objet, "radio_avec_coach_cours_modif");
    
    if (entry_nom) gtk_entry_set_text(GTK_ENTRY(entry_nom), c.cours);
    if (entry_date) gtk_entry_set_text(GTK_ENTRY(entry_date), c.date_heure);
    
    // Set salle
    if (combo_salle) {
        GtkComboBox *combo = GTK_COMBO_BOX(combo_salle);
        gtk_entry_set_text(GTK_ENTRY(gtk_bin_get_child(GTK_BIN(combo))), c.salle);
    }
    
    // Set niveau
    if (spin_niveau) {
        int niveau_val = 1; // default
        if (strcmp(c.niveau, "Débutant") == 0) niveau_val = 1;
        else if (strcmp(c.niveau, "Intermédiaire") == 0) niveau_val = 2;
        else if (strcmp(c.niveau, "Avancé") == 0) niveau_val = 3;
        else if (strstr(c.niveau, "Niveau_") != NULL) {
            sscanf(c.niveau, "Niveau_%d", &niveau_val);
        }
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_niveau), niveau_val);
    }
    
    // Set coach
    if (radio_avec_coach) {
        if (strcmp(c.coach, "Avec_coach") == 0) {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_avec_coach), TRUE);
        } else {
            GtkWidget *radio_sans_coach = lookup_widget(objet, "radio_sans_coach_cours_modif");
            if (radio_sans_coach) {
                gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_sans_coach), TRUE);
            }
        }
    }
    
    afficher_message(objet, "info", "Cours trouvé! Modifiez les champs et cliquez sur Enregistrer.");
}
void on_btn_modifier_cours_enregistrer_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *entry_nom;
    GtkWidget *combo_salle;
    GtkWidget *entry_date;
    GtkWidget *spin_niveau;
    GtkWidget *radio_avec_coach;
    const char *id_text;
    const char *nom;
    const char *date;
    const char *salle;
    int niveau;
    gboolean avec_coach;
    int id;
    Cours c;
    char niveau_text[20];
    
    entry_id = lookup_widget(objet, "entry_id_cours_modif");
    entry_nom = lookup_widget(objet, "entry_nom_cours_modif");
    combo_salle = lookup_widget(objet, "combo_salle_cours_modif");
    entry_date = lookup_widget(objet, "entry_date_cours_modif");
    spin_niveau = lookup_widget(objet, "spin_niveau_cours_modif");
    radio_avec_coach = lookup_widget(objet, "radio_avec_coach_cours_modif");
    
    if (entry_id == NULL || entry_nom == NULL || combo_salle == NULL || 
        entry_date == NULL || spin_niveau == NULL || radio_avec_coach == NULL)
    {
        afficher_message(objet, "erreur", "Erreur: Widgets non trouvés!");
        return;
    }
    
    id_text = gtk_entry_get_text(GTK_ENTRY(entry_id));
    nom = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    date = gtk_entry_get_text(GTK_ENTRY(entry_date));
    salle = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_salle));
    niveau = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_niveau));
    avec_coach = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_avec_coach));
    
    if (strlen(id_text) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez entrer un ID!");
        return;
    }
    
    if (strlen(nom) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez entrer un nom de cours!");
        return;
    }
    
    if (salle == NULL || strlen(salle) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez sélectionner une salle!");
        return;
    }
    
    if (strlen(date) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez entrer une date/heure!");
        return;
    }
    
    id = atoi(id_text);
    if (id <= 0)
    {
        afficher_message(objet, "erreur", "L'ID doit être un nombre positif!");
        return;
    }
    
    // Check if course exists
    Cours existant = chercher_cours("cours.txt", id);
    if (existant.id == -1) {
        afficher_message(objet, "erreur", "Cours non trouvé!");
        return;
    }
    
    c.id = id;
    strncpy(c.cours, nom, sizeof(c.cours) - 1);
    c.cours[sizeof(c.cours) - 1] = '\0';
    
    if (avec_coach)
        strcpy(c.coach, "Avec_coach");
    else
        strcpy(c.coach, "Sans_coach");
    
    strncpy(c.date_heure, date, sizeof(c.date_heure) - 1);
    c.date_heure[sizeof(c.date_heure) - 1] = '\0';
    
    strncpy(c.salle, salle, sizeof(c.salle) - 1);
    c.salle[sizeof(c.salle) - 1] = '\0';
    
    if (niveau == 1)
        strcpy(niveau_text, "Débutant");
    else if (niveau == 2)
        strcpy(niveau_text, "Intermédiaire");
    else if (niveau == 3)
        strcpy(niveau_text, "Avancé");
    else
        sprintf(niveau_text, "Niveau_%d", niveau);
    
    strncpy(c.niveau, niveau_text, sizeof(c.niveau) - 1);
    c.niveau[sizeof(c.niveau) - 1] = '\0';
    
    if (modifier_cours("cours.txt", id, c))
    {
        afficher_message(objet, "info", "Cours modifié avec succès!");
        fermer_fenetre(objet);
    }
    else
    {
        afficher_message(objet, "erreur", "Erreur lors de la modification du cours!");
    }
}

void on_btn_modifier_cours_annuler_clicked(GtkWidget *objet, gpointer user_data)
{
    fermer_fenetre(objet);
}

void on_btn_ajouter_cours_enregistrer_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *entry_id;
    GtkWidget *entry_nom;
    GtkWidget *combo_salle;
    GtkWidget *entry_date;
    GtkWidget *spin_niveau;
    GtkWidget *radio_avec_coach;
    const char *id_text;
    const char *nom;
    const char *date;
    const char *salle;
    int niveau;
    gboolean avec_coach;
    int id;
    Cours c;
    char niveau_text[20];
    
    entry_id = lookup_widget(objet, "entry_ajouter_cours_id");
    entry_nom = lookup_widget(objet, "entry_ajouter_cours_nom");
    combo_salle = lookup_widget(objet, "combo_ajouter_cours_salle");
    entry_date = lookup_widget(objet, "entry_ajouter_cours_date");
    spin_niveau = lookup_widget(objet, "spin_ajouter_cours_niveau");
    radio_avec_coach = lookup_widget(objet, "radio_ajouter_cours_avec_coach");
    
    if (entry_id == NULL || entry_nom == NULL || combo_salle == NULL || 
        entry_date == NULL || spin_niveau == NULL || radio_avec_coach == NULL)
    {
        afficher_message(objet, "erreur", "Erreur: Widgets non trouvés!");
        return;
    }
    
    id_text = gtk_entry_get_text(GTK_ENTRY(entry_id));
    nom = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    date = gtk_entry_get_text(GTK_ENTRY(entry_date));
    salle = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_salle));
    niveau = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_niveau));
    avec_coach = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_avec_coach));
    
    if (strlen(id_text) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez entrer un ID!");
        return;
    }
    
    if (strlen(nom) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez entrer un nom de cours!");
        return;
    }
    
    if (salle == NULL || strlen(salle) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez sélectionner une salle!");
        return;
    }
    
    if (strlen(date) == 0)
    {
        afficher_message(objet, "erreur", "Veuillez entrer une date/heure!");
        return;
    }
    
    id = atoi(id_text);
    if (id <= 0)
    {
        afficher_message(objet, "erreur", "L'ID doit être un nombre positif!");
        return;
    }
    
    c.id = id;
    strncpy(c.cours, nom, sizeof(c.cours) - 1);
    c.cours[sizeof(c.cours) - 1] = '\0';
    
    if (avec_coach)
        strcpy(c.coach, "Avec_coach");
    else
        strcpy(c.coach, "Sans_coach");
    
    strncpy(c.date_heure, date, sizeof(c.date_heure) - 1);
    c.date_heure[sizeof(c.date_heure) - 1] = '\0';
    
    strncpy(c.salle, salle, sizeof(c.salle) - 1);
    c.salle[sizeof(c.salle) - 1] = '\0';
    
    if (niveau == 1)
        strcpy(niveau_text, "Débutant");
    else if (niveau == 2)
        strcpy(niveau_text, "Intermédiaire");
    else if (niveau == 3)
        strcpy(niveau_text, "Avancé");
    else
        sprintf(niveau_text, "Niveau_%d", niveau);
    
    strncpy(c.niveau, niveau_text, sizeof(c.niveau) - 1);
    c.niveau[sizeof(c.niveau) - 1] = '\0';
    
    if (ajouter_cours("cours.txt", c))
    {
        afficher_message(objet, "info", "Cours ajouté avec succès!");
        fermer_fenetre(objet);
    }
    else
    {
        afficher_message(objet, "erreur", "Erreur lors de l'ajout du cours!");
    }
}

void on_treeview_cours_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                     GtkTreeViewColumn *column, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model(treeview);
    gchar *id_str, *cours, *coach, *salle, *date_heure, *niveau;
    
    if (gtk_tree_model_get_iter(model, &iter, path)) {
        gtk_tree_model_get(model, &iter, 
                          0, &id_str,
                          1, &cours,
                          2, &coach,
                          3, &salle,
                          4, &date_heure,
                          5, &niveau,
                          -1);
        
        GtkWidget *dialog = gtk_dialog_new_with_buttons(
            "Action sur le cours",
            GTK_WINDOW(gtk_widget_get_toplevel(GTK_WIDGET(treeview))),
            GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
            "Modifier", GTK_RESPONSE_YES,
            "Supprimer", GTK_RESPONSE_NO,
            "Annuler", GTK_RESPONSE_CANCEL,
            NULL);
        
        char message[100];
        sprintf(message, "Cours: %s\nID: %s", cours, id_str);
        
        GtkWidget *label = gtk_label_new(message);
        GtkWidget *content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_container_add(GTK_CONTAINER(content_area), label);
        gtk_widget_show(label);
        
        gint response = gtk_dialog_run(GTK_DIALOG(dialog));
        
        if (response == GTK_RESPONSE_YES) {
            GtkWidget *modifier_window = create_Modifiercours();
            if (modifier_window != NULL) {
                GtkWidget *entry_id = lookup_widget(modifier_window, "entry_id_cours_modif");
                if (entry_id) {
                    gtk_entry_set_text(GTK_ENTRY(entry_id), id_str);
                }
                gtk_widget_show_all(modifier_window);
            }
            
        } else if (response == GTK_RESPONSE_NO) {
            char confirm_msg[150];
            sprintf(confirm_msg, "Supprimer le cours %s (ID: %s) ?", cours, id_str);
            
            if (demander_confirmation(GTK_WIDGET(treeview), "Confirmer suppression", confirm_msg)) {
                int id = atoi(id_str);
                if (supprimer_cours("cours.txt", id)) {
                    GtkTreeSelection *selection = gtk_tree_view_get_selection(treeview);
                    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
                        gtk_list_store_remove(GTK_LIST_STORE(model), &iter);
                    }
                    afficher_message(GTK_WIDGET(treeview), "info", "Cours supprimé!");
                } else {
                    afficher_message(GTK_WIDGET(treeview), "erreur", "Erreur suppression!");
                }
            }
        }
        
        gtk_widget_destroy(dialog);
        
        g_free(id_str);
        g_free(cours);
        g_free(coach);
        g_free(salle);
        g_free(date_heure);
        g_free(niveau);
    }
}

void on_btn_ajouter_cours_annuler_clicked(GtkWidget *objet, gpointer user_data)
{
    fermer_fenetre(objet);
}
//inscrire
void on_btn_inscrire_cours_enregistrer_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *entry_course_id;
    GtkWidget *entry_member_id;
    const char *course_id_text;
    const char *member_id_text;
    int course_id, member_id;
    char date_inscription[20];
    
    entry_course_id = lookup_widget(objet, "entry_course_id");
    entry_member_id = lookup_widget(objet, "entry_member_id");
    
    if (!entry_course_id || !entry_member_id) {
        afficher_message(objet, "erreur", "Widgets non trouvés!");
        return;
    }
    
    course_id_text = gtk_entry_get_text(GTK_ENTRY(entry_course_id));
    member_id_text = gtk_entry_get_text(GTK_ENTRY(entry_member_id));
    
    if (strlen(course_id_text) == 0 || strlen(member_id_text) == 0) {
        afficher_message(objet, "erreur", "Veuillez remplir tous les champs!");
        return;
    }
    
    course_id = atoi(course_id_text);
    member_id = atoi(member_id_text);
    
    if (course_id <= 0) {
        afficher_message(objet, "erreur", "ID de cours invalide!");
        return;
    }
    
    if (member_id <= 0) {
        afficher_message(objet, "erreur", "ID de membre invalide!");
        return;
    }
    
    // Get current date
    get_date_actuelle(date_inscription);
    
    // Call the inscription function
    if (sinscrire_cours("cours.txt", member_id, course_id, date_inscription)) {
        afficher_message(objet, "info", "Inscription réussie!");
        fermer_fenetre(objet);
    } else {
        afficher_message(objet, "erreur", "Erreur lors de l'inscription!");
    }
}

void on_btn_inscrire_cours_annuler_clicked(GtkWidget *objet, gpointer user_data)
{
    fermer_fenetre(objet);
}
//member
void on_btn_member_view_courses_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *membre_window;
    GtkWidget *treeview_courses;
    
    membre_window = lookup_widget(objet, "Membre_Interface");
    if (!membre_window) {
        membre_window = gtk_widget_get_toplevel(objet);
    }
    
    treeview_courses = lookup_widget(membre_window, "treeview_courses");
    if (treeview_courses) {
        const char *titles[] = {"ID", "Cours", "Coach", "Salle", "Date/Heure", "Niveau"};
        treeview_init_columns(treeview_courses, titles, 6);
        charger_cours_dans_treeview(treeview_courses);
    }
}

void on_btn_member_register_course_clicked(GtkWidget *objet, gpointer user_data)
{
    GtkWidget *inscrire_window = create_inscrire();
    if (inscrire_window != NULL) {
        // Pre-fill member ID if available
        if (current_member_id > 0) {
            GtkWidget *entry_member_id = lookup_widget(inscrire_window, "entry_member_id");
            if (entry_member_id) {
                char member_id_str[20];
                sprintf(member_id_str, "%d", current_member_id);
                gtk_entry_set_text(GTK_ENTRY(entry_member_id), member_id_str);
            }
        }
        gtk_widget_show_all(inscrire_window);
    }
}

void on_btn_member_view_my_courses_clicked(GtkWidget *objet, gpointer user_data)
{
    if (current_member_id <= 0) {
        afficher_message(objet, "erreur", "Vous devez être connecté en tant que membre!");
        return;
    }
    
    afficher_inscriptions_membre("inscri_membre_cours.txt", current_member_id, "cours.txt");
}

void on_btn_member_logout_clicked(GtkWidget *objet, gpointer user_data)
{
    current_member_id = 0;
    retour_vers_login(objet);
}


// Various utility callbacks
void on_check_equipement_disponible_only_toggled(GtkWidget *widget, gpointer user_data)
{
    // Empty implementation - remove unused variable warning
}

void on_combo_filtre_type_equipement_changed(GtkComboBox *combobox, gpointer user_data)
{
}

void on_boutton_activate(GtkMenuItem *menuitem, gpointer user_data)
{
    retour_vers_login(GTK_WIDGET(menuitem));
}

// Supprimer
void supprimer_ligne_treeview(GtkWidget *treeview, const char *fichier, int id){}

// Menu callbacks
void on_menuitem7_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_new1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_open1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_save1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_save_as1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_quit1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_menuitem8_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_cut1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_copy1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_paste1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_delete1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_menuitem9_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_menuitem10_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_about1_activate(GtkMenuItem *menuitem, gpointer user_data){}
void on_menuitem11_activate(GtkMenuItem *menuitem, gpointer user_data){}
