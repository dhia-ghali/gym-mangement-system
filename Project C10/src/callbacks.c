#include <gtk/gtk.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "callbacks.h"
#include "support.h"
#include "membre.h"

/* External window references from main.c */
extern GtkWidget *window_login;
extern GtkWidget *window_ADMIN_;
extern GtkWidget *window_ENTRAINEUR;
extern GtkWidget *window_MEMBRE;
extern GtkWidget *window_ajout_membre;
extern GtkWidget *window_modif_membre;
extern GtkWidget *window_recherche_membre;

/* Global variable to store the selected member's name for modification */
static char selected_member_name[50] = "";

/* Global variable to store selected photo path temporarily */
static char selected_photo_path[200] = "";

/* ... ALL YOUR EXISTING FUNCTIONS ... */
/* (I'm keeping all the functions you already have - they don't change) */

void populate_treeview(GtkWidget *treeview, Member *members, int count) {
    GtkListStore *store;
    GtkTreeIter iter;
    
    /* liason type/ element */
    store = gtk_list_store_new(11,
        G_TYPE_STRING,  
        G_TYPE_STRING,  
        G_TYPE_STRING,  
        G_TYPE_STRING,  
        G_TYPE_STRING, 
        G_TYPE_STRING,  
        G_TYPE_INT,     
        G_TYPE_STRING, 
        G_TYPE_INT,     
        G_TYPE_INT,     
        G_TYPE_INT);    
    
    
    for (int i = 0; i < count; i++) {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
            0, members[i].nom,
            1, members[i].prenom,
            2, members[i].date_naissance,
            3, members[i].genre,
            4, members[i].telephone,
            5, members[i].email,
            6, members[i].code_postal,
            7, members[i].ville,
            8, members[i].jour,
            9, members[i].mois,
            10, members[i].annee,
            -1);
    }
    
    
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    
    if (gtk_tree_view_get_columns(GTK_TREE_VIEW(treeview)) == NULL) {
        GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
        
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Nom", renderer, "text", 0, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Prénom", renderer, "text", 1, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Date Naissance", renderer, "text", 2, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Genre", renderer, "text", 3, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Téléphone", renderer, "text", 4, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Email", renderer, "text", 5, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Code Postal", renderer, "text", 6, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Ville", renderer, "text", 7, NULL);
    }
}

int resultat;
void on_button62_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    printf("DEBUG: Opening external entraineur project (Ajouter)\n");
    
    /* Launch their project in background */
    int result = system("cd /home/ddg/Desktop/integ1/final_projetC/src/ && ./getsion_cours &");
    
    if (result != 0) {
        printf("ERROR: Failed to launch project12, exit code: %d\n", result);
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur: Impossible de lancer le programme entraineur!\nAssurez-vous que project12 existe et est exécutable.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}
void on_button121_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    printf("DEBUG: Opening external entraineur project (Ajouter)\n");
    
    /* Launch their project in background */
    int result = system("cd /home/ddg/Desktop/integ1/4/src/ && ./finalproject &");
    
    if (result != 0) {
        printf("ERROR: Failed to launch project12, exit code: %d\n", result);
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur: Impossible de lancer le programme entraineur!\nAssurez-vous que project12 existe et est exécutable.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}
void on_button115_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    printf("DEBUG: Opening external entraineur project (Ajouter)\n");
    
    /* Launch their project in background */
    int result = system("cd /home/ddg/Desktop/integ1/Projectwiem/Project12/src/ && ./project12 &");
    
    if (result != 0) {
        printf("ERROR: Failed to launch project12, exit code: %d\n", result);
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur: Impossible de lancer le programme entraineur!\nAssurez-vous que project12 existe et est exécutable.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

/* ADMIN -> Rechercher entraineur */
void on_button67_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    printf("DEBUG: Opening external entraineur project (Rechercher)\n");
    
    /* Launch their project in background */
    int result = system("cd /home/ddg/Desktop/integ1/Projectwiem/Project12/src/ && ./project12 &");
    
    if (result != 0) {
        printf("ERROR: Failed to launch project12, exit code: %d\n", result);
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur: Impossible de lancer le programme entraineur!\nAssurez-vous que project12 existe et est exécutable.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}

/* ADMIN -> Modifier entraineur (if you have this button) */
void on_button116_clicked(GtkWidget *objet_graphique, gpointer user_data)
{
    printf("DEBUG: Opening external entraineur project (Modifier)\n");
    
    /* Launch their project in background */
    int result = system("cd /home/ddg/Desktop/integ1/Projectwiem/Project12/src/ && ./project12 &");
    
    if (result != 0) {
        printf("ERROR: Failed to launch project12, exit code: %d\n", result);
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur: Impossible de lancer le programme entraineur!");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
}










/* Populate entraineurs treeview */
void populate_entraineurs_treeview(GtkWidget *treeview, Entraineur *entraineurs, int count) {
    GtkListStore *store;
    GtkTreeIter iter;
    
    /* Create store with 8 columns */
    store = gtk_list_store_new(8,
        G_TYPE_INT,     // ID
        G_TYPE_STRING,  // Nom
        G_TYPE_STRING,  // Prenom
        G_TYPE_STRING,  // Date naissance
        G_TYPE_STRING,  // Sexe
        G_TYPE_STRING,  // Numero
        G_TYPE_STRING,  // Adresse
        G_TYPE_STRING); // Specialite
    
    /* Add data to store */
    for (int i = 0; i < count; i++) {
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
            0, entraineurs[i].id,
            1, entraineurs[i].nom,
            2, entraineurs[i].prenom,
            3, entraineurs[i].date_naissance,
            4, entraineurs[i].sexe,
            5, entraineurs[i].numero,
            6, entraineurs[i].adresse,
            7, entraineurs[i].specialite,
            -1);
    }
    
    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    /* Create columns if they don't exist */
    if (gtk_tree_view_get_columns(GTK_TREE_VIEW(treeview)) == NULL) {
        GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
        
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
            "Numéro", renderer, "text", 5, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Adresse", renderer, "text", 6, NULL);
        gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(treeview), -1,
            "Spécialité", renderer, "text", 7, NULL);
    }
}

/* Filter and display entraineurs based on checkbuttons and combobox */
void filter_and_display_entraineurs(GtkWidget *window) {
    GtkWidget *treeview = lookup_widget(window, "treeview9");
    GtkWidget *check_homme = lookup_widget(window, "checkbutton9");
    GtkWidget *check_femme = lookup_widget(window, "checkbutton10");
    GtkWidget *combo_specialite = lookup_widget(window, "combobox7");
    
    if (!treeview) {
        printf("DEBUG: Could not find treeview9\n");
        return;
    }
    
    /* Get filter states */
    gboolean show_homme = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_homme));
    gboolean show_femme = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(check_femme));
    
    /* Get selected specialite */
    gchar *selected_specialite = gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_specialite));
    
    printf("DEBUG: Filtering - Homme:%d, Femme:%d, Specialite:%s\n", 
           show_homme, show_femme, selected_specialite ? selected_specialite : "NULL");
    
    /* Load all entraineurs */
    Entraineur *all_entraineurs = NULL;
    int total_count = load_all_entraineurs(&all_entraineurs);
    
    if (total_count == 0 || all_entraineurs == NULL) {
        printf("DEBUG: No entraineurs to display\n");
        GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
        g_object_unref(store);
        if (selected_specialite) g_free(selected_specialite);
        return;
    }
    
    /* Filter entraineurs */
    Entraineur *filtered = (Entraineur *)malloc(total_count * sizeof(Entraineur));
    int filtered_count = 0;
    
    for (int i = 0; i < total_count; i++) {
        gboolean gender_match = FALSE;
        gboolean specialite_match = FALSE;
        
        /* Check gender filter */
        if ((show_homme && (strcmp(all_entraineurs[i].sexe, "Male") == 0 || 
                            strcmp(all_entraineurs[i].sexe, "Homme") == 0)) ||
            (show_femme && (strcmp(all_entraineurs[i].sexe, "Female") == 0 || 
                            strcmp(all_entraineurs[i].sexe, "Femme") == 0))) {
            gender_match = TRUE;
        }
        
        /* Check specialite filter */
        if (selected_specialite == NULL || 
            strlen(selected_specialite) == 0 ||
            strcmp(selected_specialite, "Tous") == 0 ||
            strcasecmp(all_entraineurs[i].specialite, selected_specialite) == 0) {
            specialite_match = TRUE;
        }
        
        /* Add if both filters match */
        if (gender_match && specialite_match) {
            filtered[filtered_count] = all_entraineurs[i];
            filtered_count++;
        }
    }
    
    printf("DEBUG: Filtered %d entraineurs from %d total\n", filtered_count, total_count);
    
    /* Display filtered entraineurs */
    populate_entraineurs_treeview(treeview, filtered, filtered_count);
    
    /* Cleanup */
    free(all_entraineurs);
    free(filtered);
    if (selected_specialite) g_free(selected_specialite);
}

/* Helper function to load all members from file */
int load_all_members(Member **members) {
    FILE *f = fopen(MEMBERS_FILE, "r");
    if (!f) {
        printf("DEBUG: Could not open members file: %s\n", MEMBERS_FILE);
        return 0;
    }
    
    /* Count members first */
    int count = 0;
    Member tmp;
    while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                  tmp.nom, tmp.prenom,
                  &tmp.jour, &tmp.mois, &tmp.annee,
                  tmp.genre, tmp.telephone, tmp.email,
                  &tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance) == 12) {
        count++;
    }
    
    if (count == 0) {
        fclose(f);
        printf("DEBUG: No members found in file\n");
        return 0;
    }
    
    /* Allocate memory for members */
    *members = (Member *)malloc(count * sizeof(Member));
    if (*members == NULL) {
        fclose(f);
        printf("DEBUG: Memory allocation failed\n");
        return 0;
    }
    
    /* Read members again */
    rewind(f);
    int i = 0;
    while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                  (*members)[i].nom, (*members)[i].prenom,
                  &(*members)[i].jour, &(*members)[i].mois, &(*members)[i].annee,
                  (*members)[i].genre, (*members)[i].telephone, (*members)[i].email,
                  &(*members)[i].code_postal, (*members)[i].ville, 
                  (*members)[i].image_path, (*members)[i].date_naissance) == 12) {
        i++;
    }
    
    fclose(f);
    printf("DEBUG: Loaded %d members from file\n", count);
    return count;
}


void on_buttonValiderAjout_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    Member m;
    GtkWidget *nomW = lookup_widget(objet_graphique, "entry76");
    GtkWidget *prenomW = lookup_widget(objet_graphique, "entry77");
    GtkWidget *jourW = lookup_widget(objet_graphique, "spinbutton40");
    GtkWidget *moisW = lookup_widget(objet_graphique, "spinbutton41");
    GtkWidget *anneeW = lookup_widget(objet_graphique, "spinbutton42");
    GtkWidget *telW = lookup_widget(objet_graphique, "entry79");
    GtkWidget *emailW = lookup_widget(objet_graphique, "entry80");
    GtkWidget *postalW = lookup_widget(objet_graphique, "spinbutton43");
    GtkWidget *villeW = lookup_widget(objet_graphique, "entry78");
    GtkWidget *hommeW = lookup_widget(objet_graphique, "radiobutton19");
    GtkWidget *femmeW = lookup_widget(objet_graphique, "radiobutton20");
    GtkWidget *statusW = lookup_widget(objet_graphique, "label310");
    GtkWidget *imageW = lookup_widget(objet_graphique, "image81");
    
    /* Step 1: Open file chooser for photo selection */
    GtkWidget *file_chooser = gtk_file_chooser_dialog_new(
        "Sélectionner une photo",
        NULL,
        GTK_FILE_CHOOSER_ACTION_OPEN,
        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL,
        GTK_STOCK_OPEN, GTK_RESPONSE_ACCEPT,
        NULL);
    
    /* Add filter for image files (PNG, JPG, JPEG) */
    GtkFileFilter *filter = gtk_file_filter_new();
    gtk_file_filter_set_name(filter, "Images (PNG, JPG, JPEG)");
    gtk_file_filter_add_pattern(filter, "*.png");
    gtk_file_filter_add_pattern(filter, "*.PNG");
    gtk_file_filter_add_pattern(filter, "*.jpg");
    gtk_file_filter_add_pattern(filter, "*.JPG");
    gtk_file_filter_add_pattern(filter, "*.jpeg");
    gtk_file_filter_add_pattern(filter, "*.JPEG");
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(file_chooser), filter);
    
    /* Also allow all files */
    GtkFileFilter *filter_all = gtk_file_filter_new();
    gtk_file_filter_set_name(filter_all, "Tous les fichiers");
    gtk_file_filter_add_pattern(filter_all, "*");
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(file_chooser), filter_all);
    
    gint result = gtk_dialog_run(GTK_DIALOG(file_chooser));
    
    if (result == GTK_RESPONSE_ACCEPT) {
        char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(file_chooser));
        strncpy(selected_photo_path, filename, sizeof(selected_photo_path) - 1);
        selected_photo_path[sizeof(selected_photo_path) - 1] = '\0';
        
        printf("DEBUG: Photo selected: %s\n", selected_photo_path);
        
        /* Display photo in image widget */
        if (imageW) {
            GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file_at_scale(selected_photo_path, 150, 150, TRUE, NULL);
            if (pixbuf) {
                gtk_image_set_from_pixbuf(GTK_IMAGE(imageW), pixbuf);
                g_object_unref(pixbuf);
            }
        }
        
        g_free(filename);
    } else {
        printf("DEBUG: No photo selected\n");
        selected_photo_path[0] = '\0'; /* Clear path */
    }
    
    gtk_widget_destroy(file_chooser);
    
    /* Step 2: Now proceed with member addition */
    const char *nom = gtk_entry_get_text(GTK_ENTRY(nomW));
    const char *prenom = gtk_entry_get_text(GTK_ENTRY(prenomW));
    const char *tel = gtk_entry_get_text(GTK_ENTRY(telW));
    
    /* Validation */
    if (strlen(nom) > 10 || strlen(prenom) > 10) {
        gtk_label_set_text(GTK_LABEL(statusW), "Nom et prénom max 10 caractères.");
        return;
    }
    for (int i = 0; i < strlen(nom); i++) if (!isalpha(nom[i])) {
        gtk_label_set_text(GTK_LABEL(statusW), "Nom doit contenir uniquement des lettres.");
        return;
    }
    for (int i = 0; i < strlen(prenom); i++) if (!isalpha(prenom[i])) {
        gtk_label_set_text(GTK_LABEL(statusW), "Prénom doit contenir uniquement des lettres.");
        return;
    }
    
    if (strlen(tel) != 8) {
        gtk_label_set_text(GTK_LABEL(statusW), "Téléphone doit contenir 8 chiffres.");
        return;
    }
    for (int i = 0; i < 8; i++) if (!isdigit(tel[i])) {
        gtk_label_set_text(GTK_LABEL(statusW), "Téléphone invalide.");
        return;
    }
    
    int jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(jourW));
    int mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(moisW));
    int annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(anneeW));
    
    if (jour < 1 || jour > 31 || mois < 1 || mois > 12) {
        gtk_label_set_text(GTK_LABEL(statusW), "Date invalide.");
        return;
    }
    
    char date[11];
    snprintf(date, sizeof(date), "%02d/%02d/%04d", jour, mois, annee);
    
    /* Copy member data */
    strncpy(m.nom, nom, sizeof(m.nom) - 1); 
    m.nom[sizeof(m.nom) - 1] = '\0';
    
    strncpy(m.prenom, prenom, sizeof(m.prenom) - 1); 
    m.prenom[sizeof(m.prenom) - 1] = '\0';
    
    m.jour = jour;
    m.mois = mois;
    m.annee = annee;
    
    strncpy(m.date_naissance, date, sizeof(m.date_naissance) - 1); 
    m.date_naissance[sizeof(m.date_naissance) - 1] = '\0';
    
    strncpy(m.telephone, tel, sizeof(m.telephone) - 1); 
    m.telephone[sizeof(m.telephone) - 1] = '\0';
    
    strncpy(m.email, gtk_entry_get_text(GTK_ENTRY(emailW)), sizeof(m.email) - 1); 
    m.email[sizeof(m.email) - 1] = '\0';
    
    strncpy(m.ville, gtk_entry_get_text(GTK_ENTRY(villeW)), sizeof(m.ville) - 1); 
    m.ville[sizeof(m.ville) - 1] = '\0';
    
    strncpy(m.genre, gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(hommeW)) ? "Homme" : "Femme", sizeof(m.genre) - 1);
    m.genre[sizeof(m.genre) - 1] = '\0';
    
    m.code_postal = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(postalW));
    
    /* Handle photo: copy to photos directory or set to "-" */
    if (strlen(selected_photo_path) > 0) {
        /* Extract filename from path */
        char *filename_only = strrchr(selected_photo_path, '/');
        if (filename_only) {
            filename_only++; /* Skip the '/' */
        } else {
            filename_only = selected_photo_path;
        }
        
        /* Create destination path */
        char dest_path[300];
        snprintf(dest_path, sizeof(dest_path), "%s%s_%s_%s", 
                 PHOTOS_DIR, nom, prenom, filename_only);
        
        /* Copy file using system command */
        char copy_command[600];
        snprintf(copy_command, sizeof(copy_command), "cp \"%s\" \"%s\"", 
                 selected_photo_path, dest_path);
        
        int copy_result = system(copy_command);
        
        if (copy_result == 0) {
            /* Save relative path */
            snprintf(m.image_path, sizeof(m.image_path), "photos/%s_%s_%s", 
                     nom, prenom, filename_only);
            printf("DEBUG: Photo copied to: %s\n", dest_path);
        } else {
            strcpy(m.image_path, "-");
            printf("DEBUG: Failed to copy photo, setting path to '-'\n");
        }
    } else {
        strcpy(m.image_path, "-");
        printf("DEBUG: No photo selected, image_path set to '-'\n");
    }
    
    /* Add member to file */
    int ok = add_member(MEMBERS_FILE, m);
    
    if (ok) {
        /* Show success message */
        GtkWidget *success_dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Membre ajouté avec succès !");
        gtk_dialog_run(GTK_DIALOG(success_dialog));
        gtk_widget_destroy(success_dialog);
        
        /* Update status label */
        gtk_label_set_text(GTK_LABEL(statusW), "Membre ajouté avec succès !");
        
        /* Clear form including photo */
        gtk_entry_set_text(GTK_ENTRY(nomW), "");
        gtk_entry_set_text(GTK_ENTRY(prenomW), "");
        gtk_entry_set_text(GTK_ENTRY(telW), "");
        gtk_entry_set_text(GTK_ENTRY(emailW), "");
        gtk_entry_set_text(GTK_ENTRY(villeW), "");
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(jourW), 1);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(moisW), 1);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(anneeW), 2000);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(postalW), 1000);
        if (imageW) {
            gtk_image_clear(GTK_IMAGE(imageW));
        }
        selected_photo_path[0] = '\0';
        
    } else {
        /* Show error message */
        gtk_label_set_text(GTK_LABEL(statusW), "Erreur lors de l'ajout !");
    }
}

/* Simplified button146 - now just shows instruction */
void on_button146_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    GtkWidget *dialog = gtk_message_dialog_new(NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Veuillez double-cliquer sur un membre dans le tableau pour le modifier.");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

/* Modified: on_button147_clicked - Delete selected row */
void on_button147_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    /* Check if a member is selected */
    if (strlen(selected_member_name) == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Veuillez sélectionner un membre dans le tableau avant de supprimer.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
    
    /* Confirmation dialog */
    GtkWidget *dialog = gtk_message_dialog_new(NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_YES_NO,
        "Êtes-vous sûr de vouloir supprimer le membre '%s' ?", selected_member_name);
    
    int response = gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    
    if (response == GTK_RESPONSE_YES) {
        int ok = delete_member(MEMBERS_FILE, selected_member_name);
        
        if (ok) {
            GtkWidget *success_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_INFO,
                GTK_BUTTONS_OK,
                "Membre supprimé avec succès !");
            gtk_dialog_run(GTK_DIALOG(success_dialog));
            gtk_widget_destroy(success_dialog);
            
            /* Get the parent window */
            GtkWidget *window = gtk_widget_get_toplevel(objet_graphique);
            
            /* Refresh treeview */
            GtkWidget *treeview = lookup_widget(window, "treeview19");
            if (treeview) {
                Member *members = NULL;
                int count = load_all_members(&members);
                
                if (count > 0 && members != NULL) {
                    populate_treeview(treeview, members, count);
                    free(members);
                } else {
                    /* Clear treeview if no members left */
                    GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
                    gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
                    g_object_unref(store);
                }
            }
            
            /* Clear selection */
            selected_member_name[0] = '\0';
            
        } else {
            GtkWidget *error_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Erreur lors de la suppression !");
            gtk_dialog_run(GTK_DIALOG(error_dialog));
            gtk_widget_destroy(error_dialog);
        }
    }
}

/* chercher - updated to filter from displayed members */
void on_button110_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    GtkWidget *entry = lookup_widget(objet_graphique, "entry90");
    GtkWidget *treeview = lookup_widget(objet_graphique, "treeview12");
    
    const char *nom = gtk_entry_get_text(GTK_ENTRY(entry));
    
    if (strlen(nom) == 0) {
        /* If search field is empty, show all members again */
        printf("DEBUG: Search field empty, showing all members\n");
        Member *members = NULL;
        int count = load_all_members(&members);
        
        if (count > 0 && members != NULL) {
            populate_treeview(treeview, members, count);
            free(members);
        }
        return;
    }
    
    /* Search for the member */
    Member found = search_member(MEMBERS_FILE, nom);
    
    if (found.nom[0] == '\0') {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Membre non trouvé !");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        
        /* Keep showing all members in treeview */
        return;
    }
    
    /* Display only the found member in treeview */
    populate_treeview(treeview, &found, 1);
    
    GtkWidget *dialog = gtk_message_dialog_new(NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Membre trouvé !");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

/* LOGIN BUTTON */
void on_button94_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    GtkWidget *emailEntry = lookup_widget(objet_graphique, "entry70");
    GtkWidget *passwordEntry = lookup_widget(objet_graphique, "entry71");
    
    printf("DEBUG: Button clicked!\n");
    
    const char *email = gtk_entry_get_text(GTK_ENTRY(emailEntry));
    const char *password = gtk_entry_get_text(GTK_ENTRY(passwordEntry));
    
    printf("DEBUG: Email = '%s', Password = '%s'\n", email, password);
    
    /* Validation */
    if (strlen(email) == 0 || strlen(password) == 0) {
        printf("DEBUG: Empty fields!\n");
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Veuillez remplir tous les champs.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
    
    /* Check credentials */
    UserType user_type = check_login(email, password);
    
    printf("DEBUG: User type = %d\n", user_type);
    
    switch(user_type) {
        case USER_ADMIN: {
            printf("DEBUG: Opening ADMIN window\n");
            gtk_widget_show(window_ADMIN_);
            gtk_widget_hide(window_login);
            break;
        }
            
        case USER_TRAINER: {
            printf("DEBUG: Opening TRAINER window\n");
            gtk_widget_show(window_ENTRAINEUR);
            gtk_widget_hide(window_login);
            break;
        }
            
        case USER_MEMBER: {
            printf("DEBUG: Opening MEMBER window\n");
            gtk_widget_show(window_MEMBRE);
            gtk_widget_hide(window_login);
            break;
        }
            
        case USER_NONE:
        default: {
            printf("DEBUG: Invalid credentials\n");
            GtkWidget *dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_ERROR,
                GTK_BUTTONS_OK,
                "Email ou mot de passe incorrect !");
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            
            /* Clear password field for security */
            gtk_entry_set_text(GTK_ENTRY(passwordEntry), "");
            break;
        }
    }
    
    printf("DEBUG: Function completed\n");
}

/* ADMIN - Ouvrir fenêtre ajout membre */
void on_button68_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    printf("DEBUG: Opening ajout_membre window\n");
    gtk_widget_show(window_ajout_membre);
}

/* ADMIN - Ouvrir fenêtre modifier membre */
void on_button69_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    printf("DEBUG: Opening modif_membre window\n");
    gtk_widget_show(window_modif_membre);
}

/* ADMIN - Ouvrir fenêtre rechercher membre */
void on_button70_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    printf("DEBUG: Opening recherche_membre window\n");
    gtk_widget_show(window_recherche_membre);
}

/* Called when selection changes in treeview19 */
void on_treeview19_selection_changed(GtkTreeSelection *selection, gpointer user_data) {
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gchar *nom;
        
        /* Get nom from selected row */
        gtk_tree_model_get(model, &iter, 0, &nom, -1);
        
        /* Store the selected member's name */
        strncpy(selected_member_name, nom, sizeof(selected_member_name) - 1);
        selected_member_name[sizeof(selected_member_name) - 1] = '\0';
        
        printf("DEBUG: Member selected: %s\n", selected_member_name);
        
        g_free(nom);
    } else {
        /* No selection */
        selected_member_name[0] = '\0';
        printf("DEBUG: No member selected\n");
    }
}

/* Modified: on_modif_membre_show - Disable entry109 and clear selection */
void on_modif_membre_show(GtkWidget *widget, gpointer user_data) {
    printf("DEBUG: modif_membre window shown\n");
    
    /* Clear the selected member name */
    selected_member_name[0] = '\0';
    
    /* Disable entry109 (search entry) */
    GtkWidget *entry = lookup_widget(widget, "entry109");
    if (entry) {
        gtk_widget_set_sensitive(entry, FALSE);
        gtk_entry_set_text(GTK_ENTRY(entry), "");
    }
    
    GtkWidget *treeview = lookup_widget(widget, "treeview19");
    if (!treeview) {
        printf("DEBUG: Could not find treeview19\n");
        return;
    }
    
    /* Connect selection changed signal */
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    g_signal_connect(G_OBJECT(selection), "changed",
                     G_CALLBACK(on_treeview19_selection_changed), NULL);
    
    Member *members = NULL;
    int count = load_all_members(&members);
    
    if (count > 0 && members != NULL) {
        populate_treeview(treeview, members, count);
        free(members);
        printf("DEBUG: Populated treeview19 with %d members\n", count);
    } else {
        /* Clear treeview if no members */
        GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
        g_object_unref(store);
        printf("DEBUG: No members to display in treeview19\n");
    }
}

/* Show event for recherche_membre window - display all members */
void on_recherche_membre_show(GtkWidget *widget, gpointer user_data) {
    printf("DEBUG: recherche_membre window shown\n");
    
    GtkWidget *treeview = lookup_widget(widget, "treeview12");
    if (!treeview) {
        printf("DEBUG: Could not find treeview12\n");
        return;
    }
    
    Member *members = NULL;
    int count = load_all_members(&members);
    
    if (count > 0 && members != NULL) {
        populate_treeview(treeview, members, count);
        free(members);
        printf("DEBUG: Populated treeview12 with %d members\n", count);
    } else {
        /* Clear treeview if no members */
        GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
        gtk_tree_view_set_model(GTK_TREE_VIEW(treeview), GTK_TREE_MODEL(store));
        g_object_unref(store);
        printf("DEBUG: No members to display in treeview12\n");
    }
}

/* Modified: on_treeview19_row_activated - Show edit dialog when row is double-clicked */
void on_treeview19_row_activated(GtkTreeView *treeview, GtkTreePath *path, 
                                  GtkTreeViewColumn *column, gpointer user_data) {
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    model = gtk_tree_view_get_model(treeview);
    
    if (gtk_tree_model_get_iter(model, &iter, path)) {
        gchar *nom, *prenom, *date_nais, *genre, *tel, *email, *ville;
        gint code_postal, jour, mois, annee;
        
        /* Get data from selected row */
        gtk_tree_model_get(model, &iter,
            0, &nom,
            1, &prenom,
            2, &date_nais,
            3, &genre,
            4, &tel,
            5, &email,
            6, &code_postal,
            7, &ville,
            8, &jour,
            9, &mois,
            10, &annee,
            -1);
        
        /* Store the selected member's name */
        strncpy(selected_member_name, nom, sizeof(selected_member_name) - 1);
        selected_member_name[sizeof(selected_member_name) - 1] = '\0';
        
        /* Create dialog with form */
        GtkWidget *dialog = gtk_dialog_new_with_buttons(
            "Modifier Membre",
            GTK_WINDOW(gtk_widget_get_toplevel(GTK_WIDGET(treeview))),
            GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
            GTK_STOCK_OK,
            GTK_RESPONSE_ACCEPT,
            GTK_STOCK_CANCEL,
            GTK_RESPONSE_REJECT,
            NULL);
        
        /* Create form widgets */
        GtkWidget *vbox = GTK_DIALOG(dialog)->vbox;
        GtkWidget *table = gtk_table_new(9, 2, FALSE);
        gtk_table_set_row_spacings(GTK_TABLE(table), 5);
        gtk_table_set_col_spacings(GTK_TABLE(table), 5);
        gtk_container_set_border_width(GTK_CONTAINER(table), 10);
        gtk_box_pack_start(GTK_BOX(vbox), table, TRUE, TRUE, 0);
        
        /* Nom */
        GtkWidget *label_nom = gtk_label_new("Nom:");
        GtkWidget *entry_nom = gtk_entry_new();
        gtk_entry_set_text(GTK_ENTRY(entry_nom), nom);
        gtk_table_attach_defaults(GTK_TABLE(table), label_nom, 0, 1, 0, 1);
        gtk_table_attach_defaults(GTK_TABLE(table), entry_nom, 1, 2, 0, 1);
        
        /* Prenom */
        GtkWidget *label_prenom = gtk_label_new("Prénom:");
        GtkWidget *entry_prenom = gtk_entry_new();
        gtk_entry_set_text(GTK_ENTRY(entry_prenom), prenom);
        gtk_table_attach_defaults(GTK_TABLE(table), label_prenom, 0, 1, 1, 2);
        gtk_table_attach_defaults(GTK_TABLE(table), entry_prenom, 1, 2, 1, 2);
        
        /* Date de naissance */
        GtkWidget *label_date = gtk_label_new("Date (J/M/A):");
        GtkWidget *hbox_date = gtk_hbox_new(FALSE, 5);
        GtkWidget *spin_jour = gtk_spin_button_new_with_range(1, 31, 1);
        GtkWidget *spin_mois = gtk_spin_button_new_with_range(1, 12, 1);
        GtkWidget *spin_annee = gtk_spin_button_new_with_range(1900, 2024, 1);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_jour), jour);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_mois), mois);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_annee), annee);
        gtk_box_pack_start(GTK_BOX(hbox_date), spin_jour, TRUE, TRUE, 0);
        gtk_box_pack_start(GTK_BOX(hbox_date), spin_mois, TRUE, TRUE, 0);
        gtk_box_pack_start(GTK_BOX(hbox_date), spin_annee, TRUE, TRUE, 0);
        gtk_table_attach_defaults(GTK_TABLE(table), label_date, 0, 1, 2, 3);
        gtk_table_attach_defaults(GTK_TABLE(table), hbox_date, 1, 2, 2, 3);
        
        /* Genre */
        GtkWidget *label_genre = gtk_label_new("Genre:");
        GtkWidget *hbox_genre = gtk_hbox_new(FALSE, 5);
        GtkWidget *radio_homme = gtk_radio_button_new_with_label(NULL, "Homme");
        GtkWidget *radio_femme = gtk_radio_button_new_with_label_from_widget(
            GTK_RADIO_BUTTON(radio_homme), "Femme");
        if (strcmp(genre, "Homme") == 0)
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_homme), TRUE);
        else
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(radio_femme), TRUE);
        gtk_box_pack_start(GTK_BOX(hbox_genre), radio_homme, FALSE, FALSE, 0);
        gtk_box_pack_start(GTK_BOX(hbox_genre), radio_femme, FALSE, FALSE, 0);
        gtk_table_attach_defaults(GTK_TABLE(table), label_genre, 0, 1, 3, 4);
        gtk_table_attach_defaults(GTK_TABLE(table), hbox_genre, 1, 2, 3, 4);
        
        /* Telephone */
        GtkWidget *label_tel = gtk_label_new("Téléphone:");
        GtkWidget *entry_tel = gtk_entry_new();
        gtk_entry_set_text(GTK_ENTRY(entry_tel), tel);
        gtk_table_attach_defaults(GTK_TABLE(table), label_tel, 0, 1, 4, 5);
        gtk_table_attach_defaults(GTK_TABLE(table), entry_tel, 1, 2, 4, 5);
        
        /* Email */
        GtkWidget *label_email = gtk_label_new("Email:");
        GtkWidget *entry_email = gtk_entry_new();
        gtk_entry_set_text(GTK_ENTRY(entry_email), email);
        gtk_table_attach_defaults(GTK_TABLE(table), label_email, 0, 1, 5, 6);
        gtk_table_attach_defaults(GTK_TABLE(table), entry_email, 1, 2, 5, 6);
        
        /* Code Postal */
        GtkWidget *label_postal = gtk_label_new("Code Postal:");
        GtkWidget *spin_postal = gtk_spin_button_new_with_range(1000, 9999, 1);
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin_postal), code_postal);
        gtk_table_attach_defaults(GTK_TABLE(table), label_postal, 0, 1, 6, 7);
        gtk_table_attach_defaults(GTK_TABLE(table), spin_postal, 1, 2, 6, 7);
        
        /* Ville */
        GtkWidget *label_ville = gtk_label_new("Ville:");
        GtkWidget *entry_ville = gtk_entry_new();
        gtk_entry_set_text(GTK_ENTRY(entry_ville), ville);
        gtk_table_attach_defaults(GTK_TABLE(table), label_ville, 0, 1, 7, 8);
        gtk_table_attach_defaults(GTK_TABLE(table), entry_ville, 1, 2, 7, 8);
        
        gtk_widget_show_all(dialog);
        
        /* Run dialog and get response */
        gint result = gtk_dialog_run(GTK_DIALOG(dialog));
        
        if (result == GTK_RESPONSE_ACCEPT) {
            /* Get data from form */
            const char *new_nom = gtk_entry_get_text(GTK_ENTRY(entry_nom));
            const char *new_prenom = gtk_entry_get_text(GTK_ENTRY(entry_prenom));
            const char *new_tel = gtk_entry_get_text(GTK_ENTRY(entry_tel));
            const char *new_email = gtk_entry_get_text(GTK_ENTRY(entry_email));
            const char *new_ville = gtk_entry_get_text(GTK_ENTRY(entry_ville));
            
            /* Validation */
            int valid = 1;
            char error_msg[200];
            
            if (strlen(new_nom) > 10 || strlen(new_prenom) > 10) {
                strcpy(error_msg, "Nom et prénom max 10 caractères.");
                valid = 0;
            } else if (strlen(new_tel) != 8) {
                strcpy(error_msg, "Téléphone doit contenir 8 chiffres.");
                valid = 0;
            } else {
                for (int i = 0; i < strlen(new_nom); i++) {
                    if (!isalpha(new_nom[i])) {
                        strcpy(error_msg, "Nom doit contenir uniquement des lettres.");
                        valid = 0;
                        break;
                    }
                }
                for (int i = 0; i < strlen(new_prenom); i++) {
                    if (!isalpha(new_prenom[i])) {
                        strcpy(error_msg, "Prénom doit contenir uniquement des lettres.");
                        valid = 0;
                        break;
                    }
                }
                for (int i = 0; i < 8; i++) {
                    if (!isdigit(new_tel[i])) {
                        strcpy(error_msg, "Téléphone invalide.");
                        valid = 0;
                        break;
                    }
                }
            }
            
            if (!valid) {
                gtk_widget_destroy(dialog);
                GtkWidget *error_dialog = gtk_message_dialog_new(NULL,
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_ERROR,
                    GTK_BUTTONS_OK,
                    "%s", error_msg);
                gtk_dialog_run(GTK_DIALOG(error_dialog));
                gtk_widget_destroy(error_dialog);
                
                /* Free allocated strings */
                g_free(nom);
                g_free(prenom);
                g_free(date_nais);
                g_free(genre);
                g_free(tel);
                g_free(email);
                g_free(ville);
                return;
            }
            
            /* Create Member struct with new data */
            Member newData;
            strncpy(newData.nom, new_nom, sizeof(newData.nom) - 1);
            newData.nom[sizeof(newData.nom) - 1] = '\0';
            
            strncpy(newData.prenom, new_prenom, sizeof(newData.prenom) - 1);
            newData.prenom[sizeof(newData.prenom) - 1] = '\0';
            
            newData.jour = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_jour));
            newData.mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_mois));
            newData.annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_annee));
            
            char date[11];
            snprintf(date, sizeof(date), "%02d/%02d/%04d", newData.jour, newData.mois, newData.annee);
            strncpy(newData.date_naissance, date, sizeof(newData.date_naissance) - 1);
            newData.date_naissance[sizeof(newData.date_naissance) - 1] = '\0';
            
            strncpy(newData.telephone, new_tel, sizeof(newData.telephone) - 1);
            newData.telephone[sizeof(newData.telephone) - 1] = '\0';
            
            strncpy(newData.email, new_email, sizeof(newData.email) - 1);
            newData.email[sizeof(newData.email) - 1] = '\0';
            
            strncpy(newData.ville, new_ville, sizeof(newData.ville) - 1);
            newData.ville[sizeof(newData.ville) - 1] = '\0';
            
            strncpy(newData.genre, 
                    gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(radio_homme)) ? "Homme" : "Femme",
                    sizeof(newData.genre) - 1);
            newData.genre[sizeof(newData.genre) - 1] = '\0';
            
            newData.code_postal = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_postal));
            
            strcpy(newData.image_path, "-");
            
            gtk_widget_destroy(dialog);
            
            /* Confirmation */
            GtkWidget *confirm_dialog = gtk_message_dialog_new(NULL,
                GTK_DIALOG_MODAL,
                GTK_MESSAGE_QUESTION,
                GTK_BUTTONS_YES_NO,
                "Êtes-vous sûr de vouloir modifier le membre '%s' ?", selected_member_name);
            
            int response = gtk_dialog_run(GTK_DIALOG(confirm_dialog));
            gtk_widget_destroy(confirm_dialog);
            
            if (response == GTK_RESPONSE_YES) {
                /* Modify in file */
                int ok = modify_member(MEMBERS_FILE, selected_member_name, newData);
                
                if (ok) {
                    GtkWidget *success_dialog = gtk_message_dialog_new(NULL,
                        GTK_DIALOG_MODAL,
                        GTK_MESSAGE_INFO,
                        GTK_BUTTONS_OK,
                        "Membre modifié avec succès !");
                    gtk_dialog_run(GTK_DIALOG(success_dialog));
                    gtk_widget_destroy(success_dialog);
                    
                    /* Refresh treeview */
                    Member *members = NULL;
                    int count = load_all_members(&members);
                    
                    if (count > 0 && members != NULL) {
                        populate_treeview(GTK_WIDGET(treeview), members, count);
                        free(members);
                    }
                } else {
                    GtkWidget *error_dialog = gtk_message_dialog_new(NULL,
                        GTK_DIALOG_MODAL,
                        GTK_MESSAGE_ERROR,
                        GTK_BUTTONS_OK,
                        "Erreur lors de la modification !");
                    gtk_dialog_run(GTK_DIALOG(error_dialog));
                    gtk_widget_destroy(error_dialog);
                }
            }
        } else {
            gtk_widget_destroy(dialog);
        }
        
        /* Free allocated strings */
        g_free(nom);
        g_free(prenom);
        g_free(date_nais);
        g_free(genre);
        g_free(tel);
        g_free(email);
        g_free(ville);
        
        /* DON'T clear selection - keep it for delete button */
        printf("DEBUG: Dialog closed, member '%s' still selected\n", selected_member_name);
    }
}

void on_treeview12_row_activated(GtkTreeView *treeview, GtkTreePath *path, 
                                  GtkTreeViewColumn *column, gpointer user_data) {

}

/* NEW MEMBRE WINDOW FUNCTIONS */

/* Show event for MEMBRE window */
void on_MEMBRE_show(GtkWidget *widget, gpointer user_data) {
    printf("DEBUG: MEMBRE window shown\n");
    
    /* Setup combobox with specialties */
    GtkWidget *combo = lookup_widget(widget, "combobox7");
    if (combo) {
        /* Clear all existing items first (loop until empty) */
        while (gtk_combo_box_get_active(GTK_COMBO_BOX(combo)) >= 0 || 
               gtk_tree_model_iter_n_children(gtk_combo_box_get_model(GTK_COMBO_BOX(combo)), NULL) > 0) {
            gtk_combo_box_remove_text(GTK_COMBO_BOX(combo), 0);
        }
        
        /* Add specialty items */
        gtk_combo_box_append_text(GTK_COMBO_BOX(combo), "Tous");
        gtk_combo_box_append_text(GTK_COMBO_BOX(combo), "fitness");
        gtk_combo_box_append_text(GTK_COMBO_BOX(combo), "yoga");
        gtk_combo_box_append_text(GTK_COMBO_BOX(combo), "musculation");
        gtk_combo_box_append_text(GTK_COMBO_BOX(combo), "cardio");
        
        /* Set default to "Tous" (index 0) */
        gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);
        
        printf("DEBUG: ComboBox configured with specialties\n");
    }
    
    /* Set checkbuttons to active by default */
    GtkWidget *check_homme = lookup_widget(widget, "checkbutton9");
    GtkWidget *check_femme = lookup_widget(widget, "checkbutton10");
    
    if (check_homme) {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_homme), TRUE);
    }
    if (check_femme) {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_femme), TRUE);
    }
    
    /* Display all entraineurs */
    filter_and_display_entraineurs(widget);
}

/* Button90 - Verify member and reserve */
void on_button90_clicked(GtkWidget *objet_graphique, gpointer user_data) {
    GtkWidget *window = gtk_widget_get_toplevel(objet_graphique);
    
    GtkWidget *entry_nom = lookup_widget(window, "entry65");
    GtkWidget *entry_prenom = lookup_widget(window, "entry66");
    GtkWidget *entry_tel = lookup_widget(window, "entry67");
    GtkWidget *treeview = lookup_widget(window, "treeview9");
    
    if (!entry_nom || !entry_prenom || !entry_tel || !treeview) {
        printf("DEBUG: Could not find required widgets\n");
        return;
    }
    
    const char *nom = gtk_entry_get_text(GTK_ENTRY(entry_nom));
    const char *prenom = gtk_entry_get_text(GTK_ENTRY(entry_prenom));
    const char *telephone = gtk_entry_get_text(GTK_ENTRY(entry_tel));
    
    /* Validation - check if fields are filled */
    if (strlen(nom) == 0 || strlen(prenom) == 0 || strlen(telephone) == 0) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Veuillez remplir tous les champs (nom, prénom, téléphone).");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
    
    /* Verify member exists */
    int member_exists = verify_member_exists(nom, prenom, telephone);
    
    if (!member_exists) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Membre non trouvé ! Vérifiez vos informations.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
    
    /* Check if member already has a reservation */
    int has_reservation = check_member_has_reservation(RESERVATIONS_FILE, telephone);
    
    if (has_reservation) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Ce membre a déjà une réservation ! Un membre ne peut avoir qu'un seul coach.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
    
    /* Get selected trainer from treeview */
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(treeview));
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING,
            GTK_BUTTONS_OK,
            "Veuillez sélectionner un entraineur dans le tableau.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }
    
    /* Get trainer data from selected row */
    gint trainer_id;
    gchar *trainer_nom, *trainer_prenom, *trainer_specialite;
    
    gtk_tree_model_get(model, &iter,
        0, &trainer_id,
        1, &trainer_nom,
        2, &trainer_prenom,
        7, &trainer_specialite,
        -1);
    
    /* Create reservation */
    Reservation reservation;
    strncpy(reservation.member_nom, nom, sizeof(reservation.member_nom) - 1);
    reservation.member_nom[sizeof(reservation.member_nom) - 1] = '\0';
    
    strncpy(reservation.member_prenom, prenom, sizeof(reservation.member_prenom) - 1);
    reservation.member_prenom[sizeof(reservation.member_prenom) - 1] = '\0';
    
    strncpy(reservation.member_telephone, telephone, sizeof(reservation.member_telephone) - 1);
    reservation.member_telephone[sizeof(reservation.member_telephone) - 1] = '\0';
    
    reservation.trainer_id = trainer_id;
    
    strncpy(reservation.trainer_nom, trainer_nom, sizeof(reservation.trainer_nom) - 1);
    reservation.trainer_nom[sizeof(reservation.trainer_nom) - 1] = '\0';
    
    strncpy(reservation.trainer_prenom, trainer_prenom, sizeof(reservation.trainer_prenom) - 1);
    reservation.trainer_prenom[sizeof(reservation.trainer_prenom) - 1] = '\0';
    
    strncpy(reservation.trainer_specialite, trainer_specialite, sizeof(reservation.trainer_specialite) - 1);
    reservation.trainer_specialite[sizeof(reservation.trainer_specialite) - 1] = '\0';
    
    /* Save reservation */
    int success = add_reservation(RESERVATIONS_FILE, reservation);
    
    if (success) {
        /* Show success message */
        char message[300];
        snprintf(message, sizeof(message),
                "Réservation effectuée avec succès !\n\n"
                "Membre: %s %s\n"
                "Coach: %s %s\n"
                "Spécialité: %s",
                nom, prenom, trainer_nom, trainer_prenom, trainer_specialite);
        
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "%s", message);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        
        /* Clear the entry fields */
        gtk_entry_set_text(GTK_ENTRY(entry_nom), "");
        gtk_entry_set_text(GTK_ENTRY(entry_prenom), "");
        gtk_entry_set_text(GTK_ENTRY(entry_tel), "");
        
        /* Clear treeview selection */
        gtk_tree_selection_unselect_all(selection);
        
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erreur lors de la réservation !");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
    
    /* Free allocated strings */
    g_free(trainer_nom);
    g_free(trainer_prenom);
    g_free(trainer_specialite);
}

/* Treeview9 row activated */
void on_treeview9_row_activated(GtkTreeView *treeview, GtkTreePath *path, 
                                 GtkTreeViewColumn *column, gpointer user_data) {
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    model = gtk_tree_view_get_model(treeview);
    
    if (gtk_tree_model_get_iter(model, &iter, path)) {
        gint id;
        gchar *nom, *prenom, *specialite;
        
        gtk_tree_model_get(model, &iter,
            0, &id,
            1, &nom,
            2, &prenom,
            7, &specialite,
            -1);
        
        printf("DEBUG: Selected entraineur: ID=%d, %s %s (%s)\n", id, nom, prenom, specialite);
        
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "Entraineur sélectionné:\n%s %s\nSpécialité: %s", nom, prenom, specialite);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        
        g_free(nom);
        g_free(prenom);
        g_free(specialite);
    }
}

/* Checkbutton9 (Homme) toggled */
void on_checkbutton9_toggled(GtkToggleButton *togglebutton, gpointer user_data) {
    GtkWidget *window = gtk_widget_get_toplevel(GTK_WIDGET(togglebutton));
    printf("DEBUG: Checkbutton Homme toggled\n");
    filter_and_display_entraineurs(window);
}

/* Checkbutton10 (Femme) toggled */
void on_checkbutton10_toggled(GtkToggleButton *togglebutton, gpointer user_data) {
    GtkWidget *window = gtk_widget_get_toplevel(GTK_WIDGET(togglebutton));
    printf("DEBUG: Checkbutton Femme toggled\n");
    filter_and_display_entraineurs(window);
}

/* Combobox7 (Specialite) changed */
void on_combobox7_changed(GtkComboBox *combobox, gpointer user_data) {
    GtkWidget *window = gtk_widget_get_toplevel(GTK_WIDGET(combobox));
    printf("DEBUG: Combobox specialite changed\n");
    filter_and_display_entraineurs(window);
}

/* Simple background setter for GTK 2 windows */
void set_window_background_simple(GtkWidget *window, const char *image_path) {
    printf("DEBUG: Attempting to set background from: %s\n", image_path);
    
    /* Check if file exists */
    FILE *test_file = fopen(image_path, "r");
    if (!test_file) {
        printf("ERROR: Image file does not exist or cannot be opened: %s\n", image_path);
        return;
    }
    fclose(test_file);
    printf("DEBUG: Image file exists and is readable\n");
    
    /* Load the image */
    GError *error = NULL;
    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(image_path, &error);
    
    if (error) {
        printf("ERROR: Failed to load background image '%s': %s\n", image_path, error->message);
        g_error_free(error);
        return;
    }
    
    if (!pixbuf) {
        printf("ERROR: Failed to create pixbuf from '%s'\n", image_path);
        return;
    }
    
    printf("DEBUG: Pixbuf created successfully. Image size: %dx%d\n", 
           gdk_pixbuf_get_width(pixbuf), gdk_pixbuf_get_height(pixbuf));
    
    /* Get window size */
    gint width, height;
    gtk_window_get_size(GTK_WINDOW(window), &width, &height);
    
    printf("DEBUG: Window size: %dx%d\n", width, height);
    
    /* If window size is not set yet, use default */
    if (width <= 1 || height <= 1) {
        width = 800;
        height = 600;
        printf("DEBUG: Using default size: %dx%d\n", width, height);
    }
    
    /* Scale image to window size */
    GdkPixbuf *scaled = gdk_pixbuf_scale_simple(pixbuf, width, height, GDK_INTERP_BILINEAR);
    g_object_unref(pixbuf);
    
    if (!scaled) {
        printf("ERROR: Failed to scale pixbuf\n");
        return;
    }
    
    printf("DEBUG: Image scaled successfully\n");
    
    /* Convert to pixmap */
    GdkPixmap *pixmap = NULL;
    gdk_pixbuf_render_pixmap_and_mask(scaled, &pixmap, NULL, 0);
    g_object_unref(scaled);
    
    if (!pixmap) {
        printf("ERROR: Failed to create pixmap\n");
        return;
    }
    
    printf("DEBUG: Pixmap created successfully\n");
    
    /* Make sure window is realized */
    if (!GTK_WIDGET_REALIZED(window)) {
        printf("DEBUG: Window not realized, realizing now...\n");
        gtk_widget_realize(window);
    }
    
    /* Apply to window's GdkWindow */
    GdkWindow *gdk_window = gtk_widget_get_window(window);
    
    if (gdk_window) {
        gdk_window_set_back_pixmap(gdk_window, pixmap, FALSE);
        gdk_window_clear(gdk_window);
        printf("SUCCESS: Background applied to window!\n");
        g_object_unref(pixmap);
    } else {
        printf("ERROR: Could not get GdkWindow from widget\n");
    }
}

/* ========== WINDOW DELETE EVENT HANDLERS ========== */
/* These prevent windows from being destroyed when user clicks X button */
/* Instead, windows are just hidden and can be shown again */

gboolean on_ajout_membre_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: ajout_membre window close requested - hiding instead of destroying\n");
    gtk_widget_hide(widget);
    return TRUE;  /* Prevent default destruction */
}

gboolean on_modif_membre_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: modif_membre window close requested - hiding instead of destroying\n");
    gtk_widget_hide(widget);
    return TRUE;
}

gboolean on_recherche_membre_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: recherche_membre window close requested - hiding instead of destroying\n");
    gtk_widget_hide(widget);
    return TRUE;
}

gboolean on_ADMIN__delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: ADMIN window close requested - hiding instead of destroying\n");
    gtk_widget_hide(widget);
    return TRUE;
}

gboolean on_MEMBRE_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: MEMBRE window close requested - hiding instead of destroying\n");
    gtk_widget_hide(widget);
    return TRUE;
}

gboolean on_ENTRAINEUR_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: ENTRAINEUR window close requested - hiding instead of destroying\n");
    gtk_widget_hide(widget);
    return TRUE;
}

gboolean on_login_delete_event(GtkWidget *widget, GdkEvent *event, gpointer user_data) {
    printf("DEBUG: Login window close requested - exiting application\n");
    gtk_main_quit();  /* Exit application when login window is closed */
    return FALSE;
}
