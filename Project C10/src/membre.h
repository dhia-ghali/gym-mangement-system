#ifndef GESTION_MEMBRE_H
#define GESTION_MEMBRE_H
#define MEMBERS_FILE "/home/ddg/Desktop/integ1/Project C10/src/members.txt"
#define TRAINERS_FILE "/home/ddg/Desktop/integ1/Project C10/src/trainers.txt"
#define ADMIN_FILE "/home/ddg/Desktop/integ1/Project C10/src/admin.txt"
#define ENTRAINEURS_FILE "/home/ddg/Desktop/integ1/Project C10/src/entraineurs.txt"
#define RESERVATIONS_FILE "/home/ddg/Desktop/integ1/Project C10/src/reservations.txt"
#define PHOTOS_DIR "/home/ddg/Desktop/integ1/Project C10/src/photos/"

typedef struct
{
    char nom[50];
    char prenom[50];
    int jour;
    int mois;
    int annee;
    char genre[10];
    char telephone[30];
    char email[50];
    int code_postal;
    char ville[50];
    char image_path[200];
    char date_naissance[11];
} Member;

/* Entraineur structure */
typedef struct
{
    int id;
    char nom[50];
    char prenom[50];
    char date_naissance[11];
    char sexe[10];
    char numero[30];
    char adresse[50];
    char specialite[50];
} Entraineur;

/* Reservation structure */
typedef struct
{
    char member_nom[50];
    char member_prenom[50];
    char member_telephone[30];
    int trainer_id;
    char trainer_nom[50];
    char trainer_prenom[50];
    char trainer_specialite[50];
} Reservation;

/* New: User types */
typedef enum {
    USER_NONE = 0,
    USER_ADMIN,
    USER_TRAINER,
    USER_MEMBER
} UserType;

/* Prototypes */
int add_member(const char *filename, Member m);
int modify_member(const char *filename, const char *nom, Member newData);
int delete_member(const char *filename, const char *nom);
Member search_member(const char *filename, const char *nom);

/* Entraineur functions */
int load_all_entraineurs(Entraineur **entraineurs);
int verify_member_exists(const char *nom, const char *prenom, const char *telephone);

/* Reservation functions */
int add_reservation(const char *filename, Reservation r);
int check_member_has_reservation(const char *filename, const char *member_telephone);

/* New: Login function */
UserType check_login(const char *email, const char *password);

#endif
