#include "hufftree.h"
#include "stdio.h"
#include "stdlib.h"
#include "testprint.h"

/************************************/
/* Primitives des arbres de Huffman */
/************************************/

/* Création d'une feuille */
p_huffnode create_huffleaf(int byte, int freq) {
  p_huffnode leaf;
  MALLOC(leaf, 1);
  CHECK_NULL(1, leaf, "Erreur création d'une feuille!\n");
  leaf->freq = freq;
  leaf->byte = byte;
  leaf->leftchild = NULL;
  leaf->rightchild = NULL;
  return leaf;
}

/* Fusion de deux arbres avec un nouveau noeud racine */
p_huffnode merge_hufftree(p_huffnode pl, p_huffnode pr) {
  if (pl == NULL || pr == NULL) {
    exit(EXIT_FAILURE);
  }
  p_huffnode new_node = create_huffleaf(
      -1,
      pl->freq + pr->freq); // par définition, ce noeud ne sera pas une racine
                            // et la valeur de byte n'est pas importante
  new_node->leftchild = pl;
  new_node->rightchild = pr;
}

/* Teste si un noeud est une feuille */
bool isleaf_huffnode(p_huffnode p) {
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  return (p->leftchild == NULL) && (p->rightchild == NULL);
}

/* Retourne la valeur de l'octet correspondant à un noeud */
int getbyte_huffnode(p_huffnode p) {
  if (isleaf_huffnode(p) == true) { // utilisé que sur les feuilles
    return p->byte;
  }
}

/* Retourne les fils d'un noeud */
p_huffnode getleft_huffnode(p_huffnode p) {
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  return p->leftchild;
}
p_huffnode getright_huffnode(p_huffnode p) {
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  return p->rightchild;
}

/* Libération d'un arbre */
void free_hufftree(p_huffnode p) {
  if (p != NULL) {
    free_hufftree(p->leftchild);  // On veut libérer tous les fils gauches donc
                                  // appel récursif
    free_hufftree(p->rightchild); // On veut libérer tous les fils droits donc
                                  // appel récursif
    free(p);                      // On libère le noeud lui-même
  }
}

/**********************************************/
/* Fonctions manipulant les arbres de Huffman */
/**********************************************/

/* Comparaison de deux arbres */
bool compare_hufftree(void *p1, void *p2) {
  p_huffnode node1 = (p_huffnode)p1; // conversion des void *
  p_huffnode node2 = (p_huffnode)p2; // conversion des void *
  return node1->freq < node2->freq;  // comparaison des fréquences (basée sur
                                     // le modèle de fcmp_int)
}

/* Création de l'arbre de Huffman à partir du fichier à compresser */
p_huffnode datafile_to_hufftree(FILE *input) {

  if (input == NULL) {
    fprintf(stderr, "Pas de création de l'arbre de HUffman possible");
    exit(EXIT_FAILURE); // vérification ouverture en mode écriture
  }
  /* Phase 1: création du tableau de fréquences */
  int *tab;
  MALLOC(tab, 256); // on alloue le tableau
  CHECK_NULL(1, tab, "Problème allocation tableau de fréquences");

  for (int i = 0; i < 256; i++) {
    tab[i] = 0; // initialisation du tableau
  }
  int byte;
  while ((byte = fgetc(input)) != EOF) {
    tab[byte] += 1;
  }
  /* Phase 2: intialisation de la file de priorité à partir du tableau de
   * fréquences */

  p_binheap file_priorite = create_binheap(
      &compare_hufftree); // la fonction de comparaison qui nous intéresse dans
  // ce cas n'est pas celle sur des int mais sur des
  // arbres de Huffman
  for (int i = 0; i < 256; i++) {
    if (tab[i] > 0) { // si la fréquence est non nulle
      p_huffnode leaf = create_huffleaf(
          i, tab[i]); // on crée un arbre réduit à une unique feuille
      push_binheap(file_priorite, leaf); // on l'insère dans la file de priorité
    }
  }

  /* Phase 3: création de l'arbre de Huffman à partir de la file de priorités */

  while (getsize_binheap(file_priorite) >= 2) {
    p_huffnode t1 = popmin_binheap(file_priorite);
    p_huffnode t2 = popmin_binheap(file_priorite);
    p_huffnode t = merge_hufftree(t1, t2);
    push_binheap(file_priorite, t);
  }
  p_huffnode arbre_voulu = popmin_binheap(file_priorite);
  free(tab);
  delete_binheap(file_priorite);
  return arbre_voulu;
}

/* Écriture de l'arbre de Huffman dans le futur fichier compressé */
void save_hufftree(p_huffnode p, FILE *f) {
  if (f == NULL) {
    exit(EXIT_FAILURE); // vérification ouverture en mode écriture
  }
  if (p == NULL) {
    return;
  }
  if (isleaf_huffnode(p)) {        // si c'est une feuille
    fputc('L', f);                 // on met L pour Leaf
    fputc(getbyte_huffnode(p), f); // et le symbole de cette feuille
  } else {                         // si c'est un noeud
    fputc('N', f);                 // on met N pour Node
    save_hufftree(getleft_huffnode(p),
                  f); // appel récursif avec les fils gauches
    save_hufftree(getright_huffnode(p),
                  f); // puis les fils droits pour garder l'ordre préfixe
  }
}

/* Lecture de l'arbre de Huffman dans le fichier compressé */
p_huffnode read_hufftree(FILE *f) {
  int lecture = fgetc(f);
  if (lecture == EOF) {
    printf("Problème de lecture\n");
    return NULL;
  }
  if (lecture == 'L') {    // présence d'une feuille
    int lettre = fgetc(f); // on lit le symbole
    return create_huffleaf(lettre,
                           0); // fréquence initialisée à 0 (la sauvegarde
                               // ne stocke pas les fréquences)
  } else if (lecture = 'N') {
    p_huffnode leftchild = read_hufftree(f);  // appel récursif
    p_huffnode rightchild = read_hufftree(f); // appel récursif
    return merge_hufftree(leftchild,
                          rightchild); // retourne la fusion des deux fils
  } else {
    exit(EXIT_FAILURE); // gestion d'erreurs si quelque chose s'est mal passée
  }
}
