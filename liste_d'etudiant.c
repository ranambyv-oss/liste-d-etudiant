#include <stdio.h>
#include <string.h>

struct Date {
    int jour;
    int mois;
    int annee;
};

struct Etudiant {
    char nom[100];      
    char prenom[100];   
    char adresse[100];  
    char niveau[20];    
    struct Date naissance; 
};

void enregistrerEtudiants(struct Etudiant T[], int n);
void trierEtudiants(struct Etudiant T[], int n);
void afficherParNiveau(struct Etudiant T[], int n);
void rechercherEtudiant(struct Etudiant T[], int n);
void modifierEtudiant(struct Etudiant T[], int n);

int main() {
    int n, choix_menu;

    printf("Entrez le nombre d'etudiants a enregistrer : ");
    scanf("%d", &n);

    struct Etudiant T[n];

    enregistrerEtudiants(T, n);

    do {
        printf("              MENU PRINCIPAL                 \n");
        printf("1. Trier et Afficher les etudiants\n");
        printf("2. Rechercher un etudiant par son Nom\n");
        printf("3. Modifier les informations d'un etudiant\n");
        printf("4. Quitter le programme\n");
        printf("Votre choix (1-4) : ");
        scanf("%d", &choix_menu);

        switch(choix_menu) {
            case 1:
                trierEtudiants(T, n);
                afficherParNiveau(T, n);
                break;
            case 2:
                rechercherEtudiant(T, n);
                break;
            case 3:
                modifierEtudiant(T, n);
                break;
            case 4:
                printf("\nFin du programme. Au revoir !\n");
                break;
            default:
                printf("\nChoix invalide ! Recommencez.\n");
        }
    } while(choix_menu != 4);

    return 0;
}

void enregistrerEtudiants(struct Etudiant T[], int n) {
    printf("\nENREGISTREMENT DES ETUDIANTS \n");
    for(int i = 0; i < n; i++) {
        printf("\nEtudiant %d :\n", i + 1);
        
        printf("Nom : ");
        scanf(" %s", T[i].nom); 

        printf("Prenom : ");
        scanf(" %s", T[i].prenom);

        printf("Date de naissance (jj mm aaaa) : ");
        scanf("%d %d %d", &T[i].naissance.jour, &T[i].naissance.mois, &T[i].naissance.annee);

        printf("Adresse : ");
        scanf(" %s", T[i].adresse);

        printf("Niveau (L1, L2, L3, M1, M2) : ");
        scanf(" %s", T[i].niveau);
    }
}

void trierEtudiants(struct Etudiant T[], int n) {
    int choix_tri;
    printf("\nCOMMENT VOULEZ-VOUS TRIER LA LISTE ? \n");
    printf("1. Par Nom (Ordre alphabetique)\n");
    printf("2. Par Adresse (Ordre alphabetique)\n");
    printf("3. Par Date de naissance (Du plus age au plus jeune)\n");
    printf("Votre choix (1, 2 ou 3) : ");
    scanf("%d", &choix_tri);

    struct Etudiant temporaire; 
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            int echanger = 0; 

            if (choix_tri == 1) {
                int k = 0;
                while(T[i].nom[k] != '\0' && T[j].nom[k] != '\0' && T[i].nom[k] == T[j].nom[k]) {
                    k++;
                }
                if(T[i].nom[k] > T[j].nom[k]) echanger = 1;
            } 
            else if (choix_tri == 2) {
                int k = 0;
                while(T[i].adresse[k] != '\0' && T[j].adresse[k] != '\0' && T[i].adresse[k] == T[j].adresse[k]) {
                    k++;
                }
                if(T[i].adresse[k] > T[j].adresse[k]) echanger = 1;
            } 
            else if (choix_tri == 3) {
                if (T[i].naissance.annee > T[j].naissance.annee) {
                    echanger = 1;
                } else if (T[i].naissance.annee == T[j].naissance.annee) {
                    if (T[i].naissance.mois > T[j].naissance.mois) {
                        echanger = 1;
                    } else if (T[i].naissance.mois == T[j].naissance.mois) {
                        if (T[i].naissance.jour > T[j].naissance.jour) {
                            echanger = 1;
                        }
                    }
                }
            }

            if (echanger) {
                temporaire = T[i];
                T[i] = T[j];
                T[j] = temporaire;
            }
        }
    }
}

void afficherParNiveau(struct Etudiant T[], int n) {
    char categories[5][5] = {"L1", "L2", "L3", "M1", "M2"};

  
    printf("        LISTE DES ETUDIANTS PAR NIVEAU       \n");

    for(int s = 0; s < 5; s++) {
        printf("\n[ NIVEAU : %s ]\n", categories[s]);
        int existe = 0;

        for(int i = 0; i < n; i++) {
            if(strcasecmp(T[i].niveau, categories[s]) == 0) {
                printf("   -> Nom: %s | Prenom: %s | Date de Naiss: %02d/%02d/%d | Adresse: %s\n", 
                       T[i].nom, T[i].prenom, T[i].naissance.jour, T[i].naissance.mois, T[i].naissance.annee, T[i].adresse);
                existe = 1;
            }
        }
        if(!existe) printf("   (Aucun etudiant en %s)\n", categories[s]);
    }
}

void rechercherEtudiant(struct Etudiant T[], int n) {
    char nom_recherche[100];
    int trouve = 0;

    printf("\n--- RECHERCHE D'UN ETUDIANT ---\n");
    printf("Entrez le Nom de l'etudiant a chercher : ");
    scanf(" %s", nom_recherche);

    for(int i = 0; i < n; i++) {
        int k = 0;
        while(T[i].nom[k] != '\0' && nom_recherche[k] != '\0' && T[i].nom[k] == nom_recherche[k]) {
            k++;
        }
        if(T[i].nom[k] == '\0' && nom_recherche[k] == '\0') {
            printf("\nEtudiant trouve !\n");
            printf("-> Niveau: %s | Nom: %s | Prenom: %s | Date de Naiss: %02d/%02d/%d | Adresse: %s\n", 
                   T[i].niveau, T[i].nom, T[i].prenom, T[i].naissance.jour, T[i].naissance.mois, T[i].naissance.annee, T[i].adresse);
            trouve = 1;
            break; 
        }
    }

    if(!trouve) {
        printf("\nDesole, aucun etudiant ne porte le nom '%s'.\n", nom_recherche);
    }
}

void modifierEtudiant(struct Etudiant T[], int n) {
    char nom_modification[100];
    int trouve = 0;

    printf("\n MODIFICATION D'UN ETUDIANT \n");
    printf("Entrez le Nom de l'etudiant a modifier : ");
    scanf(" %s", nom_modification);

    for(int i = 0; i < n; i++) {
        int k = 0;
        while(T[i].nom[k] != '\0' && nom_modification[k] != '\0' && T[i].nom[k] == nom_modification[k]) {
            k++;
        }
        
        if(T[i].nom[k] == '\0' && nom_modification[k] == '\0') {
            trouve = 1;
            printf("\nEtudiant trouve ! Entrez les nouvelles informations :\n");
            
            printf("Nouveau Nom : ");
            scanf(" %s", T[i].nom);

            printf("Nouveau Prenom : ");
            scanf(" %s", T[i].prenom);

            printf("Nouvelle Date de naissance (jj mm aaaa) : ");
            scanf("%d %d %d", &T[i].naissance.jour, &T[i].naissance.mois, &T[i].naissance.annee);

            printf("Nouvelle Adresse : ");
            scanf(" %s", T[i].adresse);

            printf("Nouveau Niveau : ");
            scanf(" %s", T[i].niveau);

            printf("\nModification effectuee avec succes !\n");
            break;
        }
    }

    if(!trouve) {
        printf("\nModification impossible : aucun etudiant trouve au nom de '%s'.\n", nom_modification);
    }
}
