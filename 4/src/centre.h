



#ifndef CENTRE_H_INCLUDED
#define CENTRE_H_INCLUDED
#include <stdio.h>

typedef struct
{
    int id;
    char nom[50];
    char ville[50];
    int capacite;
} centre;

typedef struct {

char nom[50];

char prenom[50];

int centreID;

char type[50];

char sexe[10];

} entraineur;

int ajouter(centre c);
int modifier(int id,centre nouv);
int supprimer(int id);
centre chercher(int id);
int inscrireEntraineur(entraineur e);

#endif 
