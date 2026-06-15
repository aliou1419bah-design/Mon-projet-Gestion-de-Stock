#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#include<ctype.h>
#include<locale.h>
#include<time.h>
typedef struct {
    int jour, mois, annee;
} Date;

typedef struct {
    char code[9];
    char designation[51];
    unsigned int quantite;
    float prix;
    unsigned int seuil_securite;
    Date peremption;
} Produit;

// Variables globales pour le stock
Produit stock[5000];
int nbProduits = 0;
int saisie_valide;
int afficher_erreur;
void gotoxy(int x, int y) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {x, y};
    SetConsoleCursorPosition(hConsole, pos);
}
void PRESENTATION() {
    system("cls");
    SetConsoleOutputCP(CP_UTF8); // Configuration de la console pour l'encodage UTF-8

    // 1. AFFICHAGE STATIQUE DU CADRE DE L'ECRAN D'ACCUEIL
    // Ligne superieure du cadre (double ligne)
    gotoxy(20, 5); printf("╔════════════════════════════════════════════════════════════════════════════════╗");
    
    // Lignes laterales du cadre (hauteur de la zone de texte)
    for (int ligne = 6; ligne <= 13; ligne++) {
        gotoxy(20, ligne);  printf("║");
        gotoxy(100, ligne); printf("║");
    }
    
    // Ligne inferieure du cadre
    gotoxy(20, 14); printf("╚════════════════════════════════════════════════════════════════════════════════╝");


    // 2. ALLOCATION DYNAMIQUE ET STOCKAGE DES TEXTES DESCRIPTIFS
    size_t s = 6;
    char (*texte)[300] = malloc(s * sizeof(*texte));
    
    strcpy(texte[0], "PRESENTATION DU PROJET 7");
    strcpy(texte[1], "Ce projet sert à creer une application de suivi des produits.");
    strcpy(texte[2], "L'objectif principal est d'enregistrer, consulter, modifier");
    strcpy(texte[3], "et organiser les articles du stock en temps reel.");
    strcpy(texte[4], "L'application permet d'eviter les ruptures et de controler");
    strcpy(texte[5], "les quantites ainsi que les informations de chaque produit.");

    // 3. AFFICHAGE PROGRESSIF DU TEXTE (EFFET MACHINE A ECRIRE)
    for (size_t f = 0; f < s; f++) {
        int departX, departY;

        // Gestion specifique des coordonnes pour le titre (centrage)
        if (f == 0) {
            departX = 48; 
            departY = 7;  
        } 
        // Gestion des coordonnees pour le bloc de description (alignement a gauche)
        else {
            departX = 24; 
            departY = 8 + f; 
        }

        // Parcours et affichage caractere par caractere avec delai de rafraichissement
        for (size_t i = 0; texte[f][i] != '\0'; i++) {
            gotoxy(departX + i, departY); 
            printf("%c", texte[f][i]);
            Sleep(10);
        }
    }

    // Suspension de l'execution avant le retour au menu principal
    gotoxy(20, 17); 
    system("pause");
    
    // Liberation de la memoire allouee dynamiquement
    free(texte);
}

void saisieSecurisee(char *destination, int taille_max, int x, int y, int est_masque, int uniquement_chiffres) {
    int index = 0;
    int ch; // Changé en int pour une meilleure gestion des touches sous Windows
    int mode_cache = est_masque; 

    // Nettoyage préalable de la zone de saisie à l'écran
    gotoxy(x, y);
    for(int i = 0; i < taille_max; i++) {
        printf(" ");
    }
    gotoxy(x, y);

    // Bouclier anti-touches fantômes : on vide le tampon avant de lire
    while (kbhit()) {
        getch(); 
    }

    while (1) {
        ch = getch(); // Intercepte la touche en temps réel

        // 1. Gestion de la touche Entrée (Validation)
        if (ch == 13) {
            if (index > 0) {
                break; // On valide uniquement si le champ n'est pas vide
            } else {
                continue; // Interdit de valider à vide
            }
        }

        // 2. TOUCHE MAGIQUE : TABULATION (Changer la visibilité)
        else if (ch == 9) {
            if (est_masque == 1) { 
                if (mode_cache == 1) mode_cache = 0;
                else mode_cache = 1;

                gotoxy(x, y);
                for(int i = 0; i < taille_max; i++) printf(" ");

                gotoxy(x, y);
                for(int i = 0; i < index; i++) {
                    if (mode_cache == 1) printf("*");
                    else printf("%c", destination[i]);
                }
            }
        }

        // 3. Gestion de la touche Retour arrière (Effacer)
        else if (ch == 8) {
            if (index > 0) {
                index--;
                printf("\b \b"); // Efface le caractère à l'écran

                // --- SÉCURITÉ SPÉCIALE POUR LA DATE ---
                if (uniquement_chiffres == 3) {
                    if (index == 2 || index == 5) {
                        index--; 
                        printf("\b \b");
                    }
                }
            }
        }

        // 4. Gestion des caractères normaux
        else if (ch >= 32 && ch <= 126) {
            
            // FILTRE 1 : Interdire l'espace au tout début du champ
            if (ch == 32 && index == 0) {
                continue;
            }

            // FILTRE 2 : Mode numérique strict
            if (uniquement_chiffres == 1) {
                if (ch == '.') {
                    if (index == 0 || strchr(destination, '.') != NULL) continue; 
                } 
                else if (isdigit((unsigned char)ch)) {
                    if (ch == '0' && index == 0) continue;
                }
                else { continue; }
            }
            
            // FILTRE 3 : Mode Code Produit
            else if (uniquement_chiffres == 2) {
                if (index == 0 && !isalnum((unsigned char)ch)) continue;
            }

            // FILTRE 4 : MODE DATE STRICT
            else if (uniquement_chiffres == 3) {
                if (!isdigit((unsigned char)ch)) {
                    continue; 
                }
            }

            // ENREGISTREMENT ET AFFICHAGE STANDARD
            if (index < taille_max) {
                destination[index] = ch;
                index++;

                if (mode_cache == 1) {
                    printf("*");
                } else {
                    printf("%c", ch); 
                }

                // --- L'INJECTION AUTOMATIQUE DES SLASHES ---
                if (uniquement_chiffres == 3) {
                    if (index == 2 || index == 5) {
                        destination[index] = '/'; 
                        index++;
                        printf("/");              
                    }
                }
            }
        }
    }

    destination[index] = '\0'; // Fermeture propre de la chaîne
}
void presentation() {
    system("cls");
    system("color 0B"); // Couleur bleu clair

    // Dessin de la banniere adaptee et visible
    gotoxy(20, 5); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 6); printf("║              PROJET DE GESTION DE STOCK              ║");
    gotoxy(20, 7); printf("╚══════════════════════════════════════════════════════╝");

    char auteur[] = "AUTEURS : [GROUPE VI]";
    gotoxy(20, 10);

    // L'effet machine a ecrire
    for(int i = 0; i < strlen(auteur); i++) {
        printf("%c", auteur[i]);
        Sleep(50);
    }

    gotoxy(20, 15);
    printf("Appuyez sur une touche pour continuer...");
    getch();
    system("cls");

}

// MENU 1
void ajouterProduit()
{
    system("cls");
    system("color 0B");

    // --- TITRE CENTRÉ ---
    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║..........ENREGISTREMENT D'UN NOUVEAU PRODUIT.........║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits >= 5000) {
        gotoxy(30, 10); printf("ERREUR : Le stock est plein !");
        getch();
        return;
    }
    
    int saisie_valide = 0;
    int afficher_erreur = 0;

    // ================= ETAPE 1 : LE CODE PRODUIT =================
    do {
        gotoxy(20, 5);
        printf("Entrez le code du produit (max 9 Caractères) : ");

        saisieSecurisee(stock[nbProduits].code, 8, 68, 5, 0, 2);

        // --- VERIFICATION ANTI-DOUBLON ---
        int code_existe = 0;
        for (int i = 0; i < nbProduits; i++) {
            if (strcmp(stock[i].code, stock[nbProduits].code) == 0) {
                code_existe = 1;
                break;
            }
        }

        if (code_existe) {
            gotoxy(20, 7); printf("Erreur : Ce code produit existe deja !             ");
            getch();
            gotoxy(20, 7); printf("                                                   "); 
            saisie_valide = 0; 
        } else {
            saisie_valide = 1;
        }
    } while (!saisie_valide);


    // ================= ETAPE 2 : LA DESIGNATION (NETTOYÉE & UNIQUE) =================
    saisie_valide = 0;   
    afficher_erreur = 0; 

    do {
        if (afficher_erreur) {
            printf("\033[A\33[2K"); printf("\033[A\33[2K");
            printf("\033[A\33[2K"); printf("\033[A\33[2K");
            afficher_erreur = 0; 
        }

        gotoxy(20, 7);
        printf("Entrez la designation du produit (max 50 caracteres) : ");

        saisieSecurisee(stock[nbProduits].designation, 50, 74, 7, 0, 0);
        
        stock[nbProduits].designation[strcspn(stock[nbProduits].designation, "\r\n")] = '\0';
        
        int longueur = strlen(stock[nbProduits].designation);

        if (longueur > 0 && isalpha((unsigned char)stock[nbProduits].designation[0])) {
            
            // --- VERIFICATION ANTI-DOUBLON DE LA DESIGNATION ---
            int designation_existe = 0;
            for (int i = 0; i < nbProduits; i++) {
                if (strcmp(stock[i].designation, stock[nbProduits].designation) == 0) {
                    designation_existe = 1;
                    break;
                }
            }

            if (designation_existe) {
                gotoxy(20, 9); printf("Erreur : Cette designation existe deja dans le magasin !");
                gotoxy(20, 10); printf("Appuyez sur une touche pour corriger...");
                getch();             
                afficher_erreur = 1; 
                saisie_valide = 0;   
            } else {
                saisie_valide = 1;   
            }

        } else {
            gotoxy(20, 9); printf("Erreur : La designation doit commencer par une lettre !");
            gotoxy(20, 10); printf("Appuyez sur une touche pour corriger...");
            getch();             
            afficher_erreur = 1; 
            saisie_valide = 0;
        }

    } while (!saisie_valide); 

   
    // ================= ETAPE 3 : LA QUANTITE (AJUSTÉE) =================
    char tempQuantite[7] = ""; 
    int qte_valide = 0;
    int q, contient_erreur; 

    do {
        contient_erreur = 0;
        gotoxy(20, 11); printf("\033[2K"); 
        gotoxy(57, 9);  printf("       "); 
        gotoxy(20, 9); 
        printf("Quantite en stock (max 6 chiffres) : ");
        
        saisieSecurisee(tempQuantite, 6, 57, 9, 0, 1);
        
        if (strlen(tempQuantite) > 0) {
            for (q = 0; tempQuantite[q] != '\0'; q++) {
                if (tempQuantite[q] < '0' || tempQuantite[q] > '9') {
                    contient_erreur = 1;
                    break;
                }
            }

            if (contient_erreur) {
                gotoxy(20, 11); 
                printf("Erreur : Seuls les chiffres entiers sont autorises !");
                getch(); 
                strcpy(tempQuantite, ""); 
            } else {
                stock[nbProduits].quantite = (unsigned int)strtoul(tempQuantite, NULL, 10);
                qte_valide = 1;
            }
        } else {
            gotoxy(20, 11); 
            printf("Erreur : La zone de saisie ne doit pas etre vide !");
            getch(); 
        }

    } while (!qte_valide);


    // ================= ETAPE 4 : LE PRIX UNITAIRE =================
    char tempPrix[9] = ""; 
    int prix_valide = 0;

    do {
        gotoxy(20, 13); printf("\033[2K"); 
        gotoxy(20, 11); 
        printf("Prix unitaire (max 8 car.)         : ");
        
        saisieSecurisee(tempPrix, 8, 57, 11, 0, 1);
        
        if (strlen(tempPrix) > 0) {
            stock[nbProduits].prix = strtof(tempPrix, NULL);
            prix_valide = 1;
        } else {
            gotoxy(20, 13); 
            printf("La zone de saisie ne doit pas etre vide !");
            getch();
        }

    } while (!prix_valide);


    // ================= ETAPE 5 : LE SEUIL DE SÉCURITÉ =================
    char tempSeuil[7] = ""; 
    int seuil_valide = 0;
    int k, seuil_contient_erreur;

    do {
        seuil_contient_erreur = 0;
        gotoxy(20, 15); printf("\033[2K"); 
        gotoxy(20, 13); 
        printf("Seuil de securite (max 6 chiffres) : ");
        
        saisieSecurisee(tempSeuil, 6, 57, 13, 0, 1);
        
        if (strlen(tempSeuil) > 0) {
            for (k = 0; tempSeuil[k] != '\0'; k++) {
                if (tempSeuil[k] < '0' || tempSeuil[k] > '9') {
                    seuil_contient_erreur = 1;
                    break;
                }
            }

            if (seuil_contient_erreur) {
                gotoxy(20, 15); 
                printf("Erreur : Seuls les chiffres entiers sont autorises !");
                getch();
                gotoxy(57, 13); printf("\033[K"); 
                strcpy(tempSeuil, "");
            } 
            else {
                unsigned int seuil_saisi = (unsigned int)strtoul(tempSeuil, NULL, 10);
                
                if (seuil_saisi >= stock[nbProduits].quantite) {
                    gotoxy(20, 15); 
                    printf("ERREUR : Le seuil doit etre STRICTEMENT INFERIEUR a la quantite (%u) !", stock[nbProduits].quantite);
                    getch(); 
                    gotoxy(57, 13); printf("\033[K"); 
                    strcpy(tempSeuil, ""); 
                } else {
                    stock[nbProduits].seuil_securite = seuil_saisi;
                    seuil_valide = 1;
                }
            }
        } else {
            gotoxy(20, 15); 
            printf("La zone de saisie ne doit pas etre vide !");
            getch();
        }

    } while (!seuil_valide);


    // ================= ETAPE 6 : LA DATE DE PÉREMPTION =================
    char tempDate[11] = ""; 
    unsigned int j_date = 0, m_date = 0, a_date = 0;
    int date_valide = 0;

    time_t t = time(NULL);
    struct tm tm_local = *localtime(&t);
    int annee_actuelle = tm_local.tm_year + 1900; 

    do {
        gotoxy(20, 17); printf("\033[2K");
        gotoxy(20, 18); printf("\033[2K");
        gotoxy(20, 15); printf("\033[2K");
        gotoxy(20, 15); printf("Date de peremption (JJ/MM/AAAA) : ");
        
        saisieSecurisee(tempDate, 10, 54, 15, 0, 3);

        if (strlen(tempDate) == 10) {
            sscanf(tempDate, "%u/%u/%u", &j_date, &m_date, &a_date);

            if (a_date < annee_actuelle || a_date > 2100) {
                gotoxy(20, 17); printf("ERREUR : L'annee doit etre entre %d et 2100 !", annee_actuelle);
                getch(); 
                continue;
            }
            
            if (m_date < 1 || m_date > 12) {
                gotoxy(20, 17); printf("ERREUR : Le mois doit etre entre 01 et 12 !");
                getch(); 
                continue;
            }

            int max_jours = 31; 
            if (m_date == 4 || m_date == 6 || m_date == 9 || m_date == 11) {
                max_jours = 30; 
            } 
            else if (m_date == 2) {
                if ((a_date % 4 == 0 && a_date % 100 != 0) || (a_date % 400 == 0)) {
                    max_jours = 29; 
                } else {
                    max_jours = 28; 
                }
            }

            if (j_date < 1 || j_date > max_jours) {
                gotoxy(20, 17); printf("ERREUR : Ce mois contient maximum %d jours !", max_jours);
                getch(); 
                continue;
            }

            stock[nbProduits].peremption.jour = j_date;
            stock[nbProduits].peremption.mois = m_date;
            stock[nbProduits].peremption.annee = a_date;
            date_valide = 1; 
        } 
        else {
            gotoxy(20, 17); printf("ERREUR : Veuillez entrer une date complete !");
            getch();
        }

    } while (!date_valide);

    // --- MISE À JOUR DU COMPTEUR ---
    nbProduits++;

    // --- MESSAGE DE SUCCÈS ---
    gotoxy(20, 18); printf(">>> PRODUIT ENREGISTRE AVEC SUCCES !");
    gotoxy(20, 19); printf(">>> Effectif total : %d / 5000", nbProduits);

    gotoxy(20, 22); printf("Appuyez sur une touche pour revenir au menu...");
    getch();
}

// MENU 2
void afficherTousProduits() {
    int i;
    // Force la console Windows à décoder l'UTF-8 au millimètre près
    SetConsoleOutputCP(CP_UTF8); 
    
    system("cls");
    system("color 0F");

    printf("\n");
    // BANDEAU EN DOUBLE BARRE UNIQUEMENT POUR LE TITRE (Largeur calée sur ton tableau)
    printf("   ╔═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("   ║                                                  LISTE GENERALE DES PRODUITS                                                ║\n");
    printf("   ╚═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n\n");

    if (nbProduits == 0) {
        printf("   ┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐\n");
        printf("   │ [!] Le stock est vide. Aucun produit a afficher.                                                                            │\n");
        printf("   └─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘\n");
    } 
    else {
        // LE RESTE DU TABLEAU RESTE INTACT EN SIMPLE TRAIT
        // CODE(12) | DESIGNATION(52) | PRIX(15) | STOCK(12) | SEUIL(12) | PEREMPTION(14)
        printf("   ┌──────────────┬──────────────────────────────────────────────────────┬─────────────────┬────────────┬────────────┬──────────────┐\n");
        printf("   │ CODE         │ DESIGNATION                                          │ PRIX            │ STOCK      │ SEUIL      │ PEREMPTION   │\n");
        printf("   ├──────────────┼──────────────────────────────────────────────────────┼─────────────────┼────────────┼────────────┼──────────────┤\n");

        for (i = 0; i < nbProduits; i++) {
            
            // Formatage propre du prix : 0 décimale si entier, 2 si centimes
            char txtPrix[20];
            if (stock[i].prix == (int)stock[i].prix) {
                sprintf(txtPrix, "%.0f", stock[i].prix);
            } else {
                sprintf(txtPrix, "%.2f", stock[i].prix);
            }

            // L'affichage magique : Tout est calé sur des formats de chaînes fixes (%-Xs) 
            // qui s'alignent parfaitement maintenant que la console comprend l'UTF-8.
            printf("   │ %-12.12s │ %-52.52s │ %-15.15s │ %-10u │ %-10u │  %02d/%02d/%04d  │\n",
                   stock[i].code,
                   stock[i].designation,
                   txtPrix,
                   stock[i].quantite,        
                   stock[i].seuil_securite,  
                   stock[i].peremption.jour,
                   stock[i].peremption.mois,
                   stock[i].peremption.annee);
        }

        printf("   └──────────────┴──────────────────────────────────────────────────────┴─────────────────┴────────────┴────────────┴──────────────┘\n");
    }

    printf("\n   > Total : %d produit(s) enregistre(s).\n", nbProduits);
    printf("\n   Appuyez sur une touche pour retourner au menu...");
    getch();
}

// MENU 3
void rechercherProduit() {
    char codeRecherche[15];
    int trouve = 0;

    system("cls");
    system("color 0F");
    SetConsoleOutputCP(CP_UTF8);

    // 1. AFFICHAGE DE L'EN-TETE EN LIGNES SIMPLES
    gotoxy(20, 3); printf("┌────────────────────────────────────────────────────────────────────────────────┐");
    gotoxy(20, 4); printf("│                                                                                │");
    gotoxy(20, 5); printf("│                       ►  RECHERCHE D'UN PRODUIT  ◄                             │");
    gotoxy(20, 6); printf("│                                                                                │");
    gotoxy(20, 7); printf("└────────────────────────────────────────────────────────────────────────────────┘");

    // 2. ZONE DE SAISIE ENCADREE DU CODE RECHERCHE
    gotoxy(24, 10); printf("Entrez le code du produit a rechercher           :");
    
    gotoxy(73, 9);  printf("┌────────────┐");
    gotoxy(73, 10); printf("│            │");
    gotoxy(73, 11); printf("└────────────┘");

    saisieSecurisee(codeRecherche, 8, 75, 10, 0, 2);

    // 3. PARCOURS DE LA BASE DE DONNEES ET AFFICHAGE
    for (int i = 0; i < nbProduits; i++) {
        if (strcmp(stock[i].code, codeRecherche) == 0) {
            trouve = 1;

            gotoxy(24, 14); printf("Code : %s", stock[i].code);
            gotoxy(24, 15); printf("Désignation : %s", stock[i].designation);
            gotoxy(24, 16); printf("Sa date de péremption : %02u /%02u/%04u", 
                                    stock[i].peremption.jour, 
                                    stock[i].peremption.mois, 
                                    stock[i].peremption.annee);
            gotoxy(24, 17); printf("Quantité : %u", stock[i].quantite);
            gotoxy(24, 18); printf("Son prix unitaire : %.2f GNF", stock[i].prix);
            gotoxy(24, 19); printf("Son seuil minimum : %u", stock[i].seuil_securite);
            break;
        }
    }

    // 4. GESTION DE L'ERREUR SI LE PRODUIT N'EXISTE PAS
    if (!trouve) {
        gotoxy(24, 14); printf("Erreur : Le produit avec le code [%s] n'existe pas.", codeRecherche);
    }

    gotoxy(24, 22);
    printf("Appuyez sur une touche pour revenir au menu...");
    getch();
}
// MENU4

void trierParNom() {
    int i, j;

    // Force la console Windows à décoder l'UTF-8 au millimètre près
    SetConsoleOutputCP(CP_UTF8); 
    
    system("cls");
    system("color 0F");

    printf("\n");
    // BANDEAU EN DOUBLE BARRE AVEC TITRE ADAPTÉ
    printf("   ╔═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("   ║                                                  PRODUITS TRIES PAR NOM (ALPHABETIQUE)                                      ║\n");
    printf("   ╚═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n\n");

    if (nbProduits == 0) {
        printf("   ┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐\n");
        printf("   │ [!] Le stock est vide. Aucun produit a trier.                                                                               │\n");
        printf("   └─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘\n");
    } 
    else {
        // 1. DUPLICATION DU STOCK DANS UN TABLEAU LOCAL POUR PRESERVER L'ORIGINAL
        Produit stockTrie[5000];
        for (i = 0; i < nbProduits; i++) {
            stockTrie[i] = stock[i];
        }

        // 2. LOGIQUE DU TRI A BULLES SUR LA COPIE LOCAL
        Produit temp;
        for (i = 0; i < nbProduits - 1; i++) {
            for (j = 0; j < nbProduits - i - 1; j++) {
                // Si la désignation j est supérieure alphabétiquement à la désignation j+1
                if (strcmp(stockTrie[j].designation, stockTrie[j+1].designation) > 0) {
                    // Permutation
                    temp = stockTrie[j];
                    stockTrie[j] = stockTrie[j+1];
                    stockTrie[j+1] = temp;
                }
            }
        }

        // 3. AFFICHAGE DU TABLEAU GRAPHIQUE IDENTIQUE AU STOCK
        printf("   ┌──────────────┬──────────────────────────────────────────────────────┬─────────────────┬────────────┬────────────┬──────────────┐\n");
        printf("   │ CODE         │ DESIGNATION                                          │ PRIX            │ STOCK      │ SEUIL      │ PEREMPTION   │\n");
        printf("   ├──────────────┼──────────────────────────────────────────────────────┼─────────────────┼────────────┼────────────┼──────────────┤\n");

        for (i = 0; i < nbProduits; i++) {
            
            // Formatage propre du prix : 0 décimale si entier, 2 si centimes
            char txtPrix[20];
            if (stockTrie[i].prix == (int)stockTrie[i].prix) {
                sprintf(txtPrix, "%.0f", stockTrie[i].prix);
            } else {
                sprintf(txtPrix, "%.2f", stockTrie[i].prix);
            }

            // Affichage avec alignements fixes basés sur la copie triée
            printf("   │ %-12.12s │ %-52.52s │ %-15.15s │ %-10u │ %-10u │  %02d/%02d/%04d  │\n",
                   stockTrie[i].code,
                   stockTrie[i].designation,
                   txtPrix,
                   stockTrie[i].quantite,        
                   stockTrie[i].seuil_securite,  
                   stockTrie[i].peremption.jour,
                   stockTrie[i].peremption.mois,
                   stockTrie[i].peremption.annee);
        }

        printf("   └──────────────┴──────────────────────────────────────────────────────┴─────────────────┴────────────┴────────────┴──────────────┘\n");
    }

    printf("\n   > Total : %d produit(s) trie(s) et affiche(s).\n", nbProduits);
    printf("\n   Appuyez sur une touche pour retourner au menu...");
    getch();
}

// MENU 5
void produitsEnRupture() {
    system("cls");
    system("color 0C"); // Rouge/Rose pour l'alerte rupture

    // --- TITRE ---
    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║..........PRODUITS EN RUPTURE DE STOCK (ALERTE).......║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("Le magasin est vide. Aucun produit a analyser.");
        gotoxy(20, 7); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    int compteur_rupture = 0;
    int ligne = 7;

    // --- EN-TÊTE DU TABLEAU STANDARD ---
    gotoxy(10, 5); 
    printf("%-12s │ %-30s │ %-10s │ %-10s", "CODE", "DESIGNATION", "QUANTITE", "SEUIL MIN");
    gotoxy(10, 6); 
    printf("─────────────┼────────────────────────────────┼────────────┼───────────");

    // --- PARCOURS DU STOCK ---
    for (int i = 0; i < nbProduits; i++) {
        if (stock[i].quantite <= stock[i].seuil_securite) {
            gotoxy(10, ligne);
            printf("%-12s │ %-30.30s │ %-10u │ %-10u", 
                   stock[i].code, 
                   stock[i].designation, 
                   stock[i].quantite, 
                   stock[i].seuil_securite);
            ligne++;
            compteur_rupture++;
        }
    }

    // --- VÉRIFICATION SI AUCUN PRODUIT EN RUPTURE ---
    if (compteur_rupture == 0) {
        system("cls");
        gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
        gotoxy(20, 2); printf("║..........PRODUITS EN RUPTURE DE STOCK (ALERTE).......║");
        gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");
        gotoxy(20, 6); printf("Tout est au vert ! Aucun produit en rupture de stock.");
    } else {
        gotoxy(10, ligne + 1);
        printf(">>> Total : %d produit(s) en alerte de stock.", compteur_rupture);
    }

    gotoxy(10, ligne + 3); 
    printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}

// MENU 6
void produitsDisponibles() {
    system("cls");
    system("color 0A"); // Vert pour ce qui est disponible et prêt à la vente

    // --- TITRE ---
    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║................PRODUITS EN STOCK DISPONIBLES.........║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("Le magasin est vide. Aucun produit disponible.");
        gotoxy(20, 7); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    int compteur_dispo = 0;
    int ligne = 7;

    // --- EN-TÊTE DU TABLEAU STANDARD ---
    gotoxy(10, 5); 
    printf("%-12s │ %-30s │ %-10s │ %-10s", "CODE", "DESIGNATION", "QUANTITE", "PRIX");
    gotoxy(10, 6); 
    printf("─────────────┼────────────────────────────────┼────────────┼───────────");

    // --- PARCOURS DU STOCK ---
    for (int i = 0; i < nbProduits; i++) {
        // Condition stricte : Le produit est disponible si sa quantité est supérieure à 0
        if (stock[i].quantite > 0) {
            gotoxy(10, ligne);
            printf("%-12s │ %-30.30s │ %-10u │ %-10.2f", 
                   stock[i].code, 
                   stock[i].designation, 
                   stock[i].quantite, 
                   stock[i].prix);
            ligne++;
            compteur_dispo++;
        }
    }

    // --- VÉRIFICATION DU RÉSULTAT ---
    if (compteur_dispo == 0) {
        system("cls");
        gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
        gotoxy(20, 2); printf("║................PRODUITS EN STOCK DISPONIBLES.........║");
        gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");
        gotoxy(20, 6); printf(" Alerte : Tous les produits du magasin sont en rupture totale !");
    } else {
        gotoxy(10, ligne + 1);
        printf(">>> Total : %d produit(s) actuellement disponibles a la vente.", compteur_dispo);
    }

    gotoxy(10, ligne + 3); 
    printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}

// MENU 7
void produitsPerimes() {
    system("cls");
    system("color 0C");

    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║................LISTE DES PRODUITS PERIMES............║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("Le magasin est vide. Aucun produit a analyser.");
        gotoxy(20, 7); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    // Récupération de la date système
    time_t t = time(NULL);
    struct tm tm_local = *localtime(&t);
    int jour_actuel = tm_local.tm_mday;
    int mois_actuel = tm_local.tm_mon + 1;     
    int annee_actuelle = tm_local.tm_year + 1900; 

    int compteur_perime = 0;
    int ligne = 8;

    gotoxy(10, 5); printf("Date d'aujourd'hui : %02d/%02d/%04d", jour_actuel, mois_actuel, annee_actuelle);

    // En-tête du tableau standardisé
    gotoxy(10, 7); 
    printf("%-12s │ %-30s │ %-10s │ %-10s", "CODE", "DESIGNATION", "QUANTITE", "DATE PEREMP.");
    gotoxy(10, 8); 
    printf("─────────────┼────────────────────────────────┼────────────┼───────────");

    for (int i = 0; i < nbProduits; i++) {
        int est_perime = 0;

        // Algorithme de comparaison des dates
        if (stock[i].peremption.annee < annee_actuelle) {
            est_perime = 1;
        } 
        else if (stock[i].peremption.annee == annee_actuelle) {
            if (stock[i].peremption.mois < mois_actuel) {
                est_perime = 1;
            } 
            else if (stock[i].peremption.mois == mois_actuel) {
                if (stock[i].peremption.jour < jour_actuel) {
                    est_perime = 1;
                }
            }
        }

        if (est_perime) {
            gotoxy(10, ligne);
            printf("%-12s │ %-30.30s │ %-10u │ %02u/%02u/%04u", 
                   stock[i].code, 
                   stock[i].designation, 
                   stock[i].quantite, 
                   stock[i].peremption.jour,
                   stock[i].peremption.mois,
                   stock[i].peremption.annee);
            ligne++;
            compteur_perime++;
        }
    }

    if (compteur_perime == 0) {
        gotoxy(10, ligne + 1);
        printf("Aucun produit perime dans votre stock.");
    } else {
        gotoxy(10, ligne + 1);
        printf("Attention : %d produit(s) perime(s) detecte(s).", compteur_perime);
    }

    gotoxy(10, ligne + 3); 
    printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}

// MENU 8
void trierParPrixDecroissant() {
    system("cls");
    system("color 0B");

    // --- TITRE ---
    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║........PRODUITS PAR ORDRE DECROISSANT DE PRIX........║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("Le magasin est vide. Aucun produit a trier.");
        gotoxy(20, 7); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    // 1. Création d'une copie locale du stock pour ne pas perturber le tableau principal
    Produit stockTrie[5000];
    for (int i = 0; i < nbProduits; i++) {
        stockTrie[i] = stock[i];
    }

    // 2. Algorithme du Tri à bulles (Décroissant sur le prix)
    for (int i = 0; i < nbProduits - 1; i++) {
        for (int j = 0; j < nbProduits - i - 1; j++) {
            // Si le produit suivant est PLUS CHER, on permute pour le faire remonter
            if (stockTrie[j].prix < stockTrie[j + 1].prix) {
                Produit temp = stockTrie[j];
                stockTrie[j] = stockTrie[j + 1];
                stockTrie[j + 1] = temp;
            }
        }
    }

    int ligne = 7;

    // --- EN-TÊTE DU TABLEAU STANDARD ---
    gotoxy(10, 5); 
    printf("%-12s │ %-30s │ %-10s │ %-10s", "CODE", "DESIGNATION", "QUANTITE", "PRIX");
    gotoxy(10, 6); 
    printf("─────────────┼────────────────────────────────┼────────────┼───────────");

    // --- AFFICHAGE DU TABLEAU TRIÉ ---
    for (int i = 0; i < nbProduits; i++) {
        gotoxy(10, ligne);
        printf("%-12s │ %-30.30s │ %-10u │ %-10.2f", 
               stockTrie[i].code, 
               stockTrie[i].designation, 
               stockTrie[i].quantite, 
               stockTrie[i].prix);
        ligne++;
    }

    gotoxy(10, ligne + 2); 
    printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}

// MENU 9
void operationsVentes() {
    char codeRecherche[15];
    char reponse[5];
    int continuer = 1;
    float totalFactureGenerale = 0.0; 
    int nbArticlesVendus = 0;

    system("cls");
    system("color 0B");

    // --- TITRE ---
    gotoxy(25, 2); printf("========== OPERATIONS DE VENTES ==========");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("ERREUR : Le stock est vide ! Impossible de vendre.");
        getch();
        return;
    }

    // Boucle principale de la vente courante (pour un même client)
    do {
        system("cls");
        system("color 0B");
        gotoxy(25, 2); printf("========== OPERATIONS DE VENTES ==========");
        
        int trouve = 0;
        int indice = -1;

        // 1. Recherche du produit par code
        gotoxy(20, 5); printf("Entrez le code du produit a vendre : ");
        saisieSecurisee(codeRecherche, 8, 57, 5, 0, 2);

        for (int i = 0; i < nbProduits; i++) {
            if (strcmp(stock[i].code, codeRecherche) == 0) {
                trouve = 1;
                indice = i;
                break;
            }
        }

        if (!trouve) {
            gotoxy(20, 7); printf("ERREUR : Code [%s] introuvable.", codeRecherche);
            getch();
        } 
        else if (stock[indice].quantite == 0) {
            // 2. Vérification de la rupture
            gotoxy(20, 7); printf("ERREUR : Le produit [%s] est en rupture de stock !", stock[indice].designation);
            getch();
        } 
        else {
            // 3. Affichage des détails
            gotoxy(20, 7);  printf("Produit : %s", stock[indice].designation);
            gotoxy(20, 8);  printf("Prix unitaire : %.2f", stock[indice].prix);
            gotoxy(20, 9);  printf("Quantite disponible : %u", stock[indice].quantite);

            // 4. Saisie de la quantité avec contrôle de validité
            char tempQte[7] = "";
            unsigned int qteVente = 0;
            int qte_valide = 0;

            do {
                gotoxy(20, 11); printf("\033[2K"); 
                gotoxy(20, 11); printf("Quantite a acheter : ");
                saisieSecurisee(tempQte, 6, 41, 11, 0, 1);

                if (strlen(tempQte) > 0) {
                    int contient_erreur = 0;
                    for (int k = 0; tempQte[k] != '\0'; k++) {
                        if (tempQte[k] < '0' || tempQte[k] > '9') {
                            contient_erreur = 1;
                            break;
                        }
                    }

                    if (contient_erreur) {
                        gotoxy(20, 12); printf("Erreur : Chiffres entiers uniquement !");
                        getch(); gotoxy(20, 12); printf("\033[2K");
                    } else {
                        qteVente = (unsigned int)strtoul(tempQte, NULL, 10);
                        
                        if (qteVente == 0) {
                            gotoxy(20, 12); printf("Erreur : La quantite doit etre superieure a 0 !");
                            getch(); gotoxy(20, 12); printf("\033[2K");
                        }
                        else if (qteVente > stock[indice].quantite) {
                            gotoxy(20, 12); printf("Erreur : Stock insuffisant ! (Max : %u)", stock[indice].quantite);
                            getch(); gotoxy(20, 12); printf("\033[2K");
                        } else {
                            qte_valide = 1;
                        }
                    }
                } else {
                    gotoxy(20, 12); printf("La zone ne doit pas etre vide !");
                    getch(); gotoxy(20, 12); printf("\033[2K");
                }
            } while (!qte_valide);

            // 5. Validation de la ligne de vente
            stock[indice].quantite -= qteVente; 
            float montantLigne = stock[indice].prix * qteVente;
            totalFactureGenerale += montantLigne;
            nbArticlesVendus++;

            gotoxy(20, 13); printf("-> Ajoute : %u x %s (Subtotal: %.2f)", qteVente, stock[indice].designation, montantLigne);
            
            if (stock[indice].quantite <= stock[indice].seuil_securite) {
                gotoxy(20, 14); printf("⚠️ Seuil de securite atteint pour ce produit !");
            }
            getch();
        }

        // 6. Demander si on continue les achats pour ce client
        gotoxy(20, 16); printf("\033[2K");
        gotoxy(20, 16); printf("Voulez-vous ajouter un autre produit ? (O/N) : ");
        saisieSecurisee(reponse, 1, 66, 16, 0, 0);
        
        if (reponse[0] == 'n' || reponse[0] == 'N') {
            continuer = 0;
        }

    } while (continuer == 1);

    // --- AFFICHAGE DE LA FACTURE FINALE ---
    system("cls");
    gotoxy(20, 4);  printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 5);  printf("║                FACTURE CAISSE GENERALE               ║");
    gotoxy(20, 6);  printf("╚══════════════════════════════════════════════════════╝");
    
    if (nbArticlesVendus > 0) {
        gotoxy(20, 8);  printf(" Nombre de references achetees : %d", nbArticlesVendus);
        gotoxy(20, 10); printf(" TOTAL NET A PAYER             : %.2f", totalFactureGenerale);
        gotoxy(20, 12); printf("════════════════════════════════════════════════════════");
        gotoxy(20, 14); printf(" Merci pour votre visite !");
    } else {
        gotoxy(20, 8);  printf(" Aucun achat n'a ete valide.");
    }

    gotoxy(20, 17); printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}
// MENU 10
void modifierProduit() {
    char codeRecherche[15];
    int trouve = 0;
    int indice = -1;

    system("cls");
    system("color 0B");
    
    // --- TITRE ---
    gotoxy(25, 2); printf("========== MODIFICATION D'UN PRODUIT ==========");

    if (nbProduits == 0) {
        gotoxy(30, 10); printf("ERREUR : Le stock est vide !");
        getch();
        return;
    }

    // Recherche sécurisée du code
    gotoxy(20, 5); printf("Entrez le code du produit a modifier : ");
    saisieSecurisee(codeRecherche, 8, 59, 5, 0, 2);

    for (int i = 0; i < nbProduits; i++) {
        if (strcmp(stock[i].code, codeRecherche) == 0) {
            trouve = 1;
            indice = i;
            break;
        }
    }

    if (trouve == 0) {
        gotoxy(20, 7); printf("ERREUR : Code [%s] introuvable.", codeRecherche);
        getch();
        return;
    }

    // --- AFFICHAGE DES ANCIENNES VALEURS ---
    gotoxy(20, 7);  printf("Produit trouve ! Valeurs actuelles :");
    gotoxy(20, 8);  printf("-> Designation : %s", stock[indice].designation);
    gotoxy(20, 9);  printf("-> Quantite    : %u", stock[indice].quantite);
    gotoxy(20, 10); printf("-> Prix        : %.2f", stock[indice].prix);
    gotoxy(20, 11); printf("-> Seuil Min   : %u", stock[indice].seuil_securite);

    gotoxy(20, 13); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 14); printf("║............SAISISSEZ LES NOUVELLES DONNEES...........║");
    gotoxy(20, 15); printf("╚══════════════════════════════════════════════════════╝");

    int saisie_valide = 0;
    int afficher_erreur = 0;

    // ================= STEP 1 : NOUVELLE DESIGNATION =================
    do {
        if (afficher_erreur) {
            printf("\033[A\33[2K"); printf("\033[A\33[2K");
            printf("\033[A\33[2K"); printf("\033[A\33[2K");
            afficher_erreur = 0;
        }

        gotoxy(20, 17); printf("Nouvelle designation (max 50 car.) : ");
        saisieSecurisee(stock[indice].designation, 50, 57, 17, 0, 0);
        stock[indice].designation[strcspn(stock[indice].designation, "\r\n")] = '\0';

        int longueur = strlen(stock[indice].designation);

        if (longueur > 0 && isalpha((unsigned char)stock[indice].designation[0])) {
            // Anti-doublon (on ne compare pas avec le produit lui-même !)
            int doublon = 0;
            for (int i = 0; i < nbProduits; i++) {
                if (i != indice && strcmp(stock[i].designation, stock[indice].designation) == 0) {
                    doublon = 1;
                    break;
                }
            }

            if (doublon) {
                gotoxy(20, 19); printf("Erreur : Cette designation existe deja ailleurs !");
                getch();
                afficher_erreur = 1;
                saisie_valide = 0;
            } else {
                saisie_valide = 1;
            }
        } else {
            gotoxy(20, 19); printf("Erreur : La designation doit commencer par une lettre !");
            getch();
            afficher_erreur = 1;
            saisie_valide = 0;
        }
    } while (!saisie_valide);


    // ================= STEP 2 : NOUVELLE QUANTITÉ =================
    char tempQuantite[7] = "";
    int qte_valide = 0;
    do {
        gotoxy(20, 19); printf("\033[2K"); 
        gotoxy(20, 19); printf("Nouvelle quantite (max 6 chiff.)    : ");
        saisieSecurisee(tempQuantite, 6, 57, 19, 0, 1);

        if (strlen(tempQuantite) > 0) {
            int contient_erreur = 0;
            for (int q = 0; tempQuantite[q] != '\0'; q++) {
                if (tempQuantite[q] < '0' || tempQuantite[q] > '9') {
                    contient_erreur = 1;
                    break;
                }
            }

            if (contient_erreur) {
                gotoxy(20, 20); printf("Erreur : Uniquement des chiffres entiers !");
                getch();
                gotoxy(20, 20); printf("\033[2K");
            } else {
                stock[indice].quantite = (unsigned int)strtoul(tempQuantite, NULL, 10);
                qte_valide = 1;
            }
        } else {
            gotoxy(20, 20); printf("La zone ne doit pas etre vide !");
            getch();
            gotoxy(20, 20); printf("\033[2K");
        }
    } while (!qte_valide);


    // ================= STEP 3 : NOUVEAU PRIX =================
    char tempPrix[9] = "";
    int prix_valide = 0;
    do {
        gotoxy(20, 21); printf("\033[2K");
        gotoxy(20, 21); printf("Nouveau prix unitaire               : ");
        saisieSecurisee(tempPrix, 8, 57, 21, 0, 1);

        if (strlen(tempPrix) > 0) {
            stock[indice].prix = strtof(tempPrix, NULL);
            prix_valide = 1;
        } else {
            gotoxy(20, 22); printf("La zone ne doit pas etre vide !");
            getch();
            gotoxy(20, 22); printf("\033[2K");
        }
    } while (!prix_valide);


    // ================= STEP 4 : NOUVEAU SEUIL DE SÉCURITÉ =================
    char tempSeuil[7] = "";
    int seuil_valide = 0;
    do {
        gotoxy(20, 23); printf("\033[2K");
        gotoxy(20, 23); printf("Nouveau seuil de securite           : ");
        saisieSecurisee(tempSeuil, 6, 57, 23, 0, 1);

        if (strlen(tempSeuil) > 0) {
            int contient_erreur = 0;
            for (int k = 0; tempSeuil[k] != '\0'; k++) {
                if (tempSeuil[k] < '0' || tempSeuil[k] > '9') {
                    contient_erreur = 1;
                    break;
                }
            }

            if (contient_erreur) {
                gotoxy(20, 24); printf("Erreur : Uniquement des chiffres entiers !");
                getch();
                gotoxy(20, 24); printf("\033[2K");
            } else {
                unsigned int seuil_saisi = (unsigned int)strtoul(tempSeuil, NULL, 10);
                
                if (seuil_saisi >= stock[indice].quantite) {
                    gotoxy(20, 24); printf("Erreur : Le seuil doit etre INFERIEUR a la quantite (%u) !", stock[indice].quantite);
                    getch();
                    gotoxy(20, 24); printf("\033[2K");
                } else {
                    stock[indice].seuil_securite = seuil_saisi;
                    seuil_valide = 1;
                }
            }
        } else {
            gotoxy(20, 24); printf("La zone ne doit pas etre vide !");
            getch();
            gotoxy(20, 24); printf("\033[2K");
        }
    } while (!seuil_valide);

    // --- FIN ET SUCCÈS ---
    gotoxy(20, 25); printf(">>> MODIFICATION REUSSIE AVEC SUCCES !");
    gotoxy(20, 27); printf("Appuyez sur une touche pour revenir au menu...");
    getch();
}

// MENU 11
void epurationPerimes() {
    system("cls");
    system("color 0C"); // Couleur rouge pour indiquer une action de nettoyage

    // --- TITRE ---
    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║................EPURATION DES PRODUITS PERIMES........║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("Le magasin est vide. Aucun produit a epurer.");
        gotoxy(20, 7); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    // Récupération de la date actuelle de la machine
    time_t t = time(NULL);
    struct tm tm_local = *localtime(&t);
    int jour_actuel = tm_local.tm_mday;
    int mois_actuel = tm_local.tm_mon + 1;     
    int annee_actuelle = tm_local.tm_year + 1900; 

    int compteur_suppr = 0;

    // --- ALGORITHME D'ÉPURATION (PARCOURS ET TASSAGE) ---
    for (int i = 0; i < nbProduits; ) {
        int est_perime = 0;

        // Vérification de la péremption
        if (stock[i].peremption.annee < annee_actuelle) {
            est_perime = 1;
        } 
        else if (stock[i].peremption.annee == annee_actuelle) {
            if (stock[i].peremption.mois < mois_actuel) {
                est_perime = 1;
            } 
            else if (stock[i].peremption.mois == mois_actuel) {
                if (stock[i].peremption.jour < jour_actuel) {
                    est_perime = 1;
                }
            }
        }

        // Si le produit est périmé, on tasse le tableau vers la gauche
        if (est_perime) {
            compteur_suppr++;
            for (int j = i; j < nbProduits - 1; j++) {
                stock[j] = stock[j + 1];
            }
            nbProduits--; // On réduit la taille du stock en mémoire
            // On n'incrémente pas 'i' car le produit décalé en case 'i' doit être analysé à son tour
        } else {
            i++; // On passe au produit suivant uniquement si aucune suppression n'a eu lieu
        }
    }

    // --- RAPPORT VISUEL ---
    if (compteur_suppr == 0) {
        gotoxy(20, 6); printf("Analyse terminee : Aucun produit perime n'a ete trouve.");
        gotoxy(20, 7); printf("Votre stock est parfaitement sain !");
    } else {
        gotoxy(20, 6); printf("Nettoyage effectue avec succes !");
        gotoxy(20, 8); printf("-> Total de produits perimes supprimes : %d", compteur_suppr);
        gotoxy(20, 9); printf("-> Nouveau nombre total de produits en stock : %d", nbProduits);
    }

    gotoxy(20, 12); printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}

// MENU 12
void supprimerProduit() {
    char codeRecherche[15];
    char confirmation[5];
    int trouve = 0;
    int indice = -1;

    system("cls");
    system("color 0C"); // Couleur rouge pour une action destructrice (suppression)

    // --- TITRE ---
    gotoxy(20, 1); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(20, 2); printf("║................SUPPRESSION D'UN PRODUIT..............║");
    gotoxy(20, 3); printf("╚══════════════════════════════════════════════════════╝");

    if (nbProduits == 0) {
        gotoxy(20, 5); printf("Le magasin est vide. Aucun produit a supprimer.");
        gotoxy(20, 7); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    // 1. Saisie sécurisée du code à rechercher
    gotoxy(20, 5); printf("Entrez le code du produit a supprimer : ");
    saisieSecurisee(codeRecherche, 8, 59, 5, 0, 2);

    // 2. Recherche du produit dans le tableau
    for (int i = 0; i < nbProduits; i++) {
        if (strcmp(stock[i].code, codeRecherche) == 0) {
            trouve = 1;
            indice = i;
            break;
        }
    }

    // Si le code n'existe pas
    if (!trouve) {
        gotoxy(20, 7); printf("ERREUR : Le code [%s] n'existe pas dans le stock.", codeRecherche);
        gotoxy(20, 9); printf("Appuyez sur une touche pour revenir au menu...");
        getch();
        return;
    }

    // 3. Affichage des informations du produit trouvé pour confirmation
    gotoxy(20, 7);  printf("--- PRODUIT TROUVE ---");
    gotoxy(20, 8);  printf("Designation : %s", stock[indice].designation);
    gotoxy(20, 9);  printf("Quantite    : %u", stock[indice].quantite);
    gotoxy(20, 10); printf("Prix        : %.2f", stock[indice].prix);
    gotoxy(20, 11); printf("----------------------");

    // 4. Demande de confirmation stricte
    gotoxy(20, 13); printf("Voulez-vous vraiment supprimer ce produit ? (O/N) : ");
    saisieSecurisee(confirmation, 1, 72, 13, 0, 0);

    if (confirmation[0] == 'o' || confirmation[0] == 'O') {
        // 5. Algorithme de tassage pour supprimer l'élément
        for (int j = indice; j < nbProduits - 1; j++) {
            stock[j] = stock[j + 1];
        }
        nbProduits--; // On réduit la taille logique du stock

        gotoxy(20, 15); printf("Le produit [%s] a ete supprime avec succes.", codeRecherche);
    } else {
        gotoxy(20, 15); printf("Suppression annulee. Le produit reste en stock.");
    }

    gotoxy(20, 17); printf("Appuyez sur une touche pour revenir au menu principal...");
    getch();
}
void menu_general() {
    int choix;
    char tempChoix[5] = "";

    do {
        system("cls");
        system("color 0B");

        // --- EN-TÊTE GRAPHIQUE ---
        gotoxy(30, 3);  printf("╔══════════════════════════════════════════════════════╗");
        gotoxy(30, 4);  printf("║..............LOGICIEL DE GESTION DE STOCK............║");
        gotoxy(30, 5);  printf("╚══════════════════════════════════════════════════════╝");
        
        // --- LES 13 OPTIONS DU PDF ---
        gotoxy(30, 7);  printf("╔══════════════════════════════════════════════════════╗");
        gotoxy(30, 8);  printf("║ 1. Ajouter un nouveau produit                        ║");
        gotoxy(30, 9);  printf("║ 2. Afficher tous les produits                        ║");
        gotoxy(30, 10); printf("║ 3. Afficher un produit a partir de son code          ║");
        gotoxy(30, 11); printf("║ 4. Liste par ordre alphabetique (Nom)                ║");
        gotoxy(30, 12); printf("║ 5. Liste des produits en rupture de stock            ║");
        gotoxy(30, 13); printf("║ 6. Liste des produits disponibles                    ║");
        gotoxy(30, 14); printf("║ 7. Liste des produits perimes                        ║");
        gotoxy(30, 15); printf("║ 8. Liste par ordre décroissant de prix               ║");
        gotoxy(30, 16); printf("║ 9. Operations de ventes                              ║");
        gotoxy(30, 17); printf("║ 10. Modification des donnees d'un produit            ║");
        gotoxy(30, 18); printf("║ 11. Epuration des produits perimes                   ║");
        gotoxy(30, 19); printf("║ 12. Suppression d'un produit a partir de son code    ║");
        gotoxy(30, 20); printf("║ 13. Quitter l'application                            ║");
        gotoxy(30, 21); printf("╚══════════════════════════════════════════════════════╝");

        gotoxy(30, 23); printf("Faites votre choix [1-13] : ");
        
        // Saisie sécurisée pour éviter les crashs
        saisieSecurisee(tempChoix, 2, 58, 23, 0, 1);
        choix = atoi(tempChoix);

        switch(choix) {
            case 1:  ajouterProduit();           break;
            case 2:  afficherTousProduits();     break;
            case 3:  rechercherProduit();        break; 
            case 4:  trierParNom();              break; 
            case 5:  produitsEnRupture();        break;
            case 6:  produitsDisponibles();      break; 
            case 7:  produitsPerimes();          break; 
            case 8:  trierParPrixDecroissant();  break; 
            case 9:  operationsVentes();         break; 
            case 10: modifierProduit();          break; 
            case 11: epurationPerimes();         break; 
            case 12: supprimerProduit();         break; 
            
            // --- TA FERMETURE RECALIBRÉE SUR L'OPTION 13 ---
            case 13:
                system("cls");
                gotoxy(30, 12); printf("Fermeture du logiciel dans 3...\n");
                Sleep(2000);

                gotoxy(30, 12); printf("\033[2K"); // Efface la ligne précédente
                gotoxy(30, 12); printf("Fermeture du logiciel dans 2...\n");
                Sleep(2000);

                gotoxy(30, 12); printf("\033[2K");
                gotoxy(30, 12); printf("Fermeture du logiciel dans 1...\n");
                Sleep(2000);
                break;

            // --- TON MESSAGE D'ERREUR EXACT ---
            default:
                gotoxy(30, 25); printf("Choix invalide ! Reessayez.");
                getch();
                break;
        }

    } while(choix != 13); // La boucle s'arrête proprement quand on fait 13
}

int main() {
    setlocale(LC_ALL, "fr_FR.UTF-8");
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    presentation();

    char login[21];
    char password[9];
    char correct_login[] = "Aliou Bah";
    char correct_password[] = "2026";

    int tentatives = 0;
    int max_tentatives = 3;

    // Recuperation du descripteur de la console pour les couleurs locales
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    system("cls");
    // 1. Bandeau superieur pour le titre principal
    gotoxy(38, 4);  printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(38, 5);  printf("║             SYSTEME DE GESTION DE STOCK              ║");
    gotoxy(38, 6);  printf("╚══════════════════════════════════════════════════════╝");

    // 2. Cadre de saisie
    gotoxy(38, 8);  printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(38, 9);  printf("║  Login (max 20 caracteres) :                         ║");
    gotoxy(38, 10); printf("╠══════════════════════════════════════════════════════╣");
    gotoxy(38, 11); printf("║  Mot de passe (max 8 caracteres) :                   ║");
    gotoxy(38, 12); printf("║                                                      ║");
    gotoxy(38, 13); printf("╚══════════════════════════════════════════════════════╝");

    while (tentatives < max_tentatives) {
        // Ligne 15 : Compteur dynamique de tentatives (ex: Tentative 1/3)
        gotoxy(38, 15); printf("Tentative %d/%d\n", tentatives + 1, max_tentatives);

        // Ligne 16 : Message de la tabulation en VERT
        SetConsoleTextAttribute(hConsole, 10); // 10 = Vert
        gotoxy(38, 16); printf("[Astuce : Appuyez sur TAB pour afficher/masquer]");

        // --- AFFICHAGE DE L'AVERTISSEMENT EN ROUGE ---
        // Ligne 17 : Message fixe d'avertissement
        SetConsoleTextAttribute(hConsole, 12); // 12 = Rouge vif
        gotoxy(38, 17); printf("Avertissement : vous n'avez que 3 tentatives");

        // On remet la couleur d'origine (Bleu clair) pour la suite
        SetConsoleTextAttribute(hConsole, 11); // 11 = Bleu clair
        // ----------------------------------------------

        // Saisie du login
        saisieSecurisee(login, 20, 69, 9, 0, 0);

        // Saisie du mot de passe
        saisieSecurisee(password, 8, 75, 11, 1, 0);

        if (strcmp(login, correct_login) == 0 && strcmp(password, correct_password) == 0) {
            // Nettoyage de toute la zone de texte du bas en cas de reussite
            gotoxy(38, 15); printf("                                                 ");
            gotoxy(38, 16); printf("                                                 ");
            gotoxy(38, 17); printf("                                                 ");

            // Affichage du succes un peu plus bas (ligne 19)
            gotoxy(38, 19); printf("Connexion reussie !\n");
            gotoxy(38, 20); printf("Bienvenue dans le systeme de gestion de stock.\n");
            getch();
            PRESENTATION();
            menu_general();
            return 0;
        }
        else
        {
            // Ligne 19 : Message d'erreur temporaire en cas de mauvaise saisie
            gotoxy(38, 19); printf("Erreur : login ou mot de passe incorrect.\n");
            getch();

            // Nettoyage de la ligne d'erreur et des zones de saisie pour recommencer
            gotoxy(38, 19); printf("                                                 ");
            gotoxy(69, 9);  printf("                    ");
            gotoxy(75, 11); printf("        ");

            tentatives++;
        }
    }

    // Écran de blocage final si les 3 tentatives sont epuisees
    system("color 0C");
    system("cls");
    gotoxy(38, 10); printf("╔══════════════════════════════════════════════════════╗");
    gotoxy(38, 11); printf("║   Acces bloque apres 3 tentatives echouees.          ║");
    gotoxy(38, 12); printf("╚══════════════════════════════════════════════════════╝");
    getch();

    return 1;

return 0;
}
