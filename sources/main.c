// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#include "projet_lo21_library.h"

int main(int argc, char** argv) {
    printf("Bonjour et bienvenue dans ce super programme du projet de LO21 !\n");
    printf("Veuillez entrer la taille de la population desiree pour cette simulation (entier compris entre 20 et 200) : \n");
    short taille_population = 0;
    ask_user_short(&taille_population, 20, 200);
    printf("Veuillez entrer le nombre de generations desire pour cette simulation (entier compris entre 20 et 200) : \n");
    short nombre_generations = 0;
    ask_user_short(&nombre_generations, 20, 200);
    Population ma_population = initialize_population(taille_population);
    for (int i = 0; i < nombre_generations; i++) {

    }
    printf("Bonne journée ! Au revoir !\n");
    return 0;
}
