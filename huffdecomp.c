#include "huffdecomp.h"

/**************************************************/
/**************************************************/
/** Fonctions pour la décompression d'un fichier **/
/**************************************************/
/**************************************************/

static int power(int a, int b) {
  int result = 1;
  int i;

  if (b >= 0) {
    for (i = 0; i < b; i++) {
      result *= a;
    }
  }

  return result;
}

/* Lecture de la taille du fichier décompressé dans le fichier compressé */
unsigned int read_size(FILE *in) {
  unsigned int result;
  fread(&result, sizeof(unsigned int), 1, in); // les 4 premiers octets
  return result;
}

// Décodage d'une valeur à partir d'un arbre de Huffman

int read_huffcode(FILE *in, p_dequeue buffer, p_huffnode thetree) {

  int bit;
  // on lit les bits du tampon jusqu'à atteindre une feuille dans l'arbre
  while (!isleaf_huffnode(thetree)) {
    // Si le tampon est vide, on lit un nouvel octet dans le fichier
    if (isempty_dequeue(buffer)) {
      int nextByte = fgetc(in);
      if (nextByte == EOF) {
        fprintf(stderr, "Erreur de lecture dans le fichier compressé\n");
        exit(EXIT_FAILURE);
      }

      // on insère les 8 bits de l'octet lu dans le tampon
      for (int i = 7; i >= 0; i--) {
        int currentBit = (nextByte / power(2, i)) % 2; // transformation en bits
        rightinsert(currentBit, buffer);
      }
    }
    bit = leftpull(buffer); // tant qu'on n'est pas dans une feuille on
                            // continue à descendre dans l'arbre
    if (bit == 0) {
      thetree = thetree->leftchild; // on descend à gauche dans l'arbre
    } else {
      thetree = thetree->rightchild; // on descend à droite dans l'arbre
    }
  }

  return thetree->byte; // on retourne la valeur associée à la feuille
}

/* Décompression */
void decompress_file(FILE *in, FILE *out) {

  if (in == NULL) { // in ouvert en lecture
    fprintf(stderr, "Problème d'ouverture du fichier compressé\n");
    exit(EXIT_FAILURE);
  }
  if (out == NULL) { // out ouvert en écriture
    fprintf(stderr, "Problème avec le fichier de décompression!\n");
    exit(EXIT_FAILURE);
  }

  /* Phase 1: lecture de la taille du fichier décompressé */

  unsigned int size = read_size(in);

  /* Phase 2: lecture de l'arbre de Huffman */

  p_huffnode tree = read_hufftree(in);

  /* Phase 3: décodage */

  p_dequeue buffer = create_dequeue();
  for (int i = 0; i < size; i++) { // on connaît la taille du fichier et donc le
                                   // nombre de répétitions
    int symbol = read_huffcode(in, buffer, tree);
    fputc(symbol, out);
  }

  delete_dequeue(buffer); // libération de mémoire
  free_hufftree(tree);    // libération de mémoire
  return;
}
