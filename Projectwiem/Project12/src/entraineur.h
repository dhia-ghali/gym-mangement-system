#ifndef ENTRAINEUR_H_INCLUDED
#define ENTRAINEUR_H_INCLUDED

#define ENTRAINEUR_FILE "/home/ddg/Desktop/integ1/Projectwiem/Project12/src/entraineur.txt"
#define COURS_FILE "/home/ddg/Desktop/integ1/Projectwiem/Project12/src/cours.txt"
#define LOGIN_FILE "/home/ddg/Desktop/integ1/Projectwiem/Project12/src/file.txt"
#define INSCRIPTION_FILE "/home/ddg/Desktop/integ1/Projectwiem/Project12/src/inscription.txt"

#include <stdio.h>
#include <gtk/gtk.h>

typedef struct
{
    int  id;
    char nom[50];
    char prenom[50];
    char date_naissance[20];
    char sexe[10];
    char num_tel[20];
    char email[50];
    char specialite[50];
} entraineur;

typedef struct
{
    int  id_cours;
    char nom_cours[50];
} cours;


typedef struct
{
    char email[50];
    char password[50];
} login_entraineur;

/* Auth + helper */
entraineur chercher_par_email(const char *email);
int verifier_login_entraineur(const char *email, const char *password, int *id_entraineur_out);

/* Fonctions de gestion fichier (ton code d’origine) */
int ajouter(const char *filename, entraineur e);
int modifier(int, entraineur);
int supprimer(int);
entraineur chercher(int);
int afficher(int);
int inscrire_cours(int id_entraineur, int id_cours);

/* cette fct trie le fichier cours.txt par ordre alpha (retourne 1 si cbon, 0 si erreur) */
int trier_cours_par_nom(void);


#endif
