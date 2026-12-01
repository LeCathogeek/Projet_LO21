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
    // Initialisation des variables nécessaires
    int ok = 0;
    char buffer[32];
    long saisie;
    char* fin;

    // Boucle principale qu'on ne quitte que si l'entrée utilisateur est satisfaisante.
    do {

        // Vérification des éventuelles erreurs étranges
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Il y a eu un probleme lors de la lecture.");
            //Dans ce cas on laisse une valeur par défaut.
            *value = 20;
            return;
        }

        // On convertit l'entrée utilisateur en entier si possible.
        saisie = strtol(buffer, &fin, 10);
        if (fin == buffer || *fin != '\n') {
            printf("Veuillez entrer un nombre entier.\n");
        }
        else {

            // On s'assure que la valeur entrée est bien comprise entre les bornes passées en paramètre.
            if ((saisie < borne_inf) || (saisie > borne_sup)) {
                printf("Valeur incorrecte. Entrez un nombre compris entre %d et %d.\n", borne_inf, borne_sup);
            }
            else {

                // Si c'est le cas on enregistre la valeur et on sort de la boucle.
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

    // On initialise une nouvelle liste vide
    ListeBits la_liste_de_bits = NULL;

    // On initialise longIndiv nouveaux bits.
    for (int i = 0; i < longIndiv; i++) {
        ListeBits current = (ListeBits) malloc(sizeof(Element));

        // On détermine la valeur du bit aléatoirement.
        current->value = rand() % 2;

        // Le prochain bit devient celui défini précédemment.
        current->next = la_liste_de_bits;
        la_liste_de_bits = current;
    }

    // On renvoie le dernier bit créé.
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

        // Cas trivial : on est à la fin de la liste chaînée, donc on met le dernier pointeur à NULL.
        return NULL;
    }
    else {

        // Cas général : On initialise un nouvel élément, avec une valeur aléatoire.
        ListeBits la_liste_de_bits = (ListeBits) malloc(sizeof(Element));
        la_liste_de_bits->value = rand() % 2;

        // On apelle récursivement son prochain.
        la_liste_de_bits->next = initialize_bits_recursive(longIndiv - 1);

        // Et on termine en renvoyant la liste de bits ainsi obtenue.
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
    
    // On initialise les variables nécessaires.
    int resultat = 0;
    short puissance_actuelle = 0;
    ListeBits current = liste_bits;
    char valeur = 0;

    // On utilise notre boucle pour parcourir tous les bits d'une liste.
    while (current != NULL) {
        valeur = current->value;

        // On ajoute au résultat final chaque bit élevé à la puissance de 2 correspondante.
        resultat += valeur * pow(2, puissance_actuelle);
        puissance_actuelle++;

        // On continue de parcourir notre liste chaînée.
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

    // On copie les pointeurs de nos deux listes à croiser.
    ListeBits current_1 = liste_1;
    ListeBits current_2 = liste_2;

    // On créé la variable de copie temporaire nécessaire à l'interversion.
    Bit tmp;

    // On parcourt l'entièreté des deux listes (même si la condition d'arrêt de la boucle n'en nécessite qu'une seule).
    while (current_1 != NULL) {

        // Si le nombre aléatoire tiré est inférieur à la probabilité définié, on intervertit les deux bits.
        if (((rand() % 10000)/ 10000.0) < pCroise) {
            tmp = current_1->value;
            current_1->value = current_2->value;
            current_2->value = tmp;
        }

        // On poursuit dans notre parcours de la liste.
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

    // On définit les constantes définies dans l'énoncé qui nous seront utiles pour le calcul de la qualité.
    float A = 0.1;
    short B = 5;
    short longIndiv = 16;

    // Dans le cas de la fonction f1, ces valeurs doivent changer.
    if (used_function == 1) {
        A = -1;
        B = 1;
        longIndiv = 8;
    }

    // On enregistre dans la variable x, la valeur d'un individu une fois que ces bits ont été décodés.
    int x = decode_bits(individu.liste);

    // On utilise ensuite la formule donnée dans l'énoncé pour calculer X,
    // un nouveau nombre nécessaurepour obtenir la qualité de l'individu.
    float X = (x / pow(2, longIndiv))* (B - A) + A;

    // Dans le cas de f1 on utilise la fonction x^2, tandis que dans le cas de f2 on utilise le logarithme népérien.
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

    // Afin de conserver une trace de la population conçue, on utilise la fonction printf.
    printf("Initialisation de la population...\n\n");
    Population a_retourner = NULL;

    // On fait tourner cette boucle pour chaque individu de la population.
    for (int i = 0; i < taille_population; i++) {

        // On affiche le numéro de l'individu en cours de création.
        printf("Creation de l'individu n°%d.\n", (i+1));

        // On alloue de l'espace mémoire pour cet individu et on l'initialise avec une
        // des deux fonctions de création d'individu précédemment créées. 
        Population current = (Population) malloc(sizeof(IndividuChaine));
        current->individu.longIndiv = longIndiv;
        current->individu.liste = initialize_bits_iterative(current->individu.longIndiv);

        // On place notre individu dans la population en faisant pointer son adresse du suivant sur la population
        // déjà existante.
        current->next = a_retourner;

        // On affiche la valeur des bits de l'individu pour conserver une trace.
        printf("Resultat de ses bits : %d\n", decode_bits(current->individu.liste));
        a_retourner = current;
    }

    // On renvoie notre population nouvellement créée.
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

    // S'il est possible de trier la population (pas de valeur NULL ou de taille trop petite) on exécute le cas général.
    if (taillePopulation > 1 && a_trier != NULL && a_trier->next != NULL) {

        // On initialise certaines variables nécessaires au tri.
        Population avant = NULL;
        Population apres = NULL;
        Population suivant = NULL;
        Population a_trier_copie = a_trier;
        short nombre_avant = 0;
        short nombre_apres = 0; 

        // On calcul la qualité du premier individu de la liste autour duquel les autres individus seront triés.
        float valeur_pivot = calcul_qualite_individu(a_trier->individu, fonctionUtilisee);

        // On enregistre également ce premier individu dans une variable pour recomposer la liste triée après.
        Population pivot = a_trier;

        // On sépare le pivot de son suivant et on commence le tri à partir du deuxième élément de la liste.
        Population courant = pivot->next;
        pivot->next = NULL;
        
        // On parcourt tous les individus de notre population.
        while (courant != NULL) {
            suivant = courant->next;

            // On place les individus dont la qualité est supérieure à notre pivot dans la liste venant avant ce dernier.
            if (calcul_qualite_individu(courant->individu, fonctionUtilisee) > valeur_pivot) {
                nombre_avant++;
                courant->next = avant;
                avant = courant;
            }

            // Et on place les autres individus après le pivot.
            else {
                nombre_apres++;
                courant->next = apres;
                apres = courant;
            }
            courant = suivant;
        }

        // On applique le tri des populations sur les listes avant et apres afin de se retrouver avec des listes triées.
        avant = tri_population(avant, nombre_avant, fonctionUtilisee);
        apres = tri_population(apres, nombre_apres, fonctionUtilisee);

        // On fait en sorte que le pivot ait pour individu suivant le premier individu de la population apres.
        pivot->next = apres;

        // Si aucun individu ne se trouve dans la liste avant, on peut directement retourner le pivot.
        if (avant == NULL) {
            return pivot;
        }

        // Sinon on peut relier le dernier élément de la liste avant au pivot.
        Population avant_copie = avant;
        while (avant_copie->next != NULL) {
            avant_copie = avant_copie->next;
        }
        avant_copie->next = pivot;

        // Et on retourne la liste avant.
        return avant;
    }

    // On exécute ici le cas trivial dans le cas où il ne resterait que zéro ou un individu à trier.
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

    // On parcourt l'entièreté de la population.
    while (copie != NULL) {

        // On ne procède au changement que si on a passé les meilleurs individus (déterminés par le taux de sélection).
        if (i > (nombre_select-1)) {

            // On recherche l'individu qui remplacera l'actuel.
            Population copie_2 = a_modifier;
            go_to = i % nombre_select;
            for (int j = 0; j < go_to; j++) {
                copie_2 = copie_2->next;
            }

            // Puis on procède à la copie en remplaçant successivement les Liste de bits.
            // Le principe est un peu similaire à celui de la fonction de croisement de listes de bits,
            // bien que différent dans le résultat souhaité.
            ListeBits current_1 = copie_2->individu.liste;
            ListeBits current_2 = copie->individu.liste;
            while (current_1 != NULL) {
                current_2->value = current_1->value; 
                current_1 = current_1->next;
                current_2 = current_2->next;
            }
        }

        // On continue le parcours de notre population.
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

    // On parcourt l'entièreté de notre tableau des disponobilités de couples.
    for (int i = 0; i < longueurTableau; i++) {

        // Si un individu est marqué comme disponible, on l'ajoute au nombre d'individus restants.
        if (tableau_disponibilites[i] == 0) {
            restants++;
        }
    }
    // On peut ensuite terminer le sous-programme en renvoyant le nombre d'individus restants à mélanger. 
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

    // On commence notre sous-programme en créeant un tableau de disponibilités qui
    // enregistrera si oui ou non un individu s'est mélangé avec un autre.
    int* tableau_disponibilites = (int*) malloc(sizeof(int) * taillePopulation);
    for (int i = 0; i < taillePopulation; i++) {
        tableau_disponibilites[i] = 0;
    }

    // On enregistre dans une variable remaining le nombre d'individus restants à mettre en couple.
    int remaining = check_couples(tableau_disponibilites, taillePopulation);

    // On initialise quelques autres variables nécessaires pour faire tourner le programme.
    int position_1 = 0;
    int position_2 = 0;
    ListeBits liste_1;
    ListeBits liste_2;
    Population copie = parents;

    // Tant qu'il reste au moins deux individus (et donc que l'on peut former un couple)
    while (remaining >= 2) {

        // On choisit deux positions aléatoires.
        position_1 = rand() % taillePopulation;
        position_2 = rand() % taillePopulation;

        // Si on est tombé sur la même position on change la position_2 d'un cran (où on revient au début si on est à la fin).
        if (position_1 == position_2) {
            position_2++;
            if (position_2 == taillePopulation) {
                position_2 = 0;
            }
        }

        // Et tant qu'on n'a pas trouvé l'individu libre le plus proche de position_1 on le cherche jusqu'à le trouver.
        while (tableau_disponibilites[position_1] != 0) {
            position_1++;
            if (position_1 == taillePopulation) {
                position_1 = 0;
            }
        }

        // On note l'individu comme étant utilisé dans le tableau des disponibilités.
        tableau_disponibilites[position_1] = 1;

        // On exécute un parcours similaire mais avec position_2.
        while (tableau_disponibilites[position_2] != 0) {
            position_2++;
            if (position_2 == taillePopulation) {
                position_2 = 0;
            }
        }
        tableau_disponibilites[position_2] = 1;

        // Une fois que les deux positions désirées ont été trouvée, on peut préparer le mélange.
        copie = parents;
        int i = 0;
        int j = 0;

        // On sélectionne la liste de l'individu 1.
        while (i < position_1) {
            copie = copie->next;
            i++;
        }
        liste_1 = copie->individu.liste;

        // Et on sélectionne la liste de l'individu 2.
        copie = parents;
        while (j < position_2) {
            copie = copie->next;
            j++;ussr anthem very powerful
        }
        liste_2 = copie->individu.liste;

        // On croise ces deux listes.
        croisement_de_listes(liste_1, liste_2, pCroise);

        // Et on réactualise la valeur de la variable remaining.
        remaining = check_couples(tableau_disponibilites, taillePopulation);
    }

    // Il ne faut pas oublier de libérer la mémoire allouée pour tableau_disponibilites.
    free(tableau_disponibilites);
}