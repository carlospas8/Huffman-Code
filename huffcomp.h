/************************************/
/************************************/
/** Codage de Huffman: Compression **/
/************************************/
/************************************/

#ifndef HUFFCOMP_H_
#define HUFFCOMP_H_

#include <stdio.h>
#include <stdbool.h>
#include "alloc.h"
#include "dequeue.h"
#include "hufftree.h"

/************************************************/
/* Type utilisé pour stocker un code de Huffman */
/************************************************/

// Type pour représenter un seul code
typedef struct{
	unsigned char size;
		// Le nombre de bits dans le code (un code n'aura jamais plus de 256 bits)
	unsigned char* code;
	// Le tableau qui stocke le code: les valeurs sont toutes 0 ou 1
} huffcode;
	
// Pointeurs sur un code
typedef huffcode* p_huffcode;
	
// Le dictionnaire contenant tous les codes (de taille 256)
typedef p_huffcode* p_huffdict;
// Les éléments seront de type p_huffcode
// Pour les valeurs i ayant un code, la ième case contient ce code
// Pour les valeurs i n'ayant pas de code (de fréquence nulle), la ième case contient NULL

/********************************************/
/* Fonction de construction du dictionnaire */
/********************************************/

/* Construction du dictionnaire à partir de l'arbre de Huffman */
p_huffdict create_huffdict(p_huffnode tree);
	
/* Suppression du dictionnaire */
void delete_huffdict(p_huffdict);

/***********************************************/
/** Fonction pour la compression d'un fichier **/
/***********************************************/

/* Écriture d'un unsigned int sur 4 octets dans un fichier */
void write_size(FILE * output,unsigned int size);
// output doit être ouvert en écriture

/* Insertion de tous les bits d'un code à droite d'un tuyau tampon */
void insert_code_in_buffer(p_dequeue,p_huffcode);
// Le tuyau est supposé contenir une séquence de 0 et de 1
	
/* Calcule l'octet correspondant aux 8 premiers bits à gauche d'un tuyau tampon */
int buffer_to_byte(p_dequeue);
// Le tuyau est supposé contenir une séquence de bits (0 ou 1) de longueur au moins 8
// Les 8 bits lus doivent être supprimés du tuyau
	
/* Fonction de compression */
void compress_file (FILE * input, FILE * output);
// compression du fichier input dans output
// input doit être ouvert en lecture
// output doit être ouvert en écriture
// Le fichier output devra contenir dans l'ordre:
// 1) La taille de input codée sur 4 octets
// 2) La sauvegarde de l'arbre de Huffman obtenu à partir de input
// 3) Le codage de input 

#endif