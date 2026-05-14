/**********************************************/
/**********************************************/
/** Implémentation des tuyaux par un tableau **/
/**********************************************/
/**********************************************/

#ifndef DEQUEUE_H_
#define DEQUEUE_H_

#include <stdbool.h>

/**********************/
/* Définition du type */
/**********************/

typedef struct {
    int * array; // Tableau des valeurs
    int size_array; // Taille du tableau des valeurs
    int left;  // Indice de la valeur à gauche du tuyau (si non-vide). 
    int right; // Indice qui suit celui de la valeur à droite du tuyau (si non-vide).
    bool empty; // Booléen indiquant si le tuyau est vide.
} dequeue;

typedef dequeue* p_dequeue; // on manipule des pointeurs sur des tuyaux

/*************************/
/* Fonctions auxiliaires */
/*************************/
void grow_dequeue(p_dequeue);
// Double la taille du tableau utilisé dans la représentation.

void shrink_dequeue(p_dequeue);
// Divise par deux la taille du tableau utilisé dans la représentation
// (on supposera que seulement la moitié des cases sont utilisées dans 
// la représentation).

/************************/
/* Fonctions primitives */
/************************/

/* Création */
p_dequeue create_dequeue(void);
	
/* Suppression */
void delete_dequeue (p_dequeue);
	
/* Taille */
int getsize_dequeue(p_dequeue p);
	
/* Test du vide */
bool isempty_dequeue(p_dequeue);
	
/*  Insérer */
void leftinsert(int,p_dequeue);
void rightinsert(int,p_dequeue);
	
/* Lecture */
int leftread(p_dequeue,int i);
// Lit la ième valeur en partant de la gauche (la première à gauche a pour indice 0)
int rightread(p_dequeue,int i);
// Lit la ième valeur en partant de la droite (la première à droite a pour indice 0)
	
/* Retirer */
int leftpull (p_dequeue);
int rightpull (p_dequeue);
	
/* Affichage d'un tuyau */
void print_dequeue(p_dequeue p);
// Cette primitive est déjà écrite. Utilisez-la pour vos tests.



#endif // DEQUEUE_H_