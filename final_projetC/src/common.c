#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/stat.h>

// ============================================================================
// FONCTIONS GESTION FICHIERS
// ============================================================================

int fichier_existe(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

void creer_fichier_si_inexistant(const char *filename) {
    if (!fichier_existe(filename)) {
        FILE *file = fopen(filename, "w");
        if (file) {
            fclose(file);
            printf("Fichier %s créé\n", filename);
        } else {
            printf("Erreur création fichier %s\n", filename);
        }
    }
}

void initialiser_fichiers_donnees() {
    printf("Initialisation des fichiers de données...\n");
    
    // Créer les fichiers nécessaires
    creer_fichier_si_inexistant("login.txt");
    creer_fichier_si_inexistant("cours.txt");
    
    // Ajouter un admin par défaut si le fichier login est vide
    if (est_fichier_vide("login.txt")) {
        ajouter_utilisateur("admin", "admin123", "admin", 0);
        printf("Compte admin créé (admin/admin123)\n");
    }
}

int compter_lignes_fichier(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return 0;
    
    int count = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        count++;
    }
    fclose(file);
    return count;
}

int est_fichier_vide(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return 1;
    
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);
    
    return size == 0;
}

// ============================================================================
// FONCTIONS AUTHENTIFICATION
// ============================================================================

int verifier_login(const char *username, const char *password, char *user_type, int *user_id) {
    FILE *file = fopen("login.txt", "r");
    if (!file) {
        printf("Erreur: Impossible d'ouvrir login.txt\n");
        return 0;
    }
    
    Utilisateur user;
    int trouve = 0;
    
    while (fscanf(file, "%49s %49s %19s %d", 
                  user.username, user.password, user.type, &user.user_id) == 4) {
        if (strcmp(user.username, username) == 0 && 
            strcmp(user.password, password) == 0) {
            strcpy(user_type, user.type);
            *user_id = user.user_id;
            trouve = 1;
            break;
        }
    }
    
    fclose(file);
    return trouve;
}

int ajouter_utilisateur(const char *username, const char *password, const char *type, int user_id) {
    if (utilisateur_existe(username)) {
        printf("Erreur: L'utilisateur %s existe déjà\n", username);
        return 0;
    }
    
    FILE *file = fopen("login.txt", "a");
    if (!file) {
        printf("Erreur: Impossible d'ouvrir login.txt\n");
        return 0;
    }
    
    fprintf(file, "%s %s %s %d\n", username, password, type, user_id);
    fclose(file);
    return 1;
}

int utilisateur_existe(const char *username) {
    FILE *file = fopen("login.txt", "r");
    if (!file) return 0;
    
    Utilisateur user;
    int existe = 0;
    
    while (fscanf(file, "%49s %49s %19s %d", 
                  user.username, user.password, user.type, &user.user_id) == 4) {
        if (strcmp(user.username, username) == 0) {
            existe = 1;
            break;
        }
    }
    
    fclose(file);
    return existe;
}

int supprimer_utilisateur(const char *username) {
    FILE *file = fopen("login.txt", "r");
    if (!file) return 0;
    
    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        fclose(file);
        return 0;
    }
    
    Utilisateur user;
    int supprime = 0;
    
    while (fscanf(file, "%49s %49s %19s %d", 
                  user.username, user.password, user.type, &user.user_id) == 4) {
        if (strcmp(user.username, username) != 0) {
            fprintf(temp, "%s %s %s %d\n", user.username, user.password, user.type, user.user_id);
        } else {
            supprime = 1;
        }
    }
    
    fclose(file);
    fclose(temp);
    
    remove("login.txt");
    rename("temp.txt", "login.txt");
    
    return supprime;
}

// ============================================================================
// FONCTIONS GÉNÉRATION ID
// ============================================================================

int get_prochain_id_cours() {
    return compter_lignes_fichier("cours.txt") + 1;
}

// ============================================================================
// FONCTIONS VALIDATION
// ============================================================================

int est_email_valide(const char *email) {
    int at_count = 0;
    int dot_count = 0;
    int length = strlen(email);
    
    for (int i = 0; i < length; i++) {
        if (email[i] == '@') at_count++;
        if (email[i] == '.') dot_count++;
    }
    
    return (at_count == 1 && dot_count >= 1 && length >= 5);
}

int est_date_valide(const char *date) {
    int j, m, a;
    return sscanf(date, "%d/%d/%d", &j, &m, &a) == 3;
}

int est_nom_valide(const char *nom) {
    int length = strlen(nom);
    if (length < 2 || length > 29) return 0;
    
    for (int i = 0; i < length; i++) {
        if (!isalpha(nom[i]) && nom[i] != ' ' && nom[i] != '-') {
            return 0;
        }
    }
    return 1;
}

int est_age_valide(int age) {
    return (age >= 5 && age <= 120);
}

// ============================================================================
// FONCTIONS DATE ET HEURE
// ============================================================================

void get_date_actuelle(char *date) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(date, 11, "%d/%m/%Y", tm_info);
}

void get_heure_actuelle(char *heure) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(heure, 9, "%H:%M:%S", tm_info);
}

void get_datetime_actuelle(char *datetime) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(datetime, 20, "%d/%m/%Y %H:%M:%S", tm_info);
}

int comparer_dates(const char *date1, const char *date2) {
    int j1, m1, a1, j2, m2, a2;
    sscanf(date1, "%d/%d/%d", &j1, &m1, &a1);
    sscanf(date2, "%d/%d/%d", &j2, &m2, &a2);
    
    if (a1 != a2) return (a1 < a2) ? -1 : 1;
    if (m1 != m2) return (m1 < m2) ? -1 : 1;
    if (j1 != j2) return (j1 < j2) ? -1 : 1;
    return 0;
}

// ============================================================================
// FONCTIONS CHAÎNES DE CARACTÈRES
// ============================================================================

void trim_string(char *str) {
    char *end;
    
    // Trim leading space
    while(isspace((unsigned char)*str)) str++;
    
    if(*str == 0) return;
    
    // Trim trailing space
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    
    // Write new null terminator
    *(end+1) = 0;
}

void to_uppercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int contient_seulement_lettres(const char *str) {
    for(int i = 0; str[i]; i++) {
        if(!isalpha(str[i]) && str[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

int contient_seulement_chiffres(const char *str) {
    for(int i = 0; str[i]; i++) {
        if(!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// ============================================================================
// FONCTIONS STATISTIQUES
// ============================================================================

int get_nombre_cours_actifs() {
    return compter_lignes_fichier("cours.txt");
}

// ============================================================================
// FONCTIONS RAPPORTS
// ============================================================================

void generer_rapport_cours(const char *filename) {
    FILE *rapport = fopen(filename, "w");
    if (!rapport) return;
    
    fprintf(rapport, "RAPPORT COURS\n");
    fprintf(rapport, "=============\n");
    fprintf(rapport, "Nombre total: %d\n", get_nombre_cours_actifs());
    
    fclose(rapport);
}
