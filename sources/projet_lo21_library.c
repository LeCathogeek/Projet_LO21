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
* Cette fonction permet d'initialiser la liste de bits d'un individu suivant un paradigme itératif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> Individu, un individu avec ses bits initialisés.
*/
Individu initialize_bits_iterative(short longIndiv) {
    Individu a_retourner;
    ListeBits la_liste_de_bits;
    Element *current = (Element*) malloc(sizeof(Element)); 
    current->value = rand() % 2;
    current->next = NULL;
    Element *last = (Element*) malloc(sizeof(Element));
    for (int i = 0; i < longIndiv ; i++) {
        *last = *current;
        current->value = rand() % 2;
        current->next = last;
    }
    la_liste_de_bits = current;
    a_retourner.longIndiv = longIndiv;
    a_retourner.liste = la_liste_de_bits;
    return a_retourner;
}

/*
* Cette fonction permet d'initialiser la liste de bits d'un individu suivant un paradigme récursif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> Individu, un individu avec ses bits initialisés.
*/
Individu initialize_bits_recursive(short longIndiv) {

}

/*
* Cette fonction permet de décoder une liste de bits et de donner la valeur entière correspondante.
* -------------------------------------------------------------------------------------------------
* @param liste_bits -> ListeBits, la liste de bits que l'on cherche à décoder.
* @return -> int, la valeur entière correspondant à la liste de bits passée en paramètre.
*/
int decode_bits(ListeBits liste_bits) {
    ListeBits current = malloc(sizeof(ListeBits));
    while (current->next) {

    }
    return 0;
}

/*
* Cette fonction permet de croiser deux listes de bits, bits à bits avec une 
* certaine probabilité passée en paramètre et de retourner la liste croisée.
* --------------------------------------------------------------------------
* @param liste_1 -> ListeBits, pointeur sur la première liste de bits que l'on cherche à croiser avec l'autre.
* @param liste_2 -> ListeBits, pointeur sur la deuxième liste de bits que l'on cherche à croiser avec l'autre.
* @param pCroise -> float, la probabilité que les bits des deux paramètres passées soient intervertis.
* @return -> Liste
*/
ListeBits croisement_de_listes(ListeBits liste_1, ListeBits liste_2, float pCroise) {
    return NULL;
}

/*
* Cette fonction permet grâce à la fonction donnée dans l'énoncé, de calculer la qualité d'un individu.
* -----------------------------------------------------------------------------------------------------
* @param individu -> Individu, l'individu dont on cherche à évaluer la qualité.
* @return -> float, la valeur flottante représentant la qualité de l'individu.
*/
float calcul_qualite_individu(Individu individu) {
    return 0.0;
}

/*
* Cette fonction permet d'initialiser une population d'individus de manière aléatoire.
* ------------------------------------------------------------------------------------
* @param taille_population -> short, le nombre d'individus que l'on souhaite dans la population.
* @return -> Population, la population initialisée de manière aléatoire avec ses individus.
*/
Population initialize_population(short taille_population) {
    return NULL;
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
* @return -> Population, la nouvelle génération d'enfants.
*/
Population nouvelle_generation(Population parents) {

}