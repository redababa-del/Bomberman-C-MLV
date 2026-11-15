#ifndef BONUS_H
#define BONUS_H

/**
 * @file bonus.h
 * @brief Bonus laisses au sol par les murs detruits, ramassage et effets.
 */

#define BONUS_MAX 64

/* Les trois types de bonus */
#define BONUS_BOMBE_PLUS   0   /* +1 bombe posable en meme temps */
#define BONUS_PORTEE_PLUS  1   /* +1 de portee */
#define BONUS_VITESSE      2   /* delai entre deux pas reduit */

typedef int TypeBonus;

typedef struct {
    int ligne;
    int colonne;
    TypeBonus type;
} Bonus;

/* Les bonus presents sur le plateau : nb cases utilisees sur BONUS_MAX */
typedef struct {
    Bonus liste[BONUS_MAX];
    int nb;
} ListeBonus;

void bonus_init(ListeBonus *b);
int  bonus_tenter_apparition(ListeBonus *b, int l, int c);
int  bonus_ramasser(ListeBonus *b, int l, int c, TypeBonus *type);
void bonus_appliquer(TypeBonus type, int *bombes_max, int *portee_max,
                     int *delai_pas_ms);

#endif