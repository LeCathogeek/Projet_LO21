// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#ifndef PROJET_LO21_LIBRARY_H
#define PROJET_LO21_LIBRARY_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef unsigned char Bit;

typedef struct elem {
    Bit value;
    struct elem* next;
} Element;

typedef Bit* ListeBits;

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
* Cette fonction permet de demander à un utilisateur d'entrer un entier pour l'utiliser dans le programme.
* --------------------------------------------------------------------------------------------------------
* @return -> short, l'entier que l'utilisateur a entré.
*/
void ask_user_short(short* value, short borne_sup, short borne_inf);

/*
* Cette fonction permet d'initialiser la liste de bits d'un individu suivant un paradigme itératif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> Individu, un individu avec ses bits initialisés.
*/
Individu initialize_bits_iterative(short longIndiv);

/*
* Cette fonction permet d'initialiser la liste de bits d'un individu suivant un paradigme récursif.
* -------------------------------------------------------------------------------------------------
* @param longIndiv -> short, le nombre de bits désirés pour l'individu.
* @return -> Individu, un individu avec ses bits initialisés.
*/
Individu initialize_bits_recursive(short longIndiv);

/*
* Cette fonction permet de décoder une liste de bits et de donner la valeur entière correspondante.
* -------------------------------------------------------------------------------------------------
* @param liste_bits -> ListeBits, la liste de bits que l'on cherche à décoder.
* @return -> int, la valeur entière correspondant à la liste de bits passée en paramètre.
*/
int decode_bits(ListeBits liste_bits);

/*
* Cette fonction permet de croiser deux listes de bits, bits à bits avec une 
* certaine probabilité passée en paramètre et de retourner la liste croisée.
* --------------------------------------------------------------------------
* @param liste_1 -> ListeBits, pointeur sur la première liste de bits que l'on cherche à croiser avec l'autre.
* @param liste_2 -> ListeBits, pointeur sur la deuxième liste de bits que l'on cherche à croiser avec l'autre.
* @param pCroise -> float, la probabilité que les bits des deux paramètres passées soient intervertis.
* @return -> Liste
*/
ListeBits croisement_de_listes(ListeBits liste_1, ListeBits liste_2, float pCroise);

/*
* Cette fonction permet grâce à la fonction donnée dans l'énoncé, de calculer la qualité d'un individu.
* -----------------------------------------------------------------------------------------------------
* @param individu -> Individu, l'individu dont on cherche à évaluer la qualité.
* @return -> float, la valeur flottante représentant la qualité de l'individu.
*/
float calcul_qualite_individu(Individu individu);

/*
* Cette fonction permet d'initialiser une population d'individus de manière aléatoire.
* ------------------------------------------------------------------------------------
* @param taille_population -> short, le nombre d'individus que l'on souhaite dans la population.
* @return -> Population, la population initialisée de manière aléatoire avec ses individus.
*/
Population initialize_population(short taille_population);
#endif
