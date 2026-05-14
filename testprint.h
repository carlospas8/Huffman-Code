/******************************************/
/******************************************/
/** Fonctions d'affichage pour les tests **/
/******************************************/
/******************************************/

#ifndef TESTPRINT_H_
#define TESTPRINT_H_

#include <stdio.h>
#include <stdbool.h>
#include "alloc.h"
#include "binheap.h"
#include "hufftree.h"
#include "huffcomp.h"
#include "huffdecomp.h"

/************/
/* Tableaux */
/************/

/* Affichage d'un tableau d'entiers */
void print_array(int * tab, int size);

/* Affichage d'un tableau de pointeurs sur des entiers */
void print_point_array(int ** tab, int size);

/* Génération d'un tableau d'entiers aléatoire */
int * random_array(int size, int max);
// Les entiers générés sont compris entre 0 et max

/****************/
/* Tas binaires */
/****************/

/* Génération d'un tas à partir d'un tableau d'entiers */
p_binheap array_to_binheap(int* array,int size);
// Attention, les éléments dans le tas seront des pointeurs vers
// les éléments du tableau pris en entrée.  Il ne faut donc plus
// modifier les valeurs référencées par les pointeurs dans le
// tableau (sous peine de casser le tas).

/* Affichage d'un tas binaire */
void print_binheap(p_binheap);
// Prévu pour un tas dont les éléments sont des pointeurs vers des entiers
// On peut en construire un avec les fonctions précédentes
// Attention à ne pas afficher des tas "trop gros". Ils sont trop larges
// pour un terminal et les retours à la ligne rendent l'affichage illisible 

/*********************/
/* Arbres de Huffman */
/*********************/

/* Affichage d'un arbre de Huffman */
void print_hufftree(p_huffnode);
// À nouveau, l'affichage n'est lisible que pour de "petits" arbres de Huffman.
// Faites attention à tester vos fonctions sur des fichiers qui ne contiennent
// pas beaucoup de caractères distincts (afin de minimiser la taille des arbres).


/*******************/
/* Code de Huffman */
/*******************/

/* Affichage d'un code de Huffman */
void print_code(p_huffcode e);

/* Affichage d'un tableau de codes de Huffman */
void print_huffdict(p_huffdict dict);

#endif