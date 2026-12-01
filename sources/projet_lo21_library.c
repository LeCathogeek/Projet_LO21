// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#include "projet_lo21_library.h"

/*
* Cette procédure permet de demander à un utilisateur d'entrer un entier pour l'utiliser dans le programme.
* --------------------------------------------------------------------------------------------------------
* @param value -> short*, un pointeur vers la valeur que l'on souhaite modifier avec l'entrée utilisateur.
* @param borne_inf -> short, la borne inférieure de la valeur possible.
* @param borne_sup -> short, la borne supérieure de la valeur possible.
* @return -> void
*/
void ask_user_short(short* value, short borne_inf, short borne_sup) {
    int ok = 0;
    char buffer[32];
    long saisie;
    char* fin;
    do {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Il y a eu un probleme lors de la lecture.");
        }
        saisie = strtol(buffer, &fin, 10);
        if (fin == buffer || *fin != '\n') {
            printf("Veuillez entrer un nombre entier.\n");
        }
        else {
            if ((saisie < borne_inf) || (saisie > borne_sup)) {
                printf("Valeur incorrecte. Entrez un nombre compris entre %d et %d.\n", borne_inf, borne_sup);
            }
            else {
                *value = (short) saisie;
                ok = 1;
            }
        }
    } while (ok == 0);
}

/*
* Cette fonction permet d'initialiser une liste de bits suivant un paradigme itératif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> ListeBits, une liste de bits initialisée.
*/
ListeBits initialize_bits_iterative(short longIndiv) {
    ListeBits la_liste_de_bits = NULL;
    for (int i = 0; i < longIndiv; i++) {
        ListeBits current = (ListeBits) malloc(sizeof(Element));
        current->value = rand() % 2;
        current->next = la_liste_de_bits;
        la_liste_de_bits = current;
    }
    return la_liste_de_bits;
}

/*
* Cette fonction permet d'initialiser une liste de bits suivant un paradigme récursif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> ListeBits, une liste de bits initialisée.
*/
ListeBits initialize_bits_recursive(short longIndiv) {
    if (longIndiv == 0) {
        return NULL;
    }
    else {
        ListeBits la_liste_de_bits = (ListeBits) malloc(sizeof(Element));
        la_liste_de_bits->value = rand() % 2;
        la_liste_de_bits->next = initialize_bits_recursive(longIndiv - 1);
        return la_liste_de_bits;
    }
}

/*
* Cette fonction permet de décoder une liste de bits et de donner la valeur entière correspondante.
* -------------------------------------------------------------------------------------------------
* @param liste_bits -> ListeBits, la liste de bits que l'on cherche à décoder.
* @return -> int, la valeur entière correspondant à la liste de bits passée en paramètre.
*/
int decode_bits(ListeBits liste_bits) {
    int resultat = 0;
    short puissance_actuelle = 0;
    ListeBits current = liste_bits;
    char valeur = 0;
    while (current != NULL) {
        valeur = current->value;
        resultat += valeur * pow(2, puissance_actuelle);
        puissance_actuelle++;
        current = current->next;
    }
    return resultat;
}

/*
* Cette procédure permet de croiser deux listes de bits, bits à bits avec une 
* certaine probabilité passée en paramètre.
* --------------------------------------------------------------------------
* @param liste_1 -> ListeBits, pointeur sur la première liste de bits que l'on cherche à croiser avec l'autre.
* @param liste_2 -> ListeBits, pointeur sur la deuxième liste de bits que l'on cherche à croiser avec l'autre.
* @param pCroise -> float, la probabilité que les bits des deux paramètres passées soient intervertis.
* @return -> void
*/
void croisement_de_listes(ListeBits liste_1, ListeBits liste_2, float pCroise) {
    ListeBits current_1 = liste_1;
    ListeBits current_2 = liste_2;
    Bit tmp;
    while (current_1 != NULL) {
        if (((rand() % 10000)/ 10000.0) < pCroise) {
            tmp = current_1->value;
            current_1->value = current_2->value;
            current_2->value = tmp;
        }
        current_1 = current_1->next;
        current_2 = current_2->next;
    }
}

/*
* Cette fonction permet grâce à la fonction donnée dans l'énoncé, de calculer la qualité d'un individu.
* -----------------------------------------------------------------------------------------------------
* @param individu -> Individu, l'individu dont on cherche à évaluer la qualité.
* @param used_function -> char, une valeur changeant suivant la fonction de calcul de qualité que l'on
* souhaite utiliser (1 pour f1 et 2 pour f2).
* @return -> float, la valeur flottante représentant la qualité de l'individu.
*/
float calcul_qualite_individu(Individu individu, char used_function) {
    float A = 0.1;
    short B = 5;
    short longIndiv = 16;
    if (used_function == 1) {
        A = -1;
        B = 1;
        longIndiv = 8;
    }
    int x = decode_bits(individu.liste);
    float X = (x / pow(2, longIndiv))* (B - A) + A;
    if (used_function == 1) {
        return - pow(X, 2);
    }
    else {
        return - logf(X);
    }
}

/*
* Cette fonction permet d'initialiser une population d'individus de manière aléatoire.
* ------------------------------------------------------------------------------------
* @param taille_population -> short, le nombre d'individus que l'on souhaite dans la population.
* @param longIndiv -> short, la longueur de la liste de bits d'un individu.
* @return -> Population, la population initialisée de manière aléatoire avec ses individus.
*/
Population initialize_population(short taille_population, short longIndiv) {
    printf("Initialisation de la population...\n\n");
    Population a_retourner = NULL;
    for (int i = 0; i < taille_population; i++) {
        printf("Creation de l'individu n°%d.\n", (i+1));
        Population current = (Population) malloc(sizeof(IndividuChaine));
        current->individu.longIndiv = longIndiv;
        current->individu.liste = initialize_bits_iterative(current->individu.longIndiv);
        current->next = a_retourner;
        printf("Resultat de ses bits : %d\n", decode_bits(current->individu.liste));
        a_retourner = current;
    }
    return a_retourner;
}

/*
* Cette fonction permet de trier en utilisant l'algorithme de QuickSort une population
* par qualité décroissante.
* --------------------------------------------------------------------------------------
* @param a_trier -> Population, la population que l'on souhaite trier
* @param taillePopulation -> short, la taille de la population à trier
* @param fonctionUtilisee -> short, le code de la fonction utilisée pour la qualité
* @return -> Population, la population triée
*/
Population tri_population(Population a_trier, short taillePopulation, short fonctionUtilisee) {
    if (taillePopulation > 1 && a_trier != NULL && a_trier->next != NULL) {
        Population avant = NULL;
        Population apres = NULL;
        Population a_trier_copie = a_trier;
        short nombre_avant = 0;
        short nombre_apres = 0;
        float valeur_pivot = calcul_qualite_individu(a_trier->individu, fonctionUtilisee);
        Population pivot = a_trier;
        Population courant = pivot->next;
        pivot->next = NULL;
        Population suivant = NULL;
        while (courant != NULL) {
            suivant = courant->next;
            if (calcul_qualite_individu(courant->individu, fonctionUtilisee) > valeur_pivot) {
                nombre_avant++;
                courant->next = avant;
                avant = courant;
            }
            else {
                nombre_apres++;
                courant->next = apres;
                apres = courant;
            }
            courant = suivant;
        }
        avant = tri_population(avant, nombre_avant, fonctionUtilisee);
        apres = tri_population(apres, nombre_apres, fonctionUtilisee);
        pivot->next = apres;
        if (avant == NULL) {
            return pivot;
        }
        Population avant_copie = avant;
        while (avant_copie->next != NULL) {
            avant_copie = avant_copie->next;
        }
        avant_copie->next = pivot;
        return avant;
    }
    return a_trier;
}

/*
* Cette procédure permet de garder uniquement les meilleurs individus d'une population
* en recopiant les t_select premiers individus de la population dans le reste de la liste.
* ----------------------------------------------------------------------------------------
* @param a_analyser -> Population, la population que l'on souhaite modifier
* @param nombre_select -> short, le nombre d'individus que l'on souhaite prendre au début et recopier.
* @param longIndiv -> short, la longueur d'un individu
* @return -> void
*/
void select_meilleurs(Population a_modifier, short nombre_select, short longIndiv) {
    // On garde en mémoire le pointeur vers le début de la population.
    Population copie = a_modifier;

    // On utilise i comme variable pour mémoriser notre position dans la liste.
    int i = 0;

    // On utilise go_to pour déterminer la position où venir chercher la liste qui remplacera l'actuelle s'il faut remplacer.
    int go_to = 0;

    // Parcours de la population
    while (copie != NULL) {

        // On ne procède au changement que si on a passé les meilleurs (déterminés par le taux de sélection)
        if (i > (nombre_select-1)) {

            // On recherche l'individu qui remplacera l'actuel
            Population copie_2 = a_modifier;
            go_to = i % nombre_select;
            for (int j = 0; j < go_to; j++) {
                copie_2 = copie_2->next;
            }

            // Puis on procède à la copie en remplaçant successivement les Liste de bits.
            ListeBits current_1 = copie_2->individu.liste;
            ListeBits current_2 = copie->individu.liste;
            while (current_1 != NULL) {
                current_2->value = current_1->value; 
                current_1 = current_1->next;
                current_2 = current_2->next;
            }
        }
        copie = copie->next;
        i++;
    }
}

/*
* Cette fonction permet de savoir si tous les couples se sont mélangés.
* ---------------------------------------------------------------------
* @param tableau_disponibilites -> int* le tableau de disponibilités de nos individus.
* @param longueurTableau -> la longueur du tableau
* @return -> int, le nombre d'individus restants à mélanger.
*/
int check_couples(int* tableau_disponibilites, int longueurTableau) {
    int restants = 0;
    for (int i = 0; i < longueurTableau; i++) {
        if (tableau_disponibilites[i] == 0) {
            restants++;
        }
    }
    if (longueurTableau % 2 == 1) {
        restants++;
    }
    return restants;
}

/*
* Cette procédure permet de générer une nouvelle population en croisant
* deux à deux des individus pris au hasard parmi les parents.
* ---------------------------------------------------------------------
* @param parents -> Population, la population que l'on souhaite utiliser comme parents.
* @param taillePopulation -> short, la taille de la population de la simulation.
* @param pCroise -> float, la probabilité que l'on intervertisse les deux listes
* @return -> void
*/
void nouvelle_generation(Population parents, short taillePopulation, float pCroise) {
    int* tableau_disponibilites = (int*) malloc(sizeof(int) * taillePopulation);
    for (int i = 0; i < taillePopulation; i++) {
        tableau_disponibilites[i] = 0;
    }
    int remaining = check_couples(tableau_disponibilites, taillePopulation);
    int position_1 = 0;
    int position_2 = 0;
    ListeBits liste_1;
    ListeBits liste_2;
    Population copie = parents;
    while (remaining >= 2) {
        position_1 = rand() % taillePopulation;
        position_2 = rand() % taillePopulation;
        if (position_1 == position_2) {
            position_2++;
            if (position_2 == taillePopulation) {
                position_2 = 0;
            }
        }
        while (tableau_disponibilites[position_1] != 0) {
            position_1++;
            if (position_1 == taillePopulation) {
                position_1 = 0;
            }
        }
        tableau_disponibilites[position_1] = 1;
        while (tableau_disponibilites[position_2] != 0) {
            position_2++;
            if (position_2 == taillePopulation) {
                position_2 = 0;
            }
        }
        tableau_disponibilites[position_2] = 1;
        copie = parents;
        int i = 0;
        int j = 0;
        while (i < position_1) {
            copie = copie->next;
            i++;
        }
        liste_1 = copie->individu.liste;
        copie = parents;
        while (j < position_2) {
            copie = copie->next;
            j++;
        }
        liste_2 = copie->individu.liste;
        croisement_de_listes(liste_1, liste_2, pCroise);
        remaining = check_couples(tableau_disponibilites, taillePopulation);
    }
    free(tableau_disponibilites);
}