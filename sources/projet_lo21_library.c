// Créé le mercredi 11 novembre 2026 par Étienne Pacault
#include "projet_lo21_library.h"

/*
* Cette fonction permet de demander à un utilisateur d'entrer un entier pour l'utiliser dans le programme.
* --------------------------------------------------------------------------------------------------------
* @return -> short, l'entier que l'utilisateur a entré.
*/
void ask_user_short(short* value, short borne_sup, short borne_inf) {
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