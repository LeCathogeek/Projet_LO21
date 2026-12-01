// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#include "projet_lo21_library.h"

int main(int argc, char** argv) {

    // Initialisation des nombres aléatoires et message de bienvenue.
    srand(time(NULL));
    printf("Bonjour et bienvenue dans ce super programme du projet de LO21 !\n");

    const float pCroise = 0.5;

    // Enregistrement des variables pour la simulation
    // La taille de la population
    printf("Veuillez entrer la taille de la population desiree pour cette simulation (entier compris entre 20 et 200) : \n");
    short taille_population = 20;
    ask_user_short(&taille_population, 20, 200);
    printf("Taille de la population : %d\n\n", taille_population);

    // Le nombre de générations
    printf("Veuillez entrer le nombre de generations desire pour cette simulation (entier compris entre 20 et 200) : \n");
    short nombre_generations = 20;
    ask_user_short(&nombre_generations, 20, 200);
    printf("Nombre de generations : %d\n\n", nombre_generations);

    // Le taux de selection
    printf("Veuillez entrer le taux de selection desire pour cette simulation (entier compris entre 10 et 90) : \n");
    short tSelect = 10;
    ask_user_short(&tSelect, 10, 90);
    printf("Taux de selection : %d\n\n", tSelect);
    
    // Calcul du nombre d'individus à sélectionner
    short nb_a_selectionner = (taille_population * tSelect) / 100;

    // La fonction de calcul à utiliser
    printf("Veuillez entrer la fonction de calcul que vous souhaitez utiliser : \n");
    short fonction = 1;
    short longIndiv = 8;
    ask_user_short(&fonction, 1, 2);
    // On change la longueur de la liste de Bits d'un individu en fonction de la fonction de calcul de qualité utilisée.
    if (fonction == 2) {
        longIndiv = 16;
    }
    printf("Fonction choisie : f%d\n\n", fonction);

    // Implémentation de l'algorithme donné dans l'énoncé
    Population ma_population = initialize_population(taille_population, longIndiv);
    for (int i = 0; i < nombre_generations; i++) {
        nouvelle_generation(ma_population, taille_population, pCroise);
        ma_population = tri_population(ma_population, taille_population, fonction);
        select_meilleurs(ma_population, nb_a_selectionner, longIndiv);
    }

    // Message de fin affichant la valeur du meilleur individu et sa qualité.
    printf("Apres %d generations, le meilleur individu selectionne a ces caractéristiques : \n", nombre_generations);
    printf(" - Valeur de l'individu : %d\n", decode_bits(ma_population->individu.liste));
    printf(" - Qualite de l'individu : %.2f\n", calcul_qualite_individu(ma_population->individu, fonction));

    // Il ne faut pas oublier de libérer la mémoire allouée pour la population et les listes de bits.
    ListeBits copie;
    Population copie_2;

    // On parcourt l'entièreté de notre population et on libère les individus un à un.
    while (ma_population != NULL) {
        copie_2 = ma_population->next;

        // Pour chaque individu, on libère sa liste de bits.
        while (ma_population->individu.liste != NULL) {
            copie = ma_population->individu.liste->next;
            free(ma_population->individu.liste);
            ma_population->individu.liste = copie;
        }
        free(ma_population);
        ma_population = copie_2;
    }

    // On affiche un message pour certifier que le programme est terminé et on renvoie le code de sortie approprié.
    printf("\nBonne journée ! Au revoir !\n");
    return 0;
}
