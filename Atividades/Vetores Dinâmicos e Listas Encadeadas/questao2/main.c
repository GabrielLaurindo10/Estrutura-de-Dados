#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

int main(void) {
    Lista* a = lst_cria();
    Lista* b = lst_cria();
    Lista* resto;
    Lista* m1;
    Lista* m2;
    Lista* intercalada;
    /* Testes 1 a 6 */
    lst_insere_fim(a, 3);
    lst_insere_fim(a, 17);
    lst_insere_fim(a, 5);
    lst_insere_fim(a, 12);
    lst_insere_fim(a, 1);
    printf("Lista A: ");
    lst_imprime(a);
    printf("1) Comprimento: %d\n", comprimento(a));
    printf("2) Maiores que 5: %d\n", maiores(a, 5));
    printf("3) Ultimo valor: %d\n", ultimo(a));
    lst_insere_fim(b, 5);
    lst_insere_fim(b, 9);
    concatena(a, b);
    printf("4) A concatenada com B: ");
    lst_imprime(a);
    retira_n(a, 5);
    printf("5) Apos retira_n(a, 5): ");
    lst_imprime(a);
    resto = separa(a, 17);
    printf("6) Apos separa(a, 17) -> A: ");
    lst_imprime(a);
    printf("   Nova lista: ");
    lst_imprime(resto);

    /* Teste 7: merge (consome e libera m1 e m2) */
    m1 = lst_cria();
    lst_insere_fim(m1, 2);
    lst_insere_fim(m1, 4);
    lst_insere_fim(m1, 1);
    m2 = lst_cria();
    lst_insere_fim(m2, 7);
    lst_insere_fim(m2, 3);
    intercalada = merge(m1, m2);
    printf("7) Merge: ");
    lst_imprime(intercalada);

    /* Teste 8: inverte */
    inverte(intercalada);
    printf("8) Invertida: ");
    lst_imprime(intercalada);

    /* Teste 9: copia iterativa e recursiva de strings */
    ListaStr* s1 = lst_str_cria();
    ListaStr* s2;
    ListaStr* s3;
    lst_str_insere_fim(s1, "estrutura");
    lst_str_insere_fim(s1, "de");
    lst_str_insere_fim(s1, "dados");
    s2 = copia(s1);
    s3 = copia_rec(s1);
    printf("9) Original: ");
    lst_str_imprime(s1);
    printf("   Copia iterativa: ");
    lst_str_imprime(s2);
    printf("   Copia recursiva: ");
    lst_str_imprime(s3);

    /* Teste 10: para_circular */
    para_circular(a);
    printf("10) Lista A circular: ");
    lst_imprime_circular(a);
    if (a->prim != NULL) {
        ListaNo* p = a->prim;
        while (p->prox != a->prim) {
            p = p->prox;
        }
        p->prox = NULL;
    }

    /* Teste 11: retira_inicio e retira_final (Lista2) */
    Lista2* d = lst2_cria();
    lst2_insere_fim(d, 10);
    lst2_insere_fim(d, 20);
    lst2_insere_fim(d, 30);
    lst2_insere_fim(d, 40);
    retira_inicio(d);
    retira_final(d);
    printf("11) Lista2 apos retira_inicio e retira_final: ");
    lst2_imprime(d);

    /* Teste 12: lista circular duplamente encadeada */
    Lista2* cd = lst2_cria();
    lst2_circ_insere(cd, 30);
    lst2_circ_insere(cd, 20);
    lst2_circ_insere(cd, 10);
    printf("12) Circular dupla apos insercoes: ");
    lst2_circ_imprime(cd);
    lst2_circ_retira(cd, 20);
    printf("    Apos retirar 20: ");
    lst2_circ_imprime(cd);

    /* Liberacao de memoria */
    lst_libera(a);
    lst_libera(b);
    lst_libera(resto);
    lst_libera(intercalada);
    lst_str_libera(s1);
    lst_str_libera(s2);
    lst_str_libera(s3);
    lst2_libera(d);
    lst2_circ_libera(cd);
    return 0;
}