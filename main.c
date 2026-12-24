#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
void afficherTableau(char tableau[3][3], int scoreX, int scoreO, int matchsNuls)  {

    // Effacer l'ancien affichage
    printf("\033[2J\033[H");
    fflush(stdout);
    // Titre

    printf("     \033[96mSCORES\033[0m  ");
    printf("     \033[96mX : %d\033[0m  ", scoreX);
    printf("     \033[95mO : %d\033[0m  ", scoreO);
    printf("     Nuls : %d\n\n", matchsNuls);
    // Coordonnees horizontales12

    printf("            X=1     X=2     X=3\n");
    printf("         +-------+-------+-------+\n");

    for (int i = 0; i < 3; i++) {

        printf("Y=%d     |", i + 1);

        for (int j = 0; j < 3; j++) {

            if (tableau[i][j] == 'X') {
                printf(" \033[96m  X  \033[0m |");
            }
            else if (tableau[i][j] == 'O') {
                printf(" \033[95m  O  \033[0m |");
            }
            else {
                printf(" \033[90m  .  \033[0m |");
            }
        }

        printf("\n");
        printf("        +-------+-------+-------+\n");
    }

    printf("\n");
}

void initialiserTableau(char tableau[3][3]) {
    for (int i=0;i<3;i++) {
        for (int j=0;j<3;j++) {
            tableau[i][j]='-';
        }
    }
}
int lireEntier(int *nombre) {
    char texte[100];

    if (fgets(texte, sizeof(texte), stdin) == NULL) {
        return 0;
    }

    char *fin;
    long valeur = strtol(texte, &fin, 10);
    while (*fin == ' ' || *fin == '\t') {
        fin++;
    }

    if (fin == texte || (*fin != '\n' && *fin != '\0')) {
        return 0;

    }

    *nombre = (int)valeur;
    return 1;
}

void jouerCoup(char tableau[3][3], char symbole, char nom[]) {
    int ligne, colonne;
    int valide = 0;

    printf("     C'est au tour de %s (%c) !\n", nom, symbole);

    while (valide == 0) {

        printf("    Entrer X (colonne 1 a 3) : ");
        if (lireEntier(&colonne) == 0) {
            printf("   Saisie invalide ! Entrez un nombre entier.\n");
            continue;
        }

        printf("     Entrer Y (ligne 1 a 3) : ");
        if (lireEntier(&ligne) == 0) {
            printf("   Saisie invalide ! Entrez un nombre entier.\n");
            continue;
        }

        if (ligne >= 1 && ligne <= 3 && colonne >= 1 && colonne <= 3) {

            if (tableau[ligne-1][colonne-1] == '-') {
                valide = 1;
                tableau[ligne-1][colonne-1] = symbole;
            } else {
                printf("   La case est deja occupee !!\n");
            }

        } else {
            printf("   Coordonnees invalides ! Choisissez entre 1 et 3.\n");
        }
    }
}


int verifierVictoire(char tableau[3][3],char symbole) {

    int comp=0;
    for (int i=0;i<3;i++) {
        if (tableau[i][0]==symbole && tableau[i][1]== symbole && tableau[i][2]== symbole ) {
            return 1;
        }

        }


    for (int j=0;j<3;j++) {
        if (tableau[0][j]==symbole && tableau[1][j]== symbole && tableau[2][j]==symbole) {
            return 1;
        }
    }

    for(int i=0;i<3;i++) {
        if (tableau[i][i]==symbole) {
            comp++;

        }
    }
    if (comp==3) {
        return 1;
    }
comp=0;
    for (int i=0;i<3;i++) {

        if (tableau[i][2-i]==symbole) {
            comp++;
        }
    }
if (comp==3) {
    return 1;
}
return 0;
}
int plateauPlein(char tableau[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tableau[i][j] == '-') {
                return 0;
            }
        }
    }
    return 1;
}
int minimax(char tableau[3][3], char ordinateur, char humain, int profondeur);

int minimaxHumain(char tableau[3][3], char ordinateur, char humain, int profondeur);
int minimax(char tableau[3][3], char ordinateur, char humain,int profondeur) {

    if (verifierVictoire(tableau, ordinateur) == 1) return 10-profondeur;
    if (verifierVictoire(tableau, humain) == 1) return profondeur -10;
    if (plateauPlein(tableau) == 1) return 0;

    int meilleurScore = -1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (tableau[i][j] == '-') {

                tableau[i][j] = ordinateur;

                int score = minimaxHumain(tableau, ordinateur, humain,profondeur+1);

                if (score > meilleurScore) {
                    meilleurScore = score;
                }

                tableau[i][j] = '-';
            }
        }
    }

    return meilleurScore;
}
int minimaxHumain(char tableau[3][3], char ordinateur, char humain,int profondeur) {
    if (verifierVictoire(tableau, ordinateur) == 1) return 10-profondeur;
    if (verifierVictoire(tableau, humain) == 1) return profondeur-10;
    if (plateauPlein(tableau) == 1) return 0;

    int meilleurScore = 1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (tableau[i][j] == '-') {

                tableau[i][j] = humain;

                int score = minimax(tableau, ordinateur, humain,profondeur+1);

                if (score < meilleurScore) {
                    meilleurScore = score;
                }

                tableau[i][j] = '-';
            }
        }
    }

    return meilleurScore;
}




void jouerCoupOrdinateur(char tableau[3][3], char symbole, char symboleHumain) {

    int ligne, colonne;
    int meilleurScore = -1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (tableau[i][j] == '-') {

                tableau[i][j] = symbole;


                int score = minimaxHumain(tableau, symbole, symboleHumain, 1);



                tableau[i][j] = '-';

                if (score > meilleurScore) {
                    meilleurScore = score;
                    ligne = i;
                    colonne = j;
                }
            }
        }
    }

    tableau[ligne][colonne] = symbole;

    printf("     L'ordinateur joue en ligne %d, colonne %d !\n",
           ligne + 1, colonne + 1);
}

void afficherBienvenue() {

    char titre[] = "WORLF";

    printf("\033[96m");
    printf("     ========================================\n");
    printf("             ");

    for (int i = 0; titre[i] != '\0'; i++) {
        printf("%c ",       titre[i]);
        fflush(stdout);
        Sleep(180);
    }

    printf("\n");
    printf("     ========================================\n");

    printf("\033[95m");
    printf("       BIENVENUE DANS NOTRE MORPION !\n");
    printf("\033[0m\n");

    Sleep(400);
}


int main(void) {
    srand(time(NULL));
    int choix;
    char tableau[3][3];
    int gagne = 0;
    int rejouer;

    int scoreX = 0;
    int scoreO = 0;
    int matchsNuls = 0;
    int choixSymbole;
    char nom1[50];
    char nom2[50];
    char symbole1;
    char symbole2;
    char joueur;

    afficherBienvenue();
    do {


        printf("       Contre qui voulez vous jouer ??\n");
        printf("       [1] Joueur contre joueur 1 vs 1\n");
        printf("       [2] Jouer contre l'ordinateur \n");
        printf("       [3]Ou vous etes justes visiteur !!! Quitter\n ");

        printf("      Votre choix:    \n");

        if (lireEntier(&choix) == 0) {
            printf("   Saisie invalide ! Entrez 1, 2 ou 3.\n");
            choix = 0;
            continue;
        }

        switch (choix) {
            case 1:
                printf("      Jouer contre  un autre joueur \n");

                do {
                    printf("Entrer votre prenom : ");
                    fgets(nom1, sizeof(nom1), stdin);
                    nom1[strcspn(nom1, "\n")] = '\0';

                    if (strlen(nom1) == 0) {
                        printf("Le prenom ne peut pas etre vide !\n");
                    }
                } while (strlen(nom1) == 0);

                do {
                    printf("Entrer aussi votre prenom : ");
                    fgets(nom2, sizeof(nom2), stdin);
                    nom2[strcspn(nom2, "\n")] = '\0';

                    if (strlen(nom2) == 0) {
                        printf("Le prenom ne peut pas etre vide !\n");
                    }
                } while (strlen(nom2) == 0);

                printf("     Bienvenue %s et %s \n ",nom1,nom2);
                printf("    Quelle symbole voulez vous ???\n");
                printf(" 1- X ou 2-0 ??\n");
                do {

                    if (lireEntier(&choixSymbole) == 0) {
                        choixSymbole = 0;
                    }

                    if (choixSymbole != 1 && choixSymbole != 2) {
                        printf("     Choix invalide ! Choisissez 1 ou 2.\n");
                    }

                } while (choixSymbole != 1 && choixSymbole != 2);

                if (choixSymbole == 1) {
                    symbole1 = 'X';
                    symbole2 = 'O';
                } else {
                    symbole1 = 'O';
                    symbole2 = 'X';
                }
                do {

                    if (rand() % 2 == 0) {
                        joueur = symbole1;
                    } else {
                        joueur = symbole2;
                    }
                    if ( joueur == symbole1) {
                        printf("     Le hasard a choisit %s pour commencer avec son signe %c\n",nom1,joueur);
                    }
                    else {
                        printf("      Le hasard a choisit %s pour commencer avec son signe %c\n",nom2,joueur);
                    }
                gagne=0;
                initialiserTableau(tableau);
                    afficherTableau(tableau, scoreX, scoreO, matchsNuls);

                for (int tour = 0; tour < 9; tour++) {
if (joueur==symbole1) {
    jouerCoup(tableau, joueur, nom1);

} else  jouerCoup(tableau, joueur, nom2);



                    afficherTableau(tableau, scoreX, scoreO, matchsNuls);
                    if (verifierVictoire(tableau, joueur)==1) {
                        gagne = 1;

                        printf("\033[92m");
                        printf("\n========================================\n");

                        if (joueur == symbole1) {
                            printf("       FELICITATIONS %s !\n", nom1);
                        } else {
                            printf("       FELICITATIONS %s !\n", nom2);
                        }

                        printf("          VOUS AVEZ GAGNE !\n");
                        printf("========================================\n");
                        printf("\033[0m");

                        break;
                    }


                    if (joueur==symbole1) {
                        joueur=symbole2;
                    } else {
                        joueur=symbole1;
                    }
                }
                    if (gagne == 1) {
                        if (joueur == 'X') {
                            scoreX++;
                        } else {
                            scoreO++;
                        }
                    } else {
                        matchsNuls++;
                    }
                    afficherTableau(tableau, scoreX, scoreO, matchsNuls);
                if (gagne==0) {
                    printf("\033[93m");
                    printf("\n       MATCH NUL ! BIEN JOUE !\n");
                    printf("\033[0m");
                }
                    do {
                        printf("     Fin de cette partie !\n");
                        printf("     Voulez-vous faire une nouvelle partie ?\n");
                        printf("      1 - Oui, nouvelle partie\n");
                        printf("      2 - Retour au menu\n");

                        if (lireEntier(&rejouer) == 0) {
                            rejouer = 0;
                        }

                        if (rejouer != 1 && rejouer != 2) {
                            printf("    Choix invalide ! Veuillez choisir 1 ou 2.\n");
                        }

                    } while (rejouer != 1 && rejouer != 2);

                } while (rejouer == 1);


                break;
            case 2:
                int rejouerSolo;
                do {
                printf("         Jouer contre l'ordinateur \n");

                    do {
                        printf("         Entrer votre prenom : ");
                        fgets(nom1, sizeof(nom1), stdin);
                        nom1[strcspn(nom1, "\n")] = '\0';

                        if (strlen(nom1) == 0) {
                            printf("Le prenom ne peut pas etre vide !\n");
                        }
                    } while (strlen(nom1) == 0);
                strcpy(nom2, "Ordinateur");
                symbole1 = 'X';
                symbole2 = 'O';
                printf("          Bienvenue %s !\n", nom1);
                printf("          Vous jouerez avec %c et l'ordinateur avec %c.\n", symbole1, symbole2);
                if (rand() % 2 == 0) {
                    joueur = symbole1;
                    printf("       Le hasard veut que %s commence avec %c\n",nom1,symbole1);
                } else {
                    joueur = symbole2;
                    printf("       Le hasard veut que %s commence avec %c\n",nom2,symbole2);
                }
                gagne = 0;
                initialiserTableau(tableau);
                afficherTableau(tableau, scoreX, scoreO, matchsNuls);
                for (int tour=0;tour<9;tour++) {
                    if (joueur == symbole1) {
                        jouerCoup(tableau,joueur,nom1);
                    } else {
                        jouerCoupOrdinateur(tableau, joueur, symbole1);
                    }
                    afficherTableau(tableau, scoreX, scoreO, matchsNuls);

                        if (verifierVictoire(tableau, joueur)==1) {
                            gagne = 1;

                            printf("\033[92m");
                            printf("\n========================================\n");

                            if (joueur == symbole1) {
                                printf("       FELICITATIONS %s !\n", nom1);
                            } else {
                                printf("       FELICITATIONS %s !\n", nom2);
                            }

                            printf("          VOUS AVEZ GAGNE !\n");
                            printf("========================================\n");
                            printf("\033[0m");

                            break;
                        }
                    if (joueur == symbole1) {
                        joueur = symbole2;
                    } else {
                        joueur = symbole1;
                    }
                    }
                    if (gagne == 1) {
                        if (joueur == 'X') {
                            scoreX++;
                        } else {
                            scoreO++;
                        }
                    } else {
                        matchsNuls++;
                    }
                    afficherTableau(tableau, scoreX, scoreO, matchsNuls);
                if (gagne==0) {
                    printf("\033[93m");
                    printf("\n       MATCH NUL ! BIEN JOUE !\n");
                    printf("\033[0m");
                }



                do {
                    printf("      Fin de cette partie !\n");
                    printf("      Voulez-vous faire une nouvelle partie ?\n");
                    printf("       1 - Oui, nouvelle partie\n");
                    printf("       2 - Retour au menu\n");

                    if (lireEntier(&rejouerSolo) == 0) {
                        rejouerSolo = 0;
                    }

                    if (rejouerSolo != 1 && rejouerSolo != 2) {
                        printf("    Choix invalide !\n");
                    }

                } while (rejouerSolo != 1 && rejouerSolo != 2);

                } while (rejouerSolo == 1);

                break;



            case 3:
                printf("      Merci pour la visite et bonne journee \n");
                break;
            default:
                printf("     2-Choix invalide!! \n");
                break;
        }


    } while (choix!=3);






    return 0;
}