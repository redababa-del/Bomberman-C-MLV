#include <stdlib.h>
#include "bonus.h"

/* Applique l'effet d'un bonus au joueur, en respectant les limites. */
static void appliquer_bonus(Joueur *j, TypeBonus type)
{
    if (type == BONUS_BOMBE && j->bombes_max < BOMBES_MAX) {
        j->bombes_max++;
    } else if (type == BONUS_FLAMME && j->portee < PORTEE_MAX) {
        j->portee++;
    } else if (type == BONUS_PATINS) {
        j->delai_pas_ms -= PAS_PATINS_MS;
        if (j->delai_pas_ms < DELAI_PAS_MIN_MS)
            j->delai_pas_ms = DELAI_PAS_MIN_MS;
    }
}

/* Met tous les bonus du tableau à l'état inactif. */
void bonus_init(Bonus bonus[])
{
    int i;

    for (i = 0; i < MAX_BONUS; i++)
        bonus[i].actif = 0;
}

/* Tire au sort si un bonus apparaît à la position donnée et le crée. */
void bonus_tirer(Bonus bonus[], int ligne, int colonne)
{
    int i;

    if (rand() % PROBA_BONUS != 0)
        return;
    for (i = 0; i < MAX_BONUS; i++) {
        if (!bonus[i].actif) {
            bonus[i].ligne = ligne;
            bonus[i].colonne = colonne;
            /* BONUS_BOMBE, BONUS_FLAMME, BONUS_PATINS se suivent dans l'enum */
            bonus[i].type = (TypeBonus)(BONUS_BOMBE + rand() % 3);
            bonus[i].actif = 1;
            return;
        }
    }
}

/* Renvoie le type du bonus actif à la position donnée, ou BONUS_AUCUN. */
TypeBonus bonus_a(const Bonus bonus[], int ligne, int colonne)
{
    int i;

    for (i = 0; i < MAX_BONUS; i++) {
        if (bonus[i].actif && bonus[i].ligne == ligne
            && bonus[i].colonne == colonne)
            return bonus[i].type;
    }
    return BONUS_AUCUN;
}

/* Si le joueur est sur un bonus actif, l'applique et le désactive.
   Renvoie 1 si un bonus a été ramassé, 0 sinon. */
int bonus_ramasser(Entites *e)
{
    int i;

    for (i = 0; i < MAX_BONUS; i++) {
        if (e->bonus[i].actif && e->bonus[i].ligne == e->joueur.ligne
            && e->bonus[i].colonne == e->joueur.colonne) {
            appliquer_bonus(&e->joueur, e->bonus[i].type);
            e->bonus[i].actif = 0;
            return 1;
        }
    }
    return 0;
}