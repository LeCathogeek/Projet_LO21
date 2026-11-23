// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#include "projet_lo21_library.h"

/*
* Cette fonction permet de demander à un utilisateur d'entrer un entier pour l'utiliser dans le programme.
* --------------------------------------------------------------------------------------------------------
* @return -> short, l'entier que l'utilisateur a entré.
*/
void ask_user_short(short* value, short borne_inf, short borne_sup) {
    do {
        char* buffer = malloc(sizeof(char) * 5);
        char buffer_size = 0;
        do {
            buffer[buffer_size] = getchar();
            buffer_size++;
        } while (buffer[buffer_size - 1] != '\n' && buffer_size < 4);
        buffer[buffer_size] = '\0';
        *value = strtod(buffer, NULL);
        free(buffer);
        if (*value < borne_inf && borne_sup < *value) {
            printf("Attention ! Valeur incorrecte.\n Veuillez entrer une valeur comprise entre %d et %d s'il vous plait.\n", borne_inf, borne_sup);
        }
    } while (*value < borne_inf && borne_sup < *value);
}

/*
* Cette fonction permet d'initialiser une liste de bits suivant un paradigme itératif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> ListeBits, une liste de bits initialisée.
*/
ListeBits initialize_bits_iterative(short longIndiv) {
    Individu a_retourner;
    a_retourner.longIndiv = longIndiv;
    ListeBits la_liste_de_bits = (ListeBits) malloc(sizeof(ListeBits));
    Element last_element = (Element) malloc(sizeof(Element));
    last_element.value = rand() % 2;
    last_element.next = NULL;
    Element current = (Element) malloc(sizeof(Element));
    for (int i = 0; i < (longIndiv - 1); i++) {
        current.value = rand() % 2;
        current.next = &last_element;
        last_element = current;
    }
    la_liste_de_bits = &last_element;
    a_retourner.liste = la_liste_de_bits;
    free(current);
    free(last_element);
    return a_retourner;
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
        ListeBits la_liste_de_bits = (ListeBits) malloc(sizeof(ListeBits));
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
    ListeBits current = malloc(sizeof(ListeBits));
    current = liste_bits;
    char valeur = 0;
    while (current->next != NULL) {
        valeur = current->value;
        resultat += valeur * pow(2, puissance_actuelle);
        puissance_actuelle++;
        current = current->next;
    }
    free(current);
    return resultat;
}

/*
* Cette fonction permet de croiser deux listes de bits, bits à bits avec une 
* certaine probabilité passée en paramètre.
* --------------------------------------------------------------------------
* @param liste_1 -> ListeBits, pointeur sur la première liste de bits que l'on cherche à croiser avec l'autre.
* @param liste_2 -> ListeBits, pointeur sur la deuxième liste de bits que l'on cherche à croiser avec l'autre.
* @param pCroise -> float, la probabilité que les bits des deux paramètres passées soient intervertis.
* @return -> void
*/
void croisement_de_listes(ListeBits liste_1, ListeBits liste_2, float pCroise) {
    Element current_1 = (Element) malloc(sizeof(Element));
    current_1 = (*liste_1);
    Element current_2 = (Element) malloc(sizeof(Element));
    current_2 = (*liste_2);
    Bit tmp;
    while (current_1 != NULL) {
        if (((rand() % 10000)/ 10000.0) < pCroise) {
            tmp = current_1.value;
            current_1.value = current_2.value;
            current_2.value = current_1.value;
        }
        current_1 = current_1.next;
        current_2 = current_1.next;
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
    Population a_retourner = (Population) malloc(sizeof(Population));
    IndividuChaine nouvel_individu_chaine;
    Individu nouvel_individu;
    Individu ancien_individu = (Individu) malloc(sizeof(Individu));
    ancien_individu.longIndiv = longIndiv;
    ancien_individu.liste = initialize_bits_iterative(ancien_individu.longIndiv);
    IndividuChaine ancien_individu_chaine = (IndividuChaine) malloc(sizeof(IndividuChaine));
    ancien_individu_chaine.next = NULL;
    ancien_individu_chaine.individu = ancien_individu;
    for (int i = 0; i < taille_population; i++) {
        nouvel_individu = (Individu) malloc(sizeof(Individu));
        nouvel_individu.longIndiv = longIndiv;
        nouvel_individu.liste = initialize_bits_iterative(longIndiv);
        nouvel_individu_chaine = (IndividuChaine) malloc(sizeof(IndividuChaine));
        nouvel_individu_chaine.individu = nouvel_individu;
        nouvel_individu_chaine.next = ancien_individu_chaine;
        ancien_individu = nouvel_individu;
        ancien_individu_chaine = nouvel_individu_chaine;
    }
    a_retourner = (*nouvel_individu_chaine);
    return a_retourner;
}

/*
* Cette procédure permet de trier en utilisant l'algorithme de QuickSort une population
* par qualité décroissante.
* --------------------------------------------------------------------------------------
* @param a_trier -> Population, la population que l'on souhaite trier
* @return -> void
*/
void tri_population(Population a_trier) {

}

/*
* Cette procédure permet de garder uniquement les meilleurs individus d'une population
* en recopiant les t_select premiers individus de la population dans le reste de la liste.
* ----------------------------------------------------------------------------------------
* @param a_analyser -> Population, la population que l'on souhaite modifier
* @param t_select -> short, le nombre d'individus que l'on souhaite prendre au début et recopier.
* @return -> void
*/
void select_meilleurs(Population a_modifier, short t_select) {

}

/*
* Cette fonction permet de générer une nouvelle population en croisant
* deux à deux des individus pris au hasard parmi les parents.
* ---------------------------------------------------------------------
* @param parents -> Population, la population que l'on souhaite utiliser comme parents.
* @param taillePopulation -> short, la taille de la population de la simulation.
* @return -> Population, la nouvelle génération d'enfants.
*/
Population nouvelle_generation(Population parents, short taillePopulation) {
    while (parents != NULL) {

    }
}