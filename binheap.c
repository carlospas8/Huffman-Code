#include "binheap.h"
#include "alloc.h"

/*************************/
/* Fonctions auxiliaires */
/*************************/

/* La fonction de comparaison pour les tas d'entiers */

bool fcmp_int(void *x, void *y) { return *(int *)x < *(int *)y; }

/* Fonctions de navigation dans un arbre représenté par un tableau */

int left_binheap(int i) { return 2 * i + 1; }

int right_binheap(int i) { return 2 * i + 2; }

int parent_binheap(int i) {
  if (i == 0) { // je me retrouve à la racine
    return 0;
  }
  return (i - 1) / 2;
}

bool isvalid_binheap(p_binheap p, int i) { return i >= 0 && i < p->size_heap; }

/* Modification de la taille du tableau */
void grow_binheap(p_binheap p) {
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  REALLOC(p->array, p->size_array * 2); // réallocation
  p->size_array = p->size_array * 2;    // mise à jour de la taille
  if (p->array == NULL) {
    fprintf(stderr, "Mauvaise réallocation de mémoire\n");
    exit(EXIT_FAILURE);
  }
}
void shrink_binheap(p_binheap p) {
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  p->size_array = p->size_array / 2; // mise à jour de la taille
  REALLOC(p->array, p->size_array);  // réallocation
  if (p->array == NULL) {
    fprintf(stderr, "Mauvaise réallocation de mémoire\n");
    exit(EXIT_FAILURE);
  }
}

/************************/
/* Fonctions primitives */
/************************/

/* Création d'un tas vide */
p_binheap create_binheap(bool (*fc)(void *, void *)) {
  p_binheap binheap;
  MALLOC(binheap, 1); // allocation
  CHECK_NULL(1, binheap,
             "Erreur en allouant le tas"); // vérification bonne allocation
  binheap->size_array = 1;                 // initialisation données
  binheap->size_heap = 0;
  binheap->fc = fc;
  void **array;
  MALLOC(array, 1); // allocation tableau de void*
  CHECK_NULL(1, array,
             "Erreur avec l'allocation du tableau stockant les pointeurs vers "
             "chaque valeur du tas");
  binheap->array = array;
  return binheap;
}

/* Suppression */
void delete_binheap(p_binheap p) {
  if (p == NULL) {
    return;
  }
  free(p->array);
  free(p);
  return;
}

/* Test du vide */
bool isempty_binheap(p_binheap p) {
  if (p == NULL) {
    exit(EXIT_FAILURE);
  }
  return (p->size_heap == 0);
}

/* Récupération de la taille */
int getsize_binheap(p_binheap p) {
  if (p == NULL) {
    return -1; // valeur cohérente car on ne peut pas avoir une taille négative
  }
  return p->size_heap;
}

/* Insertion d'une valeur */
void push_binheap(p_binheap p, void *val) {
  if (p->size_array == p->size_heap) {
    grow_binheap(p);
  }
  p->array[p->size_heap] = val; // on ajoute une nouvelle feuille
  int ind = p->size_heap;       // on récupère l'indice de la valeur ajoutée
  p->size_heap += 1;            // la taille augemente de 1
  while (
      isvalid_binheap(p, ind) &&
      p->fc(
          p->array[ind],
          p->array[parent_binheap(ind)])) { // tant que propriété de tas violée
    void *tmp = p->array[ind]; // on stocke dans une variable temporaire
    p->array[ind] = p->array[parent_binheap(ind)]; // on échange x avec son père
    p->array[parent_binheap(ind)] = tmp;
    ind = parent_binheap(
        ind); // on met à jour l'indice dans lequel se trouve l'élément rajouté
  }
}

/* Récupération du minimum sans le retirer */
void *peekmin_binheap(p_binheap p) {
  if (p == NULL) {
    fprintf(stderr, "Impossible de lire le minimum du tas!\n");
    exit(EXIT_FAILURE);
  }
  if (p->size_heap < p->size_array / 2) {
    shrink_binheap(p);
  }
  if (p->size_heap > 0) {
    return p->array[0]; // le minimum se trouve à la racine qui est à l'indice 0
  }
}

/* Récupération du minimum en le retirant */

void *popmin_binheap(p_binheap p) {
  if (p == NULL || isempty_binheap(p)) {
    fprintf(stderr, "Impossible de récupérer le minimum du tas!\n");
    exit(EXIT_FAILURE);
  }
  if (p->size_heap <= (p->size_array / 2) && p->size_array > 1) {
    shrink_binheap(p);
  }
  void *resultat =
      p->array[0]; // le minimum se trouve à la racine qui est à l'indice 0
  p->array[0] =
      p->array[p->size_heap - 1]; // on met la dernière feuille à la racine
  int ind = 0;
  p->size_heap--;                            // on décremente la taille du tas
  while (left_binheap(ind) < p->size_heap && // tant que condition de tas violée
         (*p->fc)(p->array[left_binheap(ind)], p->array[ind])) {
    int min = left_binheap(ind);
    if ((right_binheap(ind) < p->size_heap &&
         (*p->fc)(p->array[right_binheap(ind)], p->array[left_binheap(ind)]))) {
      min = right_binheap(ind);
    }
    if ((*p->fc)(p->array[min], p->array[ind])) {
      void *tmp = p->array[ind];     // stockage dans une variable temporaire
      p->array[ind] = p->array[min]; // échange entre les deux
      p->array[min] = tmp;
      ind = min;
    }
  }
  return resultat;
}

/*
void *popmin_binheap(p_binheap p) {
  if (p == NULL || p->size_heap <= 0) {
    fprintf(stderr, "Mauvais pop\n");
    exit(EXIT_FAILURE);
  }

  // Vérifier si le tableau doit être réduit
  if (p->size_heap < p->size_array / 2) {
    shrink_binheap(p);
  }

  void *resultat = p->array[0]; // Le minimum se trouve à la racine (indice
                                // 0),on le sauvegarde pour le retourner
  p->array[0] =
      p->array[p->size_heap - 1]; // Mettre la dernière feuille à la racine
  p->size_heap--;                 // Décrémenter la taille du tas

  int ind = 0;
  void *x = p->array[0]; // associer la valeur x à cette dernière feuille

  while (left_binheap(ind) < p->size_heap) {
    int ind_min_child = left_binheap(ind);

    if (right_binheap(ind) < p->size_heap &&
        p->fc(p->array[right_binheap(ind)], p->array[left_binheap(ind)]) ==
            true) {
      ind_min_child =
          right_binheap(ind); // si le fils droit est plus petit, c'est avec lui

      // que l'échange doit avoir lieu
    }

    // Échanger avec le fils le plus petit
    if (p->fc(p->array[ind_min_child], x) == true) {
      p->array[ind] = p->array[ind_min_child];
      p->array[ind_min_child] = x;
      ind = ind_min_child;
    } else {
      break; // La propriété de tas est rétablie, on peut quitter la boucle
    }
  }

  return resultat;
}
*/