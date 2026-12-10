#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

Lista* lst_cria(void) {
    Lista* l = (Lista*) malloc(sizeof(Lista));
    l->prim = NULL;
    return l;
}

void lst_libera(Lista* l) {
    ListaNo* p = l->prim;
    while (p != NULL) {
        ListaNo* t = p->prox;
        free(p);
        p = t;
    }
    free(l);
}

void lst_insere(Lista* l, int v) {
    ListaNo* novo = (ListaNo*) malloc(sizeof(ListaNo));
    novo->info = v;
    novo->prox = l->prim;
    l->prim = novo;
}

void lst_imprime(Lista* l) {
    ListaNo* p;
    printf("[");
    for (p = l->prim; p != NULL; p = p->prox) {
        printf("%d", p->info);
        if (p->prox != NULL) {
            printf(" -> ");
        }
    }
    printf("]\n");
}

/* Ex. 1 */
int lst_comprimento(Lista* l) {
    int cont = 0;
    ListaNo* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        cont++;
    }
    return cont;
}

/* Ex. 2 */
int lst_maiores(Lista* l, int x) {
    int cont = 0;
    ListaNo* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        if (p->info > x) {
            cont++;
        }
    }
    return cont;
}

/* Ex. 3 */
ListaNo* lst_ultimo(Lista* l) {
    ListaNo* p = l->prim;
    if (p == NULL) {
        return NULL;
    }
    while (p->prox != NULL) {
        p = p->prox;
    }
    return p;
}

/* Ex. 4 */
void lst_concatena(Lista* l1, Lista* l2) {
    if (l1->prim == NULL) {
        l1->prim = l2->prim;
    } else {
        ListaNo* ult = lst_ultimo(l1);
        ult->prox = l2->prim;
    }
    l2->prim = NULL;
}

/* Ex. 5 */
void lst_retira_n(Lista* l, int x) {
    ListaNo* ant = NULL;
    ListaNo* p = l->prim;

    while (p != NULL) {
        if (p->info == x) {
            ListaNo* lixo = p;
            if (ant == NULL) {
                l->prim = p->prox;
            } else {
                ant->prox = p->prox;
            }
            p = p->prox;
            free(lixo);
        } else {
            ant = p;
            p = p->prox;
        }
    }
}

/* Ex. 6 */
Lista* lst_separa(Lista* l, int x) {
    Lista* nova = lst_cria();
    ListaNo* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        if (p->info == x) {
            nova->prim = p->prox;
            p->prox = NULL;
            break;
        }
    }
    return nova;
}

/* Ex. 11 (usada no merge e na copia) */
void lst_insere_fim(Lista* l, int v) {
    ListaNo* novo = (ListaNo*) malloc(sizeof(ListaNo));
    novo->info = v;
    novo->prox = NULL;
    if (l->prim == NULL) {
        l->prim = novo;
    } else {
        ListaNo* ult = lst_ultimo(l);
        ult->prox = novo;
    }
}

/* Ex. 7 */
Lista* lst_merge(Lista* l1, Lista* l2) {
    Lista* res = lst_cria();
    ListaNo* p1 = l1->prim;
    ListaNo* p2 = l2->prim;
    while (p1 != NULL || p2 != NULL) {
        if (p1 != NULL) {
            lst_insere_fim(res, p1->info);
            p1 = p1->prox;
        }
        if (p2 != NULL) {
            lst_insere_fim(res, p2->info);
            p2 = p2->prox;
        }
    }
    return res;
}

/* Ex. 8 */
void lst_inverte(Lista* l) {
    ListaNo* ant = NULL;
    ListaNo* p = l->prim;
    ListaNo* prox;
    while (p != NULL) {
        prox = p->prox;
        p->prox = ant;
        ant = p;
        p = prox;
    }
    l->prim = ant;
}

/* Ex. 9 */
int lst_igual(Lista* l1, Lista* l2) {
    ListaNo* p1 = l1->prim;
    ListaNo* p2 = l2->prim;
    while (p1 != NULL && p2 != NULL) {
        if (p1->info != p2->info) {
            return 0;
        }
        p1 = p1->prox;
        p2 = p2->prox;
    }
    return (p1 == NULL && p2 == NULL);
}

/* Ex. 10 */
Lista* lst_copia(Lista* l) {
    Lista* copia = lst_cria();
    ListaNo* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        lst_insere_fim(copia, p->info);
    }
    return copia;
}

/* Ex. 12 */
void lst_retira_ultimo(Lista* l) {
    ListaNo* ant = NULL;
    ListaNo* p = l->prim;
    if (p == NULL) {
        return;
    }
    while (p->prox != NULL) {
        ant = p;
        p = p->prox;
    }
    if (ant == NULL) {
        l->prim = NULL;
    } else {
        ant->prox = NULL;
    }
    free(p);
}