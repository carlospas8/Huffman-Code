/************************************/
/************************************/
/** Codage de Huffman: Compression **/
/************************************/
/************************************/

#include "huffcomp.h"
#include "testprint.h"

/**********************************/
/* Fonctions manipulant les codes */
/**********************************/

void fill_huffdict(p_huffnode tree, p_dequeue deq, p_huffdict dict) {
  if (tree == NULL) {
    return;
  }
  if (isleaf_huffnode(tree)) {
    MALLOC(dict[tree->byte], 1);          // on alloue son pointeur
    int size = getsize_dequeue(deq);      // récupération de la taille
    dict[tree->byte]->size = size;        // on met la taille
    MALLOC(dict[tree->byte]->code, size); // on alloue la tableau
    for (int i = 0; i < size; i++) {
      dict[tree->byte]->code[i] =
          (unsigned char)leftread(deq, i); // on remplie le tableau
    }

  } else {
    rightinsert(0, deq);
    fill_huffdict(tree->leftchild, deq, dict); // appel récursif pour descendre
    rightpull(deq);
    rightinsert(1, deq);
    fill_huffdict(tree->rightchild, deq, dict); // appel récursif pour descendre
    rightpull(deq);
  }
}

/* Construction du tableau des codes à partir de l'arbre de Huffman */
p_huffdict create_huffdict(p_huffnode tree) {
  p_huffdict dict;
  MALLOC(dict, 256);
  CHECK_NULL(1, dict, "Mauvaise allocation du dictionnaire");
  for (int i = 0; i < 256; i++) {
    dict[i] = NULL; // initialisation du dictionnaire
  }
  p_dequeue deq = create_dequeue();
  fill_huffdict(tree, deq, dict);
  return dict;
}

/* Suppression du tableau de code */
void delete_huffdict(p_huffdict dict) {
  for (int i = 0; i < 256; i++) {
    if (dict[i] != NULL) { // pour s'assurer que cette allocation a bien eu lieu
      free(dict[i]->code);
      free(dict[i]);
    }
  }
  free(dict);
}

/***********************************************/
/** Fonction pour la compression d'un fichier **/
/***********************************************/

/* Écriture d'un unsigned int sur 4 octets dans un fichier */
void write_size(FILE *output, unsigned int size) {
  fwrite(&size, sizeof(unsigned int), 1,
         output); // un unsigned int est codé sur 4 octets
  return;
}

/* Insertion d'un code à droite d'un tuyau servant de tampon */
void insert_code_in_buffer(p_dequeue buffer, p_huffcode code) {
  for (int i = 0; i < code->size; i++) {
    rightinsert(code->code[i], buffer);
  }
}

/* J'ai ajouté cette fonction pour faciliter les calculs du binaire*/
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

/* Calcule l'octet correspondant aux 8 derniers éléments d'un tuyau servant de
 * tampon */
int buffer_to_byte(p_dequeue buffer) {
  int resultat = 0; // le byte qu'on cherche à calculer
  for (int i = 0; i < 8; i++) {
    int bit = leftpull(buffer);
    resultat = bit * (power(2, 7 - i)) +
               resultat; // respecter ordre importance des bits dans l'octet
  }
  return resultat;
}

unsigned int get_file_size(FILE *file) {
  if (file == NULL) {
    fprintf(stderr, "Impossible de calculer la taille du fichier.\n");
    exit(EXIT_FAILURE);
  }

  fseek(file, 0, SEEK_END); // On déplace le curseur à la fin du fichier
  unsigned int size =
      ftell(file);          // On récupére la position actuelle du curseur
  fseek(file, 0, SEEK_SET); // On rétabli le curseur au début du fichier

  return size;
}

/* Procédure de compression */
void compress_file(FILE *in, FILE *out) {

  if (in == NULL || out == NULL) {
    fprintf(stderr, "Impossible de compresser le fichier demandé");
    exit(EXIT_FAILURE);
  }

  /* Phase 1: calcul de la taille de l'arbre et du dictionnaire à partir du
   * fichier source */

  p_dequeue buffer = create_dequeue();
  p_huffnode tree = datafile_to_hufftree(in);
  p_huffdict dict = create_huffdict(tree);
  int size = get_file_size(in);

  /* Phase 2: écriture de la taille du fichier original */

  write_size(out, size);

  /* Phase 3: écriture de l'arbre en représentation préfixe */

  save_hufftree(tree, out);

  /* Phase 4: écriture du codage */

  p_dequeue deq = create_dequeue();
  fill_huffdict(tree, deq, dict);

  for (int i = 0; i < size; i++) {
    int lettre = fgetc(in);
    insert_code_in_buffer(buffer, dict[lettre]);  // j'insère ses valeurs
    if (getsize_dequeue(buffer) >= 8) {           // s'il est "plein"
      int byte_to_write = buffer_to_byte(buffer); // je récupère l'octet
      fputc(byte_to_write, out);                  // et je l'écris
    }
  }
  if (getsize_dequeue(buffer) != 0) {
    while (getsize_dequeue(buffer) < 8) {
      rightinsert(0, buffer); // ajouter les potenteils 0 manquants
    }
    int byte_to_write = buffer_to_byte(buffer);
    fputc(byte_to_write, out);
  }

  delete_dequeue(deq);
  delete_dequeue(buffer);
  delete_huffdict(dict);
  free_hufftree(tree);
}
