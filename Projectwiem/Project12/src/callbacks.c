#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <string.h>
#include <stdlib.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "entraineur.h"

//this function determines the columns of treeview in 'rechercher' window

void configurer_treeview_recherche(GtkWidget *treeview)
{
    GtkCellRenderer *renderer;

    if (gtk_tree_view_get_column(GTK_TREE_VIEW(treeview), 0) != NULL)
        return;

    renderer = gtk_cell_renderer_text_new();

    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "ID", renderer, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Nom", renderer, "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Prénom", renderer, "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Date Naissance", renderer, "text", 3, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Sexe", renderer, "text", 4, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Téléphone", renderer, "text", 5, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Email", renderer, "text", 6, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Spécialité", renderer, "text", 7, NULL);
}

//this function determines the columns of treeview in 'modifier' window

void configurer_treeview_modifier(GtkWidget *treeview)
{
    GtkCellRenderer *renderer;

    if (gtk_tree_view_get_column(GTK_TREE_VIEW(treeview), 0) != NULL)
        return;

    renderer = gtk_cell_renderer_text_new();

    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "ID", renderer, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Nom", renderer, "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Prénom", renderer, "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Date Naissance", renderer, "text", 3, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Sexe", renderer, "text", 4, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Téléphone", renderer, "text", 5, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Email", renderer, "text", 6, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Spécialité", renderer, "text", 7, NULL);
}

//this function makes the treeview appear full in 'modifier' window

void charger_tous_entraineurs(GtkWidget *treeview)
{
    FILE *f;
    entraineur e;
    GtkListStore *store;
    GtkTreeIter iter;
    int count = 0;

    configurer_treeview_modifier(treeview);

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));

    if (store == NULL)
    {
        store = gtk_list_store_new(8,
            G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
            G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING
        );
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    }

    gtk_list_store_clear(store);

    f = fopen(ENTRAINEUR_FILE, "r");
    if (f == NULL)
    {
        g_print("Impossible d'ouvrir le fichier %s\n", ENTRAINEUR_FILE);
        return;
    }

    while (fscanf(f, "%d %s %s %s %s %s %s %s",
                  &e.id, e.nom, e.prenom, e.date_naissance,
                  e.sexe, e.num_tel, e.email, e.specialite) != EOF)
    {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
            0, e.id, 1, e.nom, 2, e.prenom, 3, e.date_naissance,
            4, e.sexe, 5, e.num_tel, 6, e.email, 7, e.specialite, -1);
        count++;
    }

    fclose(f);
    g_print("%d entraineurs chargés!\n", count);
}


//this is signal clicked fi bouton ajouter

void on_button17_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    entraineur e;
    GtkWidget *win = lookup_widget(objet_graphique, "ajout_entraineur");

    GtkWidget *entry_id     = lookup_widget(win, "entry115");
    GtkWidget *entry_nom    = lookup_widget(win, "entry10");
    GtkWidget *entry_prenom = lookup_widget(win, "entry11");
    GtkWidget *spin_jour    = lookup_widget(win, "spinbutton12");
    GtkWidget *spin_mois    = lookup_widget(win, "spinbutton13");
    GtkWidget *spin_annee   = lookup_widget(win, "spinbutton14");
    GtkWidget *radio_male   = lookup_widget(win, "radiobutton31");
    GtkWidget *radio_female = lookup_widget(win, "radiobutton10");
    GtkWidget *entry_tel    = lookup_widget(win, "entry13");
    GtkWidget *entry_email  = lookup_widget(win, "entry112");
    GtkWidget *combo_spe    = lookup_widget(win, "comboboxentry1");
    GtkWidget *entry_spe    = gtk_bin_get_child(GTK_BIN(combo_spe));
    GtkWidget *statusw      = lookup_widget(win, "label73");

    const gchar *txt;

    txt = gtk_entry_get_text(GTK_ENTRY(entry_id));
    e.id = atoi(txt);

    txt = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    strcpy(e.nom, txt);

    txt = gtk_entry_get_text(GTK_ENTRY(entry_prenom));
    strcpy(e.prenom, txt);

    int jour  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
    int mois  = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
    int annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
    snprintf(e.date_naissance, sizeof(e.date_naissance),
             "%02d/%02d/%04d", jour, mois, annee);

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_male)))
        strcpy(e.sexe, "Male");
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_female)))
        strcpy(e.sexe, "Female");
    else
        strcpy(e.sexe, "");

    txt = gtk_entry_get_text(GTK_ENTRY(entry_tel));
    strcpy(e.num_tel, txt);

    txt = gtk_entry_get_text(GTK_ENTRY(entry_email));
    strcpy(e.email, txt);

    txt = gtk_entry_get_text(GTK_ENTRY(entry_spe));
    strcpy(e.specialite, txt);

    int ok = ajouter(ENTRAINEUR_FILE, e);

    if (statusw)
        gtk_label_set_text(GTK_LABEL(statusw), ok ? "Entraineur Ajouté!" : "ERREUR D'AJOUT!");
}

//bouton Quitter fi fenetre ajout

void on_button16_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *win = lookup_widget(objet_graphique, "ajout_entraineur");
    gtk_widget_destroy(win);
}

//bouton rechercher fi fenetre rechercher

void on_button151_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *win = lookup_widget(objet_graphique, "Recherche_entraineur");
    GtkWidget *entry_id = lookup_widget(win, "entry113");
    GtkWidget *treeview = lookup_widget(win, "treeview22");

    const gchar *txt = gtk_entry_get_text(GTK_ENTRY(entry_id));
    int id = atoi(txt);

    if (id <= 0)
    {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Veuillez entrer un ID valide.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    configurer_treeview_recherche(treeview);

    GtkListStore *store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));

    if (store == NULL)
    {
        store = gtk_list_store_new(8,
            G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
            G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING
        );
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    }

    gtk_list_store_clear(store);

    entraineur e = chercher(id);

    if (e.id == -1)
    {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Entraineur non trouvé !");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
        0, e.id, 1, e.nom, 2, e.prenom, 3, e.date_naissance,
        4, e.sexe, 5, e.num_tel, 6, e.email, 7, e.specialite, -1);

    GtkWidget *dialog = gtk_message_dialog_new(NULL,
        GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
        "Entraineur trouvé !");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

//treeview row activated signal

void on_treeview22_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                  GtkTreeViewColumn *column, gpointer user_data)
{
}

//window modif's show signal for treeview

void on_modif_entraineur_show(GtkWidget *widget, gpointer user_data)
{
    GtkWidget *treeview = lookup_widget(widget, "treeview21");

    if (treeview)
        charger_tous_entraineurs(treeview);
}

//window rechercher's show signal for treeview

void on_Recherche_entraineur_show(GtkWidget *widget, gpointer user_data)
{
    GtkWidget *treeview = lookup_widget(widget, "treeview22");

    if (treeview)
        charger_tous_entraineurs(treeview);
}

//treeview row activated signal 

void on_treeview21_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                  GtkTreeViewColumn *column, gpointer user_data)
{
}

//bouton Modifier fi fenetre modif

void on_button148_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *win = lookup_widget(objet_graphique, "modif_entraineur");
    GtkWidget *treeview = lookup_widget(win, "treeview21");
   
    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;
    gint id;
    gchar *nom, *prenom, *date, *sexe, *tel, *email, *spe;
   
    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
   
    if (!gtk_tree_selection_get_selected(selection, &model, &iter))
    {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Veuillez sélectionner un entraineur à modifier !");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    gtk_tree_model_get(model, &iter,
        0, &id, 1, &nom, 2, &prenom, 3, &date,
        4, &sexe, 5, &tel, 6, &email, 7, &spe, -1);
   
    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Modifier Entraineur", GTK_WINDOW(win),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_STOCK_OK, GTK_RESPONSE_OK,
        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL
    );
   
    GtkWidget *content_area = GTK_DIALOG(dialog)->vbox;
    GtkWidget *table = gtk_table_new(7, 2, FALSE);
    gtk_container_add(GTK_CONTAINER(content_area), table);
   
    GtkWidget *label, *entry;
   
    label = gtk_label_new("Nom:");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 0, 1);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), nom);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 0, 1);
    GtkWidget *entry_nom_new = entry;
   
    label = gtk_label_new("Prénom:");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 1, 2);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), prenom);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 1, 2);
    GtkWidget *entry_prenom_new = entry;
   
    label = gtk_label_new("Date (jj/mm/aaaa):");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 2, 3);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), date);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 2, 3);
    GtkWidget *entry_date_new = entry;
   
    label = gtk_label_new("Sexe:");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 3, 4);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), sexe);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 3, 4);
    GtkWidget *entry_sexe_new = entry;
   
    label = gtk_label_new("Téléphone:");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 4, 5);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), tel);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 4, 5);
    GtkWidget *entry_tel_new = entry;
   
    label = gtk_label_new("Email:");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 5, 6);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), email);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 5, 6);
    GtkWidget *entry_email_new = entry;
   
    label = gtk_label_new("Spécialité:");
    gtk_table_attach_defaults(GTK_TABLE(table), label, 0, 1, 6, 7);
    entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), spe);
    gtk_table_attach_defaults(GTK_TABLE(table), entry, 1, 2, 6, 7);
    GtkWidget *entry_spe_new = entry;
   
    gtk_widget_show_all(dialog);
   
    gint result = gtk_dialog_run(GTK_DIALOG(dialog));
   
    if (result == GTK_RESPONSE_OK)
    {
        entraineur e_new;
        e_new.id = id;
       
        strcpy(e_new.nom, gtk_entry_get_text(GTK_ENTRY(entry_nom_new)));
        strcpy(e_new.prenom, gtk_entry_get_text(GTK_ENTRY(entry_prenom_new)));
        strcpy(e_new.date_naissance, gtk_entry_get_text(GTK_ENTRY(entry_date_new)));
        strcpy(e_new.sexe, gtk_entry_get_text(GTK_ENTRY(entry_sexe_new)));
        strcpy(e_new.num_tel, gtk_entry_get_text(GTK_ENTRY(entry_tel_new)));
        strcpy(e_new.email, gtk_entry_get_text(GTK_ENTRY(entry_email_new)));
        strcpy(e_new.specialite, gtk_entry_get_text(GTK_ENTRY(entry_spe_new)));
       
        int ok = modifier(id, e_new);
       
        if (ok)
        {
            gtk_list_store_set(GTK_LIST_STORE(model), &iter,
                1, e_new.nom, 2, e_new.prenom, 3, e_new.date_naissance,
                4, e_new.sexe, 5, e_new.num_tel, 6, e_new.email,
                7, e_new.specialite, -1);
           
            GtkWidget *success_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                "Entraineur modifié avec succès !");
            gtk_dialog_run(GTK_DIALOG(success_dialog));
            gtk_widget_destroy(success_dialog);
        }
        else
        {
            GtkWidget *error_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Erreur lors de la modification !");
            gtk_dialog_run(GTK_DIALOG(error_dialog));
            gtk_widget_destroy(error_dialog);
        }
    }
   
    gtk_widget_destroy(dialog);
   
    g_free(nom);
    g_free(prenom);
    g_free(date);
    g_free(sexe);
    g_free(tel);
    g_free(email);
    g_free(spe);
}


//bouton Supprimer fi fenetre modif

void on_button149_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *win = lookup_widget(objet_graphique, "modif_entraineur");
    GtkWidget *treeview = lookup_widget(win, "treeview21");
   
    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;
    gint id;
   
    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
   
    if (!gtk_tree_selection_get_selected(selection, &model, &iter))
    {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Veuillez sélectionner un entraineur à supprimer !");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    gtk_tree_model_get(model, &iter, 0, &id, -1);
   
    GtkWidget *dialog = gtk_message_dialog_new(NULL,
        GTK_DIALOG_MODAL, GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
        "Êtes-vous sûr de vouloir supprimer l'entraineur ID %d ?", id);
   
    int response = gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
   
    if (response == GTK_RESPONSE_YES)
    {
        int ok = supprimer(id);
       
        if (ok)
        {
            gtk_list_store_remove(GTK_LIST_STORE(model), &iter);
           
            GtkWidget *success_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                "Entraineur supprimé avec succès !");
            gtk_dialog_run(GTK_DIALOG(success_dialog));
            gtk_widget_destroy(success_dialog);
        }
        else
        {
            GtkWidget *error_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Erreur lors de la suppression !");
            gtk_dialog_run(GTK_DIALOG(error_dialog));
            gtk_widget_destroy(error_dialog);
        }
    }
}



/* ===================== INSCRIPTION COURS (FIXED) ===================== */

static int selected_id_cours = -1;

void configurer_treeview_inscrire(GtkWidget *treeview)
{
    GtkCellRenderer *renderer;

    if (gtk_tree_view_get_column(GTK_TREE_VIEW(treeview), 0) != NULL)
        return;

    renderer = gtk_cell_renderer_text_new();

    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "ID Cours", renderer, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
        "Nom Cours", renderer, "text", 1, NULL);

    /* enable single-click selection */
    {
        GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
        gtk_tree_selection_set_mode(sel, GTK_SELECTION_SINGLE);
    }
}

void afficher_cours_inscrire(GtkWidget *treeview)
{
    FILE *f;
    int id;
    char nom[100];

    GtkListStore *store;
    GtkTreeIter iter;

    configurer_treeview_inscrire(treeview);

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(treeview)));
    if (store == NULL)
    {
        store = gtk_list_store_new(2, G_TYPE_INT, G_TYPE_STRING);
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    }

    gtk_list_store_clear(store);

    f = fopen("cours.txt", "r");
    if (f == NULL)
    {
        g_print("Impossible d'ouvrir cours.txt\n");
        return;
    }

    while (fscanf(f, "%d %99s", &id, nom) == 2)
    {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           0, id,
                           1, nom,
                           -1);
    }

    fclose(f);
    selected_id_cours = -1;
}

void on_inscrire_cours_show(GtkWidget *widget, gpointer user_data)
{
    /* If the callback is attached to treeview8->realize, widget IS the treeview */
    if (GTK_IS_TREE_VIEW(widget))
    {
        afficher_cours_inscrire(widget);
        return;
    }

    /* fallback if you attach it somewhere else */
    GtkWidget *treeview = lookup_widget(widget, "treeview8");
    if (treeview)
        afficher_cours_inscrire(treeview);
}
void on_treeview_cours_row_activated(GtkTreeView *treeview, GtkTreePath *path,
                                     GtkTreeViewColumn *column, gpointer user_data)
{
    /* optional: keep or ignore (selection handled in button) */
    GtkTreeModel *model;
    GtkTreeIter iter;

    model = gtk_tree_view_get_model(treeview);
    if (gtk_tree_model_get_iter(model, &iter, path))
        gtk_tree_model_get(model, &iter, 0, &selected_id_cours, -1);
}

void on_button_inscrire_cours_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *win = gtk_widget_get_toplevel(objet_graphique);  // FIX: Get actual window
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview8");

    GtkTreeSelection *selection;
    GtkTreeModel *model;
    GtkTreeIter iter;

    selected_id_cours = -1;

    /* selection (single click) */
    if (treeview)
    {
        selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
        gtk_tree_selection_set_mode(selection, GTK_SELECTION_SINGLE);

        if (gtk_tree_selection_get_selected(selection, &model, &iter))
            gtk_tree_model_get(model, &iter, 0, &selected_id_cours, -1);
    }

    if (selected_id_cours <= 0)
    {
        GtkWidget *d = gtk_message_dialog_new(GTK_WINDOW(win),  // Now win is correct
            GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_OK,
            "Veuillez sélectionner un cours !");
        gtk_dialog_run(GTK_DIALOG(d));
        gtk_widget_destroy(d);
        return;
    }

    /* ---- login dialog ---- */
    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Inscription", GTK_WINDOW(win),  // Now this will work
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_STOCK_OK, GTK_RESPONSE_OK,
        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL
    );

    GtkWidget *content = GTK_DIALOG(dialog)->vbox;
    GtkWidget *table = gtk_table_new(2, 2, FALSE);
    gtk_container_add(GTK_CONTAINER(content), table);

    GtkWidget *l1 = gtk_label_new("Gmail:");
    GtkWidget *l2 = gtk_label_new("Password:");
    GtkWidget *e1 = gtk_entry_new();
    GtkWidget *e2 = gtk_entry_new();
    gtk_entry_set_visibility(GTK_ENTRY(e2), FALSE);

    gtk_table_attach_defaults(GTK_TABLE(table), l1, 0, 1, 0, 1);
    gtk_table_attach_defaults(GTK_TABLE(table), e1, 1, 2, 0, 1);
    gtk_table_attach_defaults(GTK_TABLE(table), l2, 0, 1, 1, 2);
    gtk_table_attach_defaults(GTK_TABLE(table), e2, 1, 2, 1, 2);

    gtk_widget_show_all(dialog);

    gint res = gtk_dialog_run(GTK_DIALOG(dialog));
    if (res == GTK_RESPONSE_OK)
    {
        const gchar *mail = gtk_entry_get_text(GTK_ENTRY(e1));
        const gchar *pass = gtk_entry_get_text(GTK_ENTRY(e2));

        printf("DEBUG: Attempting login with email='%s', password='%s'\n", mail, pass);

        int id_entraineur = -1;
        int ok_login = verifier_login_entraineur(mail, pass, &id_entraineur);

        printf("DEBUG: Login result: %d, trainer ID: %d\n", ok_login, id_entraineur);

        if (!ok_login)
        {
            GtkWidget *d = gtk_message_dialog_new(GTK_WINDOW(win),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Email ou mot de passe incorrect !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
        }
        else
        {
            int ok_insc = inscrire_cours(id_entraineur, selected_id_cours);

            printf("DEBUG: Inscription result: %d\n", ok_insc);

            GtkWidget *d = gtk_message_dialog_new(GTK_WINDOW(win),
                GTK_DIALOG_MODAL,
                ok_insc ? GTK_MESSAGE_INFO : GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                ok_insc ? "Inscrit avec succès !" : "Erreur d'inscription !");
            gtk_dialog_run(GTK_DIALOG(d));
            gtk_widget_destroy(d);
        }
    }

    gtk_widget_destroy(dialog);
}
/* ADMIN -> Ajouter entraineur */
void on_button115_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *w = create_ajout_entraineur();   /* window name in Glade */
    gtk_widget_show(w);
}

/* ADMIN -> Modifier/Supprimer entraineur */
void on_button116_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *w = create_modif_entraineur();     /* your modifier window */
    gtk_widget_show(w);
}

/* ADMIN -> Rechercher entraineur */
void on_button67_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *w = create_Recherche_entraineur(); /* your search window */
    gtk_widget_show(w);
}

