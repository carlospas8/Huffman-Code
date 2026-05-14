/**************************************/
/**************************************/
/**       Les arbres de Huffman      **/
/** Implémentation par des pointeurs **/
/**************************************/
/**************************************/


#ifndef HUFFTREE_H_
#define HUFFTREE_H_

#include <stdio.h>
#include <stdbool.h>
#include "alloc.h"
#include "binheap.h"

/*******************************************/
/* Type utilisé pour les arbres de Huffman */
/*******************************************/

// Chaque objet correspond à un noeud de l'arbre
struct huffnode{
    int freq;
    // Fréquence
    int byte;
    // Octet codé par le noeud (significatif seulement si le noeud est une feuille)
    struct huffnode* leftchild;
    // Fils gauche (NULL si pas de fils gauche)
    struct huffnode* rightchild;
    // Fils droit (NULL si pas de fils droit)
};

// Pointeur sur un noeud de Huffman
typedef struct huffnode* p_huffnode;

/************************************/
/* Primitives des arbres de Huffman */
/************************************/

/* Création d'une feuille */
p_huffnode create_huffleaf(int,int);
// Les paramètres servent à initialiser les champs byte et freq (dans cet ordre)

/* Fusion de deux arbres non-vides en utilisant un nouveau noeud racine */
p_huffnode merge_hufftree(p_huffnode,p_huffnode);
// La fréquence du nouveau noeud sera la somme de celles de ces deux enfants
// Le champ byte du nouveau noeud n'est pas significatif (ce n'est pas une feuille)

/* Teste si un arbre est réduit à une seule feuille */
bool isleaf_huffnode(p_huffnode p);
// On doit tester si les deux enfants du noeud racine sont NULL

/* Retourne la valeur de l'octet codé dans un noeud */
int getbyte_huffnode(p_huffnode p);
// Ne doit être utilisé que sur les feuilles

/* Retourne les fils d'un noeud */
p_huffnode getleft_huffnode(p_huffnode p);
p_huffnode getright_huffnode(p_huffnode p);

/* Libération complète d'un arbre  de Huffman */
void free_hufftree(p_huffnode);

/**********************************************/
/* Fonctions manipulant les arbres de Huffman */
/**********************************************/

/* Fonction de comparaison entre deux arbres de Huffman */
bool compare_hufftree(void *,void *);
// Fonction de comparaison à utiliser pour le tas binaire (c'est pour ça que les deux 
// paramètres sont des void*: il faut les convertir en p_huffnode dans la fonction).
// Le plus petit de deux arbres est celui dont la racine a la plus petite fréquence

/* Création de l'arbre de Huffman à partir du fichier à compresser */
p_huffnode datafile_to_hufftree(FILE * input);
// Le fichier doit être ouvert en lecture
// L'algorithme est basé sur les files de priorités

/* Écriture de l'arbre de Huffman dans le futur fichier compressé */
void save_hufftree(p_huffnode p, FILE * output);
// Le fichier doit être ouvert en écriture
// On stocke l'arbre par une représentation préfixe

/* Lecture de l'arbre de Huffman dans un fichier */
p_huffnode read_hufftree (FILE * in);
// Le fichier doit être ouvert en lecture
// La tête de lecture doit être positionnée au début du codage de l'arbre

#endif