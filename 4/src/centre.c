#include "centre.h"

#include <string.h>

int ajouter(centre c)

{

    FILE *f = fopen("test.txt", "a");

    if (f == NULL)

    	return 0;

     fprintf(f, "%d %s %s %d\n", c.id, c.nom, c.ville, c.capacite);

     fclose(f);

     return 1;

    

}

int modifier(int id, centre nouv)

{

    centre c;

    int tr = 0;

    FILE *f = fopen("test.txt", "r");

    FILE *f2 = fopen("temp.txt", "w");

    if (f == NULL && f2 == NULL)
	return 0;


    while (fscanf(f, "%d %s %s %d\n", &c.id, c.nom, c.ville, &c.capacite) != EOF)

    {

            if (c.id == id)

            {

                fprintf(f2, "%d %s %s %d\n", nouv.id, nouv.nom, nouv.ville, nouv.capacite);

                tr = 1;

            }

            else
            {

                fprintf(f2, "%d %s %s %d\n", c.id, c.nom, c.ville, c.capacite);
             }

        }

        fclose(f);

        fclose(f2);

        remove("test.txt");

        rename("temp.txt", "test.txt");

    

    return tr;

}

int supprimer(int id)

{

    centre c;

    int tr = 0;

    FILE *f = fopen("test.txt", "r");

    FILE *f2 = fopen("temp.txt", "w");

    if (f == NULL && f2 == NULL)
	return 0;

  

    while (fscanf(f, "%d %s %s %d\n", &c.id, c.nom, c.ville, &c.capacite) ==4)

      {

          if (c.id == id)

              tr =1;
          else

              fprintf(f2, "%d %s %s %d\n", c.id, c.nom, c.ville, c.capacite);

      }

        fclose(f);

        fclose(f2);

        remove("test.txt");

        rename("temp.txt","test.txt" );

    

        return tr;

}

 

centre chercher(int id)

{

    centre c;

    int tr = 0;

    FILE *f = fopen("test.txt", "r");

    if (f == NULL)

    {
	c.id= -1;
	return c;
    }

     while (fscanf(f, "%d %s %s %d\n", &c.id, c.nom, c.ville, &c.capacite) == 4 && tr == 0)

       {

           if (c.id == id)

               tr = 1;

       }

       fclose(f);
       if (tr==0)
	  c.id=-1;
       return c;
}
int inscrireEntraineur(entraineur e)
{
    // Vérifier que le centre existe
    centre c = chercher(e.centreID);
    if (c.id == -1) return 0;

    FILE *f = fopen("test.txt", "a");
    if (f == NULL) return 0;

    fprintf(f, "E %s %s %d %s %s\n", e.nom, e.prenom, e.centreID, e.type, e.sexe);
    fclose(f);
    return 1;
}


