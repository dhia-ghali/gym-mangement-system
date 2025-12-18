#ifndef COMMON_H
#define COMMON_H

#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// STRUCTURES UNIFIQUES
// ============================================================================

typedef struct {
    int id;
    char cours[30];
    char coach[30];
    char date_heure[30];
    char salle[20];
    char niveau[20];
} Cours;

// ============================================================================
// STRUCTURE AUTHENTIFICATION
// ============================================================================

typedef struct {
    char username[50];
    char password[50];
    char type[20];
    int user_id;
} Utilisateur;

// ============================================================================
// FONCTIONS AUTHENTIFICATION
// ============================================================================

int verifier_login(const char *username, const char *password, char *user_type, int *user_id);
int ajouter_utilisateur(const char *username, const char *password, const char *type, int user_id);
int utilisateur_existe(const char *username);
int supprimer_utilisateur(const char *username);

// ============================================================================
// FONCTIONS GESTION FICHIERS
// ============================================================================

int fichier_existe(const char *filename);
void creer_fichier_si_inexistant(const char *filename);
void initialiser_fichiers_donnees();
int compter_lignes_fichier(const char *filename);
int est_fichier_vide(const char *filename);

// ============================================================================
// FONCTIONS GÉNÉRATION ID
// ============================================================================

int get_prochain_id_cours();

// ============================================================================
// FONCTIONS VALIDATION
// ============================================================================

int est_email_valide(const char *email);
int est_date_valide(const char *date);
int est_nom_valide(const char *nom);
int est_age_valide(int age);

// ============================================================================
// FONCTIONS DATE ET HEURE
// ============================================================================

void get_date_actuelle(char *date);
void get_heure_actuelle(char *heure);
void get_datetime_actuelle(char *datetime);
int comparer_dates(const char *date1, const char *date2);

// ============================================================================
// FONCTIONS CHAÎNES DE CARACTÈRES
// ============================================================================

void trim_string(char *str);
void to_uppercase(char *str);
void to_lowercase(char *str);
int contient_seulement_lettres(const char *str);
int contient_seulement_chiffres(const char *str);

// ============================================================================
// FONCTIONS STATISTIQUES
// ============================================================================

int get_nombre_cours_actifs();

// ============================================================================
// FONCTIONS RAPPORTS
// ============================================================================

void generer_rapport_cours(const char *filename);

#endif
