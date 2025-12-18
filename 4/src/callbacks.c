
#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>

#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "centre.h"   // Ton module métier

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// ============================================================================
// CALLBACKS POUR AJOUTER UN CENTRE
// ============================================================================

// Callback pour le bouton Ajouter
void
on_button100_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *inputId, *inputNom, *inputVille, *inputCapacite;
    centre c;
    const char *texteId;
    int idTemp;

    // Récupérer les widgets
    inputId       = lookup_widget(objet_graphique, "entryId");
    inputNom      = lookup_widget(objet_graphique, "entryNom");
    inputVille    = lookup_widget(objet_graphique, "entryVille");
    inputCapacite = lookup_widget(objet_graphique, "spinCapacite");

    // Vérifier que l'identifiant est bien un entier avec sscanf
    texteId = gtk_entry_get_text(GTK_ENTRY(inputId));
    if (sscanf(texteId, "%d", &idTemp) != 1) {
        printf("Erreur : identifiant invalide. Veuillez entrer un nombre entier.\n");
        return;
    }

    // Remplir la structure centre
    c.id       = idTemp;
    strcpy(c.nom,   gtk_entry_get_text(GTK_ENTRY(inputNom)));
    strcpy(c.ville, gtk_entry_get_text(GTK_ENTRY(inputVille)));
    c.capacite = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(inputCapacite));

    // Appeler la fonction métier
    if (ajouter(c))
        printf("Centre ajouté : %d %s %s %d\n", c.id, c.nom, c.ville, c.capacite);
    else
        printf("Erreur lors de l'ajout du centre.\n");
}

// ============================================================================
// CALLBACKS POUR MODIFIER UN CENTRE
// ============================================================================

// === Initialisation des colonnes du treeview18 ===
void setup_treeview18(GtkWidget *treeview)
{
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *column;

    column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Ville", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Capacité", renderer, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
}

// === Chargement des centres dans treeview18 ===
void afficher_centres_treeview18(GtkWidget *treeview)
{
    GtkListStore *store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter iter;
    FILE *f = fopen("test.txt", "r");
    centre c;

    if (!f) {
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
        g_object_unref(store);
        return;
    }

    while (fscanf(f, "%d %49s %49s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4) {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           0, c.id,
                           1, c.nom,
                           2, c.ville,
                           3, c.capacite,
                           -1);
    }

    fclose(f);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

// === Callback quand la fenêtre Modifier s'affiche ===
void on_Modifier_centre_show(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview18");
    if (!treeview) return;

    setup_treeview18(treeview);
    afficher_centres_treeview18(treeview);
}

// === Boîte de dialogue de modification ===
void ouvrir_dialogue_modification(GtkWidget *parent_window, centre c, GtkWidget *treeview)
{
    GtkWidget *dialog, *content_area;
    GtkWidget *entryNom, *entryVille, *spinCapacite;

    dialog = gtk_dialog_new_with_buttons("Modifier un centre",
                                         GTK_WINDOW(parent_window),
                                         GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                         "_OK", GTK_RESPONSE_OK,
                                         "_Annuler", GTK_RESPONSE_CANCEL,
                                         NULL);

    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));

    entryNom = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entryNom), c.nom);
    gtk_box_pack_start(GTK_BOX(content_area), entryNom, FALSE, FALSE, 5);

    entryVille = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entryVille), c.ville);
    gtk_box_pack_start(GTK_BOX(content_area), entryVille, FALSE, FALSE, 5);

    spinCapacite = gtk_spin_button_new_with_range(0, 1000, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spinCapacite), c.capacite);
    gtk_box_pack_start(GTK_BOX(content_area), spinCapacite, FALSE, FALSE, 5);

    gtk_widget_show_all(dialog);

    gint result = gtk_dialog_run(GTK_DIALOG(dialog));
    if (result == GTK_RESPONSE_OK) {
        centre nouv;
        nouv.id = c.id;
        strcpy(nouv.nom, gtk_entry_get_text(GTK_ENTRY(entryNom)));
        strcpy(nouv.ville, gtk_entry_get_text(GTK_ENTRY(entryVille)));
        nouv.capacite = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinCapacite));

        if (modifier(c.id, nouv)) {
            GtkWidget *info = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                     GTK_DIALOG_DESTROY_WITH_PARENT,
                                                     GTK_MESSAGE_INFO,
                                                     GTK_BUTTONS_OK,
                                                     "Centre modifié avec succès.");
            gtk_dialog_run(GTK_DIALOG(info));
            gtk_widget_destroy(info);
        } else {
            GtkWidget *error = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                      GTK_DIALOG_DESTROY_WITH_PARENT,
                                                      GTK_MESSAGE_ERROR,
                                                      GTK_BUTTONS_OK,
                                                      "Échec de la modification.");
            gtk_dialog_run(GTK_DIALOG(error));
            gtk_widget_destroy(error);
        }

        afficher_centres_treeview18(treeview);
    }

    gtk_widget_destroy(dialog);
}

// === Callback bouton Modifier (button111) ===
void on_button111_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *parent_window = gtk_widget_get_toplevel(objet_graphique);
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview18");
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    GtkTreeModel *model;
    GtkTreeIter iter;
    centre c;

    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_tree_model_get(model, &iter,
                           0, &c.id,
                           1, &c.nom,
                           2, &c.ville,
                           3, &c.capacite,
                           -1);

        ouvrir_dialogue_modification(parent_window, c, treeview);
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_WARNING,
                                                   GTK_BUTTONS_OK,
                                                   "Veuillez sélectionner une ligne.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

// ============================================================================
// CALLBACKS POUR SUPPRIMER UN CENTRE
// ============================================================================

// === Initialisation des colonnes du treeview20 ===
void setup_treeview20(GtkWidget *treeview)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;

    renderer = gtk_cell_renderer_text_new();

    column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Ville", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Capacité", renderer, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
}

// === Chargement filtre des centres dans treeview20 ===
void afficher_centres_treeview20_filtre(GtkWidget *objet_graphique)
{
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview20");
    GtkWidget *entry = lookup_widget(objet_graphique, "entry110");
    const gchar *id_text = gtk_entry_get_text(GTK_ENTRY(entry));
    int filtre_id = -1;
    gboolean filtrer = FALSE;

    if (strlen(id_text) > 0)
    {
        filtre_id = atoi(id_text);
        filtrer = TRUE;
    }

    GtkListStore *store;
    GtkTreeIter iter;
    FILE *f;
    centre c;

    store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);

    f = fopen("test.txt", "r");
    if (f == NULL) return;

    while (fscanf(f, "%d %s %s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4)
    {
        if (!filtrer || c.id == filtre_id)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                               0, c.id,
                               1, c.nom,
                               2, c.ville,
                               3, c.capacite,
                               -1);
        }
    }

    fclose(f);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

// === Callback quand la fenêtre Suppression s'affiche ===
void on_supprimer_centre_show(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview20");
    setup_treeview20(treeview);
    afficher_centres_treeview20_filtre(objet_graphique);
}

// === Callback bouton Supprimer (button86) ===
void on_button86_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview20");
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    GtkTreeModel *model;
    GtkTreeIter iter;
    int id;

    if (gtk_tree_selection_get_selected(selection, &model, &iter))
    {
        gtk_tree_model_get(model, &iter, 0, &id, -1);

        if (supprimer(id))
            printf("Centre supprimé : ID %d\n", id);
        else
            printf("Erreur : suppression échouée.\n");

        afficher_centres_treeview20_filtre(objet_graphique);
    }
    else
    {
        printf("Aucune ligne sélectionnée.\n");
    }
}

// === Callback entrée dans entry110 ===
void on_entry110_activate(GtkWidget *entry, gpointer user_data)
{
    GtkWidget *objet_graphique = GTK_WIDGET(user_data);
    afficher_centres_treeview20_filtre(objet_graphique);
}

// ============================================================================
// CALLBACKS POUR RECHERCHER UN CENTRE
// ============================================================================

// === Initialisation du treeview15 ===
void setup_treeview15(GtkWidget *treeview)
{
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *column;

    column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Ville", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);

    column = gtk_tree_view_column_new_with_attributes("Capacité", renderer, "text", 3, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(treeview), column);
}

// === Afficher tous les centres dans treeview15 ===
void afficher_centres_treeview15(GtkWidget *treeview)
{
    GtkListStore *store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter iter;
    centre c;

    FILE *f = fopen("test.txt", "r");
    if (!f) {
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
        g_object_unref(store);
        return;
    }

    while (fscanf(f, "%d %49s %49s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4) {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           0, c.id,
                           1, c.nom,
                           2, c.ville,
                           3, c.capacite,
                           -1);
    }

    fclose(f);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
}

// === Remplir combobox8 avec une liste fixe de villes ===
void remplir_combobox8_villes(GtkWidget *combo)
{
    GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
    GtkTreeIter iter;

    // Ajouter une option "Toutes" (toutes les villes)
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Toutes", -1);

    // Ajouter les villes fixes
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Tunis", -1);

    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Monastir", -1);

    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Bizerte", -1);

    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Nabeul", -1);

    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "Ariana", -1);

    // Associer le modèle au combobox8
    gtk_combo_box_set_model(GTK_COMBO_BOX(combo), GTK_TREE_MODEL(store));

    // Ajouter un renderer pour afficher le texte
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_cell_layout_clear(GTK_CELL_LAYOUT(combo));
    gtk_cell_layout_pack_start(GTK_CELL_LAYOUT(combo), renderer, TRUE);
    gtk_cell_layout_add_attribute(GTK_CELL_LAYOUT(combo), renderer, "text", 0);

    // Sélectionner la première ligne ("Toutes")
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    g_object_unref(store);
}

// === Fonction pour filtrer immédiatement le treeview15 par ville ===
void filtrer_treeview15_par_ville(GtkWidget *objet_graphique)
{
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview15");
    GtkWidget *combobox8 = lookup_widget(objet_graphique, "combobox8");
   
    gchar *ville_selectionnee = NULL;
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_combo_box_get_model(GTK_COMBO_BOX(combobox8));
   
    if (gtk_combo_box_get_active_iter(GTK_COMBO_BOX(combobox8), &iter)) {
        gtk_tree_model_get(model, &iter, 0, &ville_selectionnee, -1);
    }
   
    FILE *f = fopen("test.txt", "r");
    if (!f) return;
   
    GtkListStore *store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter iter_store;
    centre c;
   
    while (fscanf(f, "%d %49s %49s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4)
    {
        // Si "Toutes" est sélectionné ou si la ville correspond
        gboolean afficher = FALSE;
        if (ville_selectionnee && strcmp(ville_selectionnee, "Toutes") == 0)
            afficher = TRUE;
        else if (ville_selectionnee && strcmp(c.ville, ville_selectionnee) == 0)
            afficher = TRUE;
       
        if (afficher)
        {
            gtk_list_store_append(store, &iter_store);
            gtk_list_store_set(store, &iter_store,
                               0, c.id,
                               1, c.nom,
                               2, c.ville,
                               3, c.capacite,
                               -1);
        }
    }
   
    fclose(f);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
   
    if (ville_selectionnee) g_free(ville_selectionnee);
}

// === Callback fenêtre Recherche ===
void on_Recherche_centre_show(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview15");
    GtkWidget *combobox8 = lookup_widget(objet_graphique, "combobox8");

    setup_treeview15(treeview);
    afficher_centres_treeview15(treeview);   // affiche tous les centres au démarrage
    remplir_combobox8_villes(combobox8);     // remplit combobox8 avec la liste fixe
}

// === Callback pour combobox8 (filtre immédiat par ville) ===
void on_combobox8_changed(GtkComboBox *combobox, gpointer user_data)
{
    // Récupérer le widget parent (la fenêtre)
    GtkWidget *objet_graphique = gtk_widget_get_toplevel(GTK_WIDGET(combobox));
   
    // Filtrer immédiatement le treeview
    filtrer_treeview15_par_ville(objet_graphique);
}

// === Callback bouton Rechercher (avec combobox8) ===
void on_button87_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *entryID = lookup_widget(objet_graphique, "entry91");
    GtkWidget *combobox8 = lookup_widget(objet_graphique, "combobox8");
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview15");

    const gchar *id_text = gtk_entry_get_text(GTK_ENTRY(entryID));
    gchar *ville_text = NULL;

    GtkTreeIter iter;
    GtkTreeModel *model = gtk_combo_box_get_model(GTK_COMBO_BOX(combobox8));
    if (gtk_combo_box_get_active_iter(GTK_COMBO_BOX(combobox8), &iter)) {
        gtk_tree_model_get(model, &iter, 0, &ville_text, -1);
    }

    int id_critere = (strlen(id_text) > 0) ? atoi(id_text) : -1;

    FILE *f = fopen("test.txt", "r");
    if (!f) return;

    GtkListStore *store = gtk_list_store_new(4, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter iter_store;
    centre c;
    int nb_resultats = 0;

    while (fscanf(f, "%d %49s %49s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4)
    {
        gboolean match_id = (id_critere == -1 || c.id == id_critere);
        gboolean match_ville = (!ville_text || strcmp(ville_text, "Toutes") == 0 || strcmp(c.ville, ville_text) == 0);


        if (match_id && match_ville)
        {
            gtk_list_store_append(store, &iter_store);
            gtk_list_store_set(store, &iter_store,
                               0, c.id,
                               1, c.nom,
                               2, c.ville,
                               3, c.capacite,
                               -1);
            nb_resultats++;
        }
    }

    fclose(f);
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);

    if (ville_text) g_free(ville_text);

    if (nb_resultats == 0) {
        GtkWidget *parent_window = gtk_widget_get_toplevel(objet_graphique);
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_INFO,
                                                   GTK_BUTTONS_OK,
                                                   "Aucun centre trouvé pour ces critères.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

// ============================================================================
// CALLBACKS POUR LA FENÊTRE ENTRAINEUR
// ============================================================================

// Variables globales pour stocker les sélections
static gchar *centre_selectionne = NULL;
static gchar *specialite_selectionnee = NULL;
static gchar *sexe_selectionne = NULL;

// === Fonction pour vérifier si un centre existe dans test.txt ===
gboolean verifier_centre_existe(const gchar *nom_centre)
{
    FILE *f = fopen("test.txt", "r");
    if (!f) return FALSE;
   
    centre c;
    gboolean trouve = FALSE;
   
    while (fscanf(f, "%d %49s %49s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4)
    {
        if (strcmp(c.nom, nom_centre) == 0)
        {
            trouve = TRUE;
            break;
        }
    }
   
    fclose(f);
    return trouve;
}

// === Remplir combobox5 avec les noms de centres depuis test.txt ===
void remplir_combobox5_centres(GtkWidget *combo)
{
    GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
    GtkTreeIter iter;
   
    FILE *f = fopen("test.txt", "r");
    if (f)
    {
        centre c;
        while (fscanf(f, "%d %49s %49s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter, 0, c.nom, -1);
        }
        fclose(f);
    }
   
    gtk_combo_box_set_model(GTK_COMBO_BOX(combo), GTK_TREE_MODEL(store));
   
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_cell_layout_clear(GTK_CELL_LAYOUT(combo));
    gtk_cell_layout_pack_start(GTK_CELL_LAYOUT(combo), renderer, TRUE);
    gtk_cell_layout_add_attribute(GTK_CELL_LAYOUT(combo), renderer, "text", 0);
   
    g_object_unref(store);
}

// === Remplir combobox6 avec les spécialités ===
void remplir_combobox6_specialites(GtkWidget *combo)
{
    GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
    GtkTreeIter iter;
   
    const gchar *specialites[] = {"yoga", "fitness", "musculation", "cardio", NULL};
   
    for (int i = 0; specialites[i] != NULL; i++)
    {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter, 0, specialites[i], -1);
    }
   
    gtk_combo_box_set_model(GTK_COMBO_BOX(combo), GTK_TREE_MODEL(store));
   
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_cell_layout_clear(GTK_CELL_LAYOUT(combo));
    gtk_cell_layout_pack_start(GTK_CELL_LAYOUT(combo), renderer, TRUE);
    gtk_cell_layout_add_attribute(GTK_CELL_LAYOUT(combo), renderer, "text", 0);
   
    g_object_unref(store);
}

// === Callback quand la fenêtre ENTRAINEUR s'affiche ===
void on_ENTRAINEUR_show(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *combobox5 = lookup_widget(objet_graphique, "combobox5");
    GtkWidget *combobox6 = lookup_widget(objet_graphique, "combobox6");
   
    remplir_combobox5_centres(combobox5);
    remplir_combobox6_specialites(combobox6);
   
    // Réinitialiser les sélections
    if (centre_selectionne) {
        g_free(centre_selectionne);
        centre_selectionne = NULL;
    }
    if (specialite_selectionnee) {
        g_free(specialite_selectionnee);
        specialite_selectionnee = NULL;
    }
    if (sexe_selectionne) {
        g_free(sexe_selectionne);
        sexe_selectionne = NULL;
    }
}

// === Callback pour combobox5 (sélection du centre) ===
void on_combobox5_changed(GtkComboBox *combobox, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;
   
    if (gtk_combo_box_get_active_iter(combobox, &iter))
    {
        model = gtk_combo_box_get_model(combobox);
       
        if (centre_selectionne)
            g_free(centre_selectionne);
       
        gtk_tree_model_get(model, &iter, 0, &centre_selectionne, -1);
        printf("Centre sélectionné: %s\n", centre_selectionne);
    }
}

// === Callback pour combobox6 (sélection de la spécialité) ===
void on_combobox6_changed(GtkComboBox *combobox, gpointer user_data)
{
    GtkTreeIter iter;
    GtkTreeModel *model;
   
    if (gtk_combo_box_get_active_iter(combobox, &iter))
    {
        model = gtk_combo_box_get_model(combobox);
       
        if (specialite_selectionnee)
            g_free(specialite_selectionnee);
       
        gtk_tree_model_get(model, &iter, 0, &specialite_selectionnee, -1);
        printf("Spécialité sélectionnée: %s\n", specialite_selectionnee);
    }
}

// === Callback pour radiobutton17 (homme) ===
void on_radiobutton17_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{
    if (gtk_toggle_button_get_active(togglebutton))
    {
        if (sexe_selectionne)
            g_free(sexe_selectionne);
        sexe_selectionne = g_strdup("homme");
        printf("Sexe sélectionné: homme\n");
    }
}

// === Callback pour radiobutton18 (femme) ===
void on_radiobutton18_toggled(GtkToggleButton *togglebutton, gpointer user_data)
{
    if (gtk_toggle_button_get_active(togglebutton))
    {
        if (sexe_selectionne)
            g_free(sexe_selectionne);
        sexe_selectionne = g_strdup("femme");
        printf("Sexe sélectionné: femme\n");
    }
}

// === Callback pour button88 (S'inscrire) ===
void on_button88_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *entry63 = lookup_widget(objet_graphique, "entry63");
    GtkWidget *entry64 = lookup_widget(objet_graphique, "entry64");
    GtkWidget *parent_window = gtk_widget_get_toplevel(objet_graphique);
   
    const gchar *nom = gtk_entry_get_text(GTK_ENTRY(entry63));
    const gchar *prenom = gtk_entry_get_text(GTK_ENTRY(entry64));
   
    // === VALIDATIONS ===
   
    // Vérifier que nom et prénom ne sont pas vides
    if (strlen(nom) == 0 || strlen(prenom) == 0)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_WARNING,
                                                   GTK_BUTTONS_OK,
                                                   "Veuillez remplir le nom et le prénom.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    // Vérifier qu'un centre est sélectionné
    if (!centre_selectionne)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_WARNING,
                                                   GTK_BUTTONS_OK,
                                                   "Veuillez sélectionner un centre.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    // Vérifier que le centre existe dans test.txt
    if (!verifier_centre_existe(centre_selectionne))
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_ERROR,
                                                   GTK_BUTTONS_OK,
                                                   "Le centre sélectionné n'existe pas dans la base de données.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    // Vérifier qu'une spécialité est sélectionnée
    if (!specialite_selectionnee)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_WARNING,
                                                   GTK_BUTTONS_OK,
                                                   "Veuillez sélectionner une spécialité.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    // Vérifier qu'un sexe est sélectionné
    if (!sexe_selectionne)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_WARNING,
                                                   GTK_BUTTONS_OK,
                                                   "Veuillez sélectionner le sexe.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    // === ENREGISTREMENT DANS LE FICHIER ===
    FILE *f = fopen("inscription_centre.txt", "a");
    if (!f)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                                   GTK_DIALOG_DESTROY_WITH_PARENT,
                                                   GTK_MESSAGE_ERROR,
                                                   GTK_BUTTONS_OK,
                                                   "Erreur lors de l'ouverture du fichier inscription_centre.txt");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
   
    // Format: nom prenom centre specialite sexe
    fprintf(f, "%s %s %s %s %s\n", nom, prenom, centre_selectionne,
            specialite_selectionnee, sexe_selectionne);
    fclose(f);
   
    // Message de succès
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window),
                                               GTK_DIALOG_DESTROY_WITH_PARENT,
                                               GTK_MESSAGE_INFO,
                                               GTK_BUTTONS_OK,
                                               "Inscription enregistrée avec succès!\n\nEntraîneur: %s %s\nCentre: %s\nSpécialité: %s\nSexe: %s",
                                               nom, prenom, centre_selectionne,
                                               specialite_selectionnee, sexe_selectionne);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
   
    // Réinitialiser les champs
    gtk_entry_set_text(GTK_ENTRY(entry63), "");
    gtk_entry_set_text(GTK_ENTRY(entry64), "");
   
    printf("Inscription enregistrée: %s %s -> %s (%s, %s)\n",
           nom, prenom, centre_selectionne, specialite_selectionnee, sexe_selectionne);
}
// ============================================================================
// CALLBACKS POUR NAVIGATION DEPUIS LA FENÊTRE ADMIN
// ============================================================================

// === Callback pour button121 (Ajouter un centre depuis Admin) ===
void on_button121_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *window_ajouter;
    
    // Créer ou afficher la fenêtre "Ajouter un centre"
    window_ajouter = create_ajout_centre();
    gtk_widget_show(window_ajouter);
}

// === Callback pour button122 (Modifier un centre depuis Admin) ===
void on_button122_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *window_modifier;
    
    // Créer ou afficher la fenêtre "Modifier un centre"
    window_modifier = create_Modifier_centre();
    gtk_widget_show(window_modifier);
}

// === Callback pour button123 (Supprimer un centre depuis Admin) ===
void on_button123_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *window_supprimer;
    
    // Créer ou afficher la fenêtre "Supprimer un centre"
    window_supprimer = create_supprimer_centre();
    gtk_widget_show(window_supprimer);
}

// === Callback pour button120 (Rechercher un centre depuis Admin) ===
void on_button120_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    GtkWidget *window_rechercher;
    
    // Créer ou afficher la fenêtre "Rechercher un centre"
    window_rechercher = create_Recherche_centre();
    gtk_widget_show(window_rechercher);
}



// ============================================================================
// CALLBACKS POUR ROW ACTIVATED (TREEVIEWS)
// ============================================================================

void on_treeview20_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data)
{
}

void on_treeview18_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data)
{
}

void on_treeview15_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data)
{
}
