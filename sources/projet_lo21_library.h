// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#ifndef PROJET_LO21_LIBRARY_H
#define PROJET_LO21_LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef unsigned char Bit;

typedef struct elem {
    Bit value;
    struct elem* next;
} Element;

typedef Element* ListeBits;

typedef struct individu {
    short longIndiv;
    ListeBits liste;
} Individu;

typedef struct individu_chaine {
    Individu individu;
    struct individu_chaine* next;
} IndividuChaine;

typedef IndividuChaine* Population;

/*
* Cette procédure permet de demander à un utilisateur d'entrer un entier pour l'utiliser dans le programme.
* --------------------------------------------------------------------------------------------------------
* @param value -> short*, un pointeur vers la valeur que l'on souhaite modifier avec l'entrée utilisateur.
* @param borne_inf -> short, la borne inférieure de la valeur possible.
* @param borne_sup -> short, la borne supérieure de la valeur possible.
* @return -> void
*/
void ask_user_short(short* value, short borne_inf, short borne_sup);

/*
* Cette fonction permet d'initialiser une liste de bits suivant un paradigme itératif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> ListeBits, une liste de bits initialisée.
*/
ListeBits initialize_bits_iterative(short longIndiv);

/*
* Cette fonction permet d'initialiser une liste de bits suivant un paradigme récursif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> ListeBits, une liste de bits initialisée.
*/
ListeBits initialize_bits_recursive(short longIndiv);

/*
* Cette fonction permet de décoder une liste de bits et de donner la valeur entière correspondante.
* -------------------------------------------------------------------------------------------------
* @param liste_bits -> ListeBits, la liste de bits que l'on cherche à décoder.
* @return -> int, la valeur entière correspondant à la liste de bits passée en paramètre.
*/
int decode_bits(ListeBits liste_bits);

/*
* Cette procédure permet de croiser deux listes de bits, bits à bits avec une 
* certaine probabilité passée en paramètre.
* --------------------------------------------------------------------------
* @param liste_1 -> ListeBits, pointeur sur la première liste de bits que l'on cherche à croiser avec l'autre.
* @param liste_2 -> ListeBits, pointeur sur la deuxième liste de bits que l'on cherche à croiser avec l'autre.
* @param pCroise -> float, la probabilité que les bits des deux paramètres passées soient intervertis.
* @return -> void
*/
void croisement_de_listes(ListeBits liste_1, ListeBits liste_2, float pCroise);

/*
* Cette fonction permet grâce à la fonction donnée dans l'énoncé, de calculer la qualité d'un individu.
* -----------------------------------------------------------------------------------------------------
* @param individu -> Individu, l'individu dont on cherche à évaluer la qualité.
* @param used_function -> char, une valeur changeant suivant la fonction de calcul de qualité que l'on
* souhaite utiliser (1 pour f1 et 2 pour f2).
* @return -> float, la valeur flottante représentant la qualité de l'individu.
*/
float calcul_qualite_individu(Individu individu, char used_function);

/*
* Cette fonction permet d'initialiser une population d'individus de manière aléatoire.
* ------------------------------------------------------------------------------------
* @param taille_population -> short, le nombre d'individus que l'on souhaite dans la population.
* @param longIndiv -> short, la longueur de la liste de bits d'un individu.
* @return -> Population, la population initialisée de manière aléatoire avec ses individus.
*/
Population initialize_population(short taille_population, short longIndiv);

/*
* Cette fonction permet de trier en utilisant l'algorithme de QuickSort une population
* par qualité décroissante.
* --------------------------------------------------------------------------------------
* @param a_trier -> Population, la population que l'on souhaite trier
* @param taillePopulation -> short, la taille de la population à trier
* @param fonctionUtilisee -> short, le code de la fonction utilisée pour la qualité
* @return -> Population, la population triée
*/
Population tri_population(Population a_trier, short taillePopulation, short fonctionUtilisee);

/*
* Cette procédure permet de garder uniquement les meilleurs individus d'une population
* en recopiant les t_select premiers individus de la population dans le reste de la liste.
* ----------------------------------------------------------------------------------------
* @param a_analyser -> Population, la population que l'on souhaite modifier
* @param nombre_select -> short, le nombre d'individus que l'on souhaite prendre au début et recopier.
* @param longIndiv -> short, la longueur d'un individu
* @return -> void
*/
void select_meilleurs(Population a_modifier, short nombre_select, short longIndiv);

/*
* Cette fonction permet de savoir si tous les couples se sont mélangés.
* ---------------------------------------------------------------------
* @param tableau_disponibilites -> int* le tableau de disponibilités de nos individus.
* @param longueurTableau -> la longueur du tableau
* @return -> int, le nombre d'individus restants à mélanger.
*/
int check_couples(int* tableau_disponibilites, int longueurTableau);

/*
* Cette procédure permet de générer une nouvelle population en croisant
* deux à deux des individus pris au hasard parmi les parents.
* ---------------------------------------------------------------------
* @param parents -> Population, la population que l'on souhaite utiliser comme parents.
* @param taillePopulation -> short, la taille de la population de la simulation.
* @param pCroise -> float, la probabilité que l'on intervertisse les deux listes
* @return -> void
*/
void nouvelle_generation(Population parents, short taillePopulation, float pCroise);
#endif
