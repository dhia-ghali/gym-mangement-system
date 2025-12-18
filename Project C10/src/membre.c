#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "membre.h"

/* Add member (append line) */
int add_member(const char *filename, Member m)
{
    FILE *f = fopen(filename, "a");
    if (f == NULL)
        return 0;
    
    fprintf(f, "%s %s %d %d %d %s %s %s %d %s %s %s\n",
            m.nom, m.prenom,
            m.jour, m.mois, m.annee,
            m.genre, m.telephone, m.email,
            m.code_postal, m.ville, m.image_path, m.date_naissance);
    fclose(f);
    return 1;
}

/* Modify member by name (first match) */
int modify_member(const char *filename, const char *nom, Member newData)
{
    Member tmp;
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    int found = 0;
    
    if (!f || !temp)
        return 0;
    
    while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                  tmp.nom, tmp.prenom,
                  &tmp.jour, &tmp.mois, &tmp.annee,
                  tmp.genre, tmp.telephone, tmp.email,
                  &tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance) == 12)
    {
        if (strcmp(tmp.nom, nom) == 0 && !found)
        {
            fprintf(temp, "%s %s %d %d %d %s %s %s %d %s %s %s\n",
                    newData.nom, newData.prenom,
                    newData.jour, newData.mois, newData.annee,
                    newData.genre, newData.telephone, newData.email,
                    newData.code_postal, newData.ville, newData.image_path, newData.date_naissance);
            found = 1;
        }
        else
        {
            fprintf(temp, "%s %s %d %d %d %s %s %s %d %s %s %s\n",
                    tmp.nom, tmp.prenom,
                    tmp.jour, tmp.mois, tmp.annee,
                    tmp.genre, tmp.telephone, tmp.email,
                    tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance);
        }
    }
    fclose(f);
    fclose(temp);
    remove(filename);
    rename("temp.txt", filename);
    return found;
}

/* Delete member by name (first match) */
int delete_member(const char *filename, const char *nom)
{
    Member tmp;
    FILE *f = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    int found = 0;
    
    if (!f || !temp)
        return 0;
    
    while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                  tmp.nom, tmp.prenom,
                  &tmp.jour, &tmp.mois, &tmp.annee,
                  tmp.genre, tmp.telephone, tmp.email,
                  &tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance) == 12)
    {
        if (strcmp(tmp.nom, nom) == 0 && !found)
            found = 1; /* skip writing this one */
        else
            fprintf(temp, "%s %s %d %d %d %s %s %s %d %s %s %s\n",
                    tmp.nom, tmp.prenom,
                    tmp.jour, tmp.mois, tmp.annee,
                    tmp.genre, tmp.telephone, tmp.email,
                    tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance);
    }
    fclose(f);
    fclose(temp);
    remove(filename);
    rename("temp.txt", filename);
    return found;
}

/* Search member by name (first match) */
Member search_member(const char *filename, const char *nom)
{
    Member tmp;
    Member notFound;
    notFound.nom[0] = '\0';
    
    FILE *f = fopen(filename, "r");
    if (!f)
        return notFound;
    
    while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                  tmp.nom, tmp.prenom,
                  &tmp.jour, &tmp.mois, &tmp.annee,
                  tmp.genre, tmp.telephone, tmp.email,
                  &tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance) == 12)
    {
        if (strcmp(tmp.nom, nom) == 0)
        {
            fclose(f);
            return tmp;
        }
    }
    fclose(f);
    return notFound;
}

/* Load all entraineurs from file */
int load_all_entraineurs(Entraineur **entraineurs)
{
    FILE *f = fopen(ENTRAINEURS_FILE, "r");
    if (!f) {
        printf("DEBUG: Could not open entraineurs file: %s\n", ENTRAINEURS_FILE);
        return 0;
    }
    
    /* Count entraineurs first */
    int count = 0;
    Entraineur tmp;
    while (fscanf(f, "%d %49s %49s %10s %9s %29s %49s %49s",
                  &tmp.id, tmp.nom, tmp.prenom, tmp.date_naissance,
                  tmp.sexe, tmp.numero, tmp.adresse, tmp.specialite) == 8) {
        count++;
    }
    
    if (count == 0) {
        fclose(f);
        printf("DEBUG: No entraineurs found in file\n");
        return 0;
    }
    
    /* Allocate memory for entraineurs */
    *entraineurs = (Entraineur *)malloc(count * sizeof(Entraineur));
    if (*entraineurs == NULL) {
        fclose(f);
        printf("DEBUG: Memory allocation failed\n");
        return 0;
    }
    
    /* Read entraineurs again */
    rewind(f);
    int i = 0;
    while (fscanf(f, "%d %49s %49s %10s %9s %29s %49s %49s",
                  &(*entraineurs)[i].id, (*entraineurs)[i].nom, (*entraineurs)[i].prenom,
                  (*entraineurs)[i].date_naissance, (*entraineurs)[i].sexe,
                  (*entraineurs)[i].numero, (*entraineurs)[i].adresse,
                  (*entraineurs)[i].specialite) == 8) {
        i++;
    }
    
    fclose(f);
    printf("DEBUG: Loaded %d entraineurs from file\n", count);
    return count;
}

/* Verify if member exists by nom, prenom, and telephone */
int verify_member_exists(const char *nom, const char *prenom, const char *telephone)
{
    FILE *f = fopen(MEMBERS_FILE, "r");
    if (!f) {
        printf("DEBUG: Could not open members file for verification\n");
        return 0;
    }
    
    Member tmp;
    while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                  tmp.nom, tmp.prenom,
                  &tmp.jour, &tmp.mois, &tmp.annee,
                  tmp.genre, tmp.telephone, tmp.email,
                  &tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance) == 12)
    {
        if (strcmp(tmp.nom, nom) == 0 && 
            strcmp(tmp.prenom, prenom) == 0 && 
            strcmp(tmp.telephone, telephone) == 0) {
            fclose(f);
            printf("DEBUG: Member found: %s %s %s\n", nom, prenom, telephone);
            return 1;
        }
    }
    
    fclose(f);
    printf("DEBUG: Member not found: %s %s %s\n", nom, prenom, telephone);
    return 0;
}

/* Add reservation */
int add_reservation(const char *filename, Reservation r)
{
    FILE *f = fopen(filename, "a");
    if (f == NULL) {
        printf("DEBUG: Could not open reservations file for writing\n");
        return 0;
    }
    
    fprintf(f, "%s %s %s %d %s %s %s\n",
            r.member_nom, r.member_prenom, r.member_telephone,
            r.trainer_id, r.trainer_nom, r.trainer_prenom, r.trainer_specialite);
    
    fclose(f);
    printf("DEBUG: Reservation added: %s %s -> Trainer ID %d\n", 
           r.member_nom, r.member_prenom, r.trainer_id);
    return 1;
}

/* Check if member already has a reservation */
int check_member_has_reservation(const char *filename, const char *member_telephone)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("DEBUG: Could not open reservations file (might not exist yet)\n");
        return 0; /* File doesn't exist yet, so no reservations */
    }
    
    Reservation tmp;
    while (fscanf(f, "%49s %49s %29s %d %49s %49s %49s",
                  tmp.member_nom, tmp.member_prenom, tmp.member_telephone,
                  &tmp.trainer_id, tmp.trainer_nom, tmp.trainer_prenom, 
                  tmp.trainer_specialite) == 7)
    {
        if (strcmp(tmp.member_telephone, member_telephone) == 0) {
            fclose(f);
            printf("DEBUG: Member %s already has a reservation\n", member_telephone);
            return 1; /* Member already has a reservation */
        }
    }
    
    fclose(f);
    printf("DEBUG: Member %s has no reservation yet\n", member_telephone);
    return 0;
}

/* Check login credentials and return user type */
UserType check_login(const char *email, const char *password)
{
    FILE *f;
    char file_email[50];
    char file_password[50];
    
    printf("DEBUG check_login: Looking for email='%s', password='%s'\n", email, password);
    
    /* Check ADMIN first */
    printf("DEBUG: Checking ADMIN file: %s\n", ADMIN_FILE);
    f = fopen(ADMIN_FILE, "r");
    if (f != NULL) {
        while (fscanf(f, "%49s %49s", file_email, file_password) == 2) {
            printf("DEBUG: Read admin - email='%s', password='%s'\n", file_email, file_password);
            if (strcmp(file_email, email) == 0 && strcmp(file_password, password) == 0) {
                fclose(f);
                printf("DEBUG: ADMIN match found!\n");
                return USER_ADMIN;
            }
        }
        fclose(f);
    } else {
        printf("DEBUG: Could not open ADMIN file!\n");
    }
    
    /* Check TRAINERS */
    printf("DEBUG: Checking TRAINERS file: %s\n", TRAINERS_FILE);
    f = fopen(TRAINERS_FILE, "r");
    if (f != NULL) {
        while (fscanf(f, "%49s %49s", file_email, file_password) == 2) {
            printf("DEBUG: Read trainer - email='%s', password='%s'\n", file_email, file_password);
            if (strcmp(file_email, email) == 0 && strcmp(file_password, password) == 0) {
                fclose(f);
                printf("DEBUG: TRAINER match found!\n");
                return USER_TRAINER;
            }
        }
        fclose(f);
    } else {
        printf("DEBUG: Could not open TRAINERS file!\n");
    }
    
    /* Check MEMBERS - they use full member data */
    printf("DEBUG: Checking MEMBERS file: %s\n", MEMBERS_FILE);
    Member tmp;
    f = fopen(MEMBERS_FILE, "r");
    if (f != NULL) {
        while (fscanf(f, "%49s %49s %d %d %d %9s %29s %49s %d %49s %199s %10s",
                      tmp.nom, tmp.prenom,
                      &tmp.jour, &tmp.mois, &tmp.annee,
                      tmp.genre, tmp.telephone, tmp.email,
                      &tmp.code_postal, tmp.ville, tmp.image_path, tmp.date_naissance) == 12)
        {
            printf("DEBUG: Read member - email='%s', phone='%s'\n", tmp.email, tmp.telephone);
            /* For members, we'll use email as username and phone as password */
            if (strcmp(tmp.email, email) == 0 && strcmp(tmp.telephone, password) == 0) {
                fclose(f);
                printf("DEBUG: MEMBER match found!\n");
                return USER_MEMBER;
            }
        }
        fclose(f);
    } else {
        printf("DEBUG: Could not open MEMBERS file!\n");
    }
    
    printf("DEBUG: No match found - returning USER_NONE\n");
    return USER_NONE;
}
