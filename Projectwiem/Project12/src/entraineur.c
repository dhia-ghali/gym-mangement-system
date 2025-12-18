#include "entraineur.h"
#include <string.h>

int ajouter(const char *filename, entraineur e)
{
    printf("ajouter() called\n");

    FILE *f = fopen(filename, "a");
    if (f == NULL)
    {
        perror("fopen");
        return 0;
    }

    fprintf(f, "%d %s %s %s %s %s %s %s\n",
            e.id, e.nom, e.prenom, e.date_naissance,
            e.sexe, e.num_tel, e.email, e.specialite);

    fclose(f);
    return 1;
}

int modifier(int id, entraineur nouv)
{
    entraineur e;
    int tr = 0;
    FILE *f = fopen("entraineur.txt", "r");
    FILE *f2 = fopen("temp.txt", "w");

    if (f == NULL || f2 == NULL)
        return 0;

    int result;
    while ((result = fscanf(f, "%d %s %s %s %s %s %s %s",
                  &e.id, e.nom, e.prenom, e.date_naissance,
                  e.sexe, e.num_tel, e.email, e.specialite)) != EOF)
    {
        if (result == 8)
        {
            if (e.id == id)
            {
                fprintf(f2, "%d %s %s %s %s %s %s %s\n",
                        nouv.id, nouv.nom, nouv.prenom, nouv.date_naissance,
                        nouv.sexe, nouv.num_tel, nouv.email, nouv.specialite);
                tr = 1;
            }
            else
            {
                fprintf(f2, "%d %s %s %s %s %s %s %s\n",
                        e.id, e.nom, e.prenom, e.date_naissance,
                        e.sexe, e.num_tel, e.email, e.specialite);
            }
        }
        else
        {
            char c;
            while ((c = fgetc(f)) != '\n' && c != EOF);
        }
    }

    fclose(f);
    fclose(f2);
    remove("entraineur.txt");
    rename("temp.txt", "entraineur.txt");

    return tr;
}

int supprimer(int id)
{
    entraineur e;
    int tr = 0;
    FILE *f = fopen("entraineur.txt", "r");
    FILE *f2 = fopen("temp.txt", "w");

    if (f == NULL || f2 == NULL)
        return 0;

    int result;
    while ((result = fscanf(f, "%d %s %s %s %s %s %s %s",
                  &e.id, e.nom, e.prenom, e.date_naissance,
                  e.sexe, e.num_tel, e.email, e.specialite)) != EOF)
    {
        if (result == 8)
        {
            if (e.id == id)
            {
                tr = 1;
                continue;
            }
            else
            {
                fprintf(f2, "%d %s %s %s %s %s %s %s\n",
                        e.id, e.nom, e.prenom, e.date_naissance,
                        e.sexe, e.num_tel, e.email, e.specialite);
            }
        }
        else
        {
            char c;
            while ((c = fgetc(f)) != '\n' && c != EOF);
        }
    }

    fclose(f);
    fclose(f2);
    remove("entraineur.txt");
    rename("temp.txt", "entraineur.txt");
    return tr;
}

int afficher(int id)
{
    entraineur e = chercher(id);
    if (e.id == -1)
        return 0;

    return 1;
}

entraineur chercher(int id)
{
    entraineur e;
    FILE *f = fopen("entraineur.txt", "r");

    if (f == NULL)
    {
        e.id = -1;
        return e;
    }

    int result;
    while ((result = fscanf(f, "%d %s %s %s %s %s %s %s",
                  &e.id, e.nom, e.prenom, e.date_naissance,
                  e.sexe, e.num_tel, e.email, e.specialite)) != EOF)
    {
        if (result == 8)
        {
            if (e.id == id)
            {
                fclose(f);
                return e;
            }
        }
        else
        {
            char c;
            while ((c = fgetc(f)) != '\n' && c != EOF);
        }
    }

    fclose(f);
    e.id = -1;
    return e;
}


entraineur chercher_par_email(const char *email)
{
    entraineur e;
    FILE *f = fopen("entraineur.txt", "r");

    if (f == NULL)
    {
        e.id = -1;
        return e;
    }

    int result;
    while ((result = fscanf(f, "%d %s %s %s %s %s %s %s",
                            &e.id, e.nom, e.prenom, e.date_naissance,
                            e.sexe, e.num_tel, e.email, e.specialite)) != EOF)
    {
        if (result == 8)
        {
            if (strcmp(e.email, email) == 0)
            {
                fclose(f);
                return e;
            }
        }
        else
        {
            char c;
            while ((c = fgetc(f)) != '\n' && c != EOF);
        }
    }

    fclose(f);
    e.id = -1;
    return e;
}

int verifier_login_entraineur(const char *email, const char *password, int *id_entraineur_out)
{
    printf("DEBUG: verifier_login_entraineur called\n");
    printf("DEBUG: LOGIN_FILE path = '%s'\n", LOGIN_FILE);
    
    FILE *f = fopen(LOGIN_FILE, "r");
    if (!f) {
        printf("ERROR: Cannot open LOGIN_FILE: %s\n", LOGIN_FILE);
        perror("fopen");
        return 0;
    }
    
    printf("DEBUG: LOGIN_FILE opened successfully\n");

    char mail[100], pass[100];

    printf("DEBUG: Looking for email='%s', password='%s'\n", email, password);

    int line_num = 0;
    while (fscanf(f, "%99s %99s", mail, pass) == 2)
    {
        line_num++;
        printf("DEBUG: Line %d - Read from file: mail='%s', pass='%s'\n", line_num, mail, pass);
        
        printf("DEBUG: Comparing: '%s' vs '%s' (email)\n", mail, email);
        printf("DEBUG: Comparing: '%s' vs '%s' (password)\n", pass, password);
        
        if (strcmp(mail, email) == 0 && strcmp(pass, password) == 0)
        {
            printf("DEBUG: *** LOGIN SUCCESS! ***\n");
            fclose(f);

            /* Try to find trainer id from entraineur.txt */
            if (id_entraineur_out)
            {
                entraineur e = chercher_par_email(email);
                if (e.id != -1) {
                    *id_entraineur_out = e.id;
                    printf("DEBUG: Found trainer ID: %d\n", e.id);
                } else {
                    *id_entraineur_out = 0;
                    printf("DEBUG: Trainer not found in entraineur.txt, using ID=0\n");
                }
            }

            return 1; 
        }
    }

    printf("DEBUG: *** LOGIN FAILED - no match found after %d lines ***\n", line_num);
    fclose(f);
    return 0;
}


int trier_cours_par_nom(void)
{
    cours tab[200];
    int n = 0;
    FILE *f;

    f = fopen("cours.txt", "r");
    if (f == NULL)
        return 0;

    while (n < 200 && fscanf(f, "%d %49s", &tab[n].id_cours, tab[n].nom_cours) == 2)
    {
        n++;
    }
    fclose(f);

    if (n <= 1)
        return 1;


    int i, j;
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (strcmp(tab[i].nom_cours, tab[j].nom_cours) > 0)
            {
                cours tmp = tab[i];
                tab[i] = tab[j];
                tab[j] = tmp;
            }
        }
    }

    f = fopen("cours.txt", "w");
    if (f == NULL)
        return 0;

    for (i = 0; i < n; i++)
    {
        fprintf(f, "%d %s\n", tab[i].id_cours, tab[i].nom_cours);
    }

    fclose(f);
    return 1;
}

int inscrire_cours(int id_entraineur, int id_cours)
{
    FILE *f = fopen(INSCRIPTION_FILE, "a");
    if (!f) return 0;

    fprintf(f, "%d %d\n", id_entraineur, id_cours);
    fclose(f);
    return 1;
}
