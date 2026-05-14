#include "alloc.h"
#include "binheap.h"
#include "huffcomp.h"
#include "huffdecomp.h"
#include "hufftree.h"
#include "testprint.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/********************************/
/* Fonction main pour les tests */
/********************************/

// Tri d'un tableau par un tas binaire
// Utile pour tester l'implémentation des tas binaires
void heap_sort(int *array, int size);

int main(int argc, char *argv[]) {
  /*
    int value = 8;
    int value1 = 7;
    int value2 = 5;

    p_binheap p = create_binheap(&fcmp_int);
    push_binheap(p, &value);
    push_binheap(p, &value);
    push_binheap(p, &value1);
    push_binheap(p, &value2);
    void *minValue = popmin_binheap(p);
    int minIntValue = *((int *)minValue);
    // printf("Min Value: %d\n", minIntValue);
    // print_binheap(p);
    push_binheap(p, &value2);
    print_binheap(p);
    void *minValue2 = peekmin_binheap(p);
    print_binheap(p);

    delete_binheap(p);
  */

  /*
    int array[] = {1, 11, 9, 3, 2, 2, 8};
    int size = 7;

    p_binheap p4 = array_to_binheap(array, size);
    for (int i = 0; i < size; i++) {
      printf("%d ", array[i]);
    }
    printf("\n");
    heap_sort(array, size);
    for (int i = 0; i < size; i++) {
      printf("%d ", array[i]);
    }
    printf("\n");
   */

  /*
    int *t = random_array(20, 10);
    p_binheap p = array_to_binheap(t, 20);
    print_binheap(p);
    popmin_binheap(p);
    print_binheap(p);

    */
  /*
    p_huffnode p1 = create_huffleaf(8, 10);
    p_huffnode p2 = create_huffleaf(6, 10);
    p_huffnode p3 = merge_hufftree(p1, p2);
    print_hufftree(p3);
    if (!isleaf_huffnode(p3)) {
      printf("%d\n", getbyte_huffnode(p2));
    }
  */

  /*
    FILE *f2 = fopen("mini_instance", "r");
    p_huffnode p4 = datafile_to_hufftree(f2);
    print_hufftree(p4);
    fclose(f2);
    p_huffdict dict = create_huffdict(p4);
    print_huffdict(dict);
    printf("%p\n", dict[1]);
    delete_huffdict(dict);

    printf("Bonne lecture\n");
    FILE *f = fopen("instance_result", "w");
    save_hufftree(p4, f);
    fclose(f);
    FILE *f3 = fopen("instance_result", "r");
    p_huffnode p5 = read_hufftree(f3);
    printf("Arbre depuis lecture\n");
    fclose(f3);
    print_hufftree(p5);
  */
  /*
    FILE *in = fopen("filetocompress", "r");
    FILE *out = fopen("compressedfile", "w");
    compress_file(in, out);
    fclose(in);
    fclose(out);
    FILE *in2 = fopen("compressedfile", "r");
    rewind(in2);
    FILE *out2 = fopen("result", "w");
    decompress_file(in2, out2);
    fclose(in2);
    fclose(out2);
  */
  srand(time(NULL));
  // Initialisation du générateur de nombres aléatoires
  // La fonction est "rand()" qui retourne un entier et
  // ne prend pas de paramètre.

  // Écrire les tests ici
  // Pensez à utiliser les fonctions disponibles dans testprint.h
  // pour afficher les tas binaires et les arbres de Huffman

  return EXIT_SUCCESS;
}

// Implémentation du tri pas les tas
void heap_sort(int *tab, int size) {
  p_binheap p = create_binheap(&fcmp_int); // on crée un tas
  for (int i = 0; i < size; i++) {
    int *val;
    MALLOC(val, 1);
    CHECK_NULL(1, val, "Mauvaise allocation de mémoire!\n");
    *val = tab[i];        // récupération des valeurs du tableau
    push_binheap(p, val); // push met toujours la valeur la plus petite à la
                          // racine, je m'en sert pour la suite
  }
  printf("TAs au début;\n");
  print_binheap(p);
  for (int i = 0; i < size; i++) {
    tab[i] = *(int *)popmin_binheap(
        p); // pop renvoie toujours la valeur de la racine (ie, la plus petite)
    printf("Pop %d : %d\n", i + 1, tab[i]);
    print_binheap(p);
  }
  delete_binheap(p); // libération de mémoire
}
