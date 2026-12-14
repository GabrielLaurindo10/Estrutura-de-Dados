#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void lst_insere_fim(Lista* l, int v) {
    ListaNo* novo = (ListaNo*) malloc(sizeof(ListaNo));
    novo->info = v;
    novo->prox = NULL;
    if (l->prim == NULL) {
        l->prim = novo;
    } else {
        ListaNo* p = l->prim;
        while (p->prox != NULL) {
            p = p->prox;
        }
        p->prox = novo;
    }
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

void lst_imprime_circular(Lista* l) {
    ListaNo* p = l->prim;
    printf("[");
    if (p != NULL) {
        do {
            printf("%d", p->info);
            p = p->prox;
            if (p != l->prim) {
                printf(" -> ");
            }
        } while (p != l->prim);
        printf(" -> (volta ao %d)", l->prim->info);
    }
    printf("]\n");
}

/* EXERCICIOS 1 A 8 e 10 */

/* Ex. 1 */
int comprimento(Lista* l) {
    int cont = 0;
    ListaNo* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        cont++;
    }
    return cont;
}

/* Ex. 2 */
int maiores(Lista* l, int x) {
    int cont = 0;
    ListaNo* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        if (p->info > x) {
            cont++;
        }
    }
    return cont;
}

/* Ex. 3: retorna o valor do ultimo no */
int ultimo(Lista* l) {
    ListaNo* p = l->prim;
    if (p == NULL) {
        printf("Lista vazia!\n");
        exit(1);
    }
    while (p->prox != NULL) {
        p = p->prox;
    }
    return p->info;
}

/* Ex. 4: transfere l2 para o final de l1 e deixa l2 vazia */
void concatena(Lista* l1, Lista* l2) {
    if (l2->prim == NULL) {
        return;
    }
    if (l1->prim == NULL) {
        l1->prim = l2->prim;
    } else {
        ListaNo* p = l1->prim;
        while (p->prox != NULL) {
            p = p->prox;
        }
        p->prox = l2->prim;
    }
    l2->prim = NULL;
}

/* Ex. 5: retira todas as ocorrencias de x */
void retira_n(Lista* l, int x) {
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

/* Ex. 6: divide a lista logo apos a primeira ocorrencia de x */
Lista* separa(Lista* l, int x) {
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

/* Ex. 7: intercala os nos de l1 e l2 numa nova lista, esvazia e libera l1 e l2 */
Lista* merge(Lista* l1, Lista* l2) {
    Lista* nova = lst_cria();
    ListaNo* p1 = l1->prim;
    ListaNo* p2 = l2->prim;
    ListaNo* ult = NULL;
    while (p1 != NULL || p2 != NULL) {
        if (p1 != NULL) {
            ListaNo* prox1 = p1->prox;
            p1->prox = NULL;
            if (nova->prim == NULL) {
                nova->prim = p1;
            } else {
                ult->prox = p1;
            }
            ult = p1;
            p1 = prox1;
        }
        if (p2 != NULL) {
            ListaNo* prox2 = p2->prox;
            p2->prox = NULL;
            if (nova->prim == NULL) {
                nova->prim = p2;
            } else {
                ult->prox = p2;
            }
            ult = p2;
            p2 = prox2;
        }
    }
    l1->prim = NULL;
    l2->prim = NULL;
    free(l1);
    free(l2);
    return nova;
}

/* Ex. 8: inverte o encadeamento da lista */
void inverte(Lista* l) {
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

/* Ex. 10: transforma lista simples em lista circular */
void para_circular(Lista* l) {
    ListaNo* p = l->prim;
    if (p == NULL) {
        return;
    }
    while (p->prox != NULL) {
        p = p->prox;
    }
    p->prox = l->prim;
}

/*EXERCICIO 9: LISTA DE STRINGS */

static char* duplica_str(char* s) {
    char* nova = (char*) malloc((strlen(s) + 1) * sizeof(char));
    strcpy(nova, s);
    return nova;
}

ListaStr* lst_str_cria(void) {
    ListaStr* l = (ListaStr*) malloc(sizeof(ListaStr));
    l->prim = NULL;
    return l;
}

void lst_str_insere_fim(ListaStr* l, char* s) {
    ListaNoStr* novo = (ListaNoStr*) malloc(sizeof(ListaNoStr));
    novo->info = duplica_str(s);
    novo->prox = NULL;
    if (l->prim == NULL) {
        l->prim = novo;
    } else {
        ListaNoStr* p = l->prim;
        while (p->prox != NULL) {
            p = p->prox;
        }
        p->prox = novo;
    }
}

void lst_str_imprime(ListaStr* l) {
    ListaNoStr* p;
    printf("[");
    for (p = l->prim; p != NULL; p = p->prox) {
        printf("\"%s\"", p->info);
        if (p->prox != NULL) {
            printf(" -> ");
        }
    }
    printf("]\n");
}

void lst_str_libera(ListaStr* l) {
    ListaNoStr* p = l->prim;
    while (p != NULL) {
        ListaNoStr* t = p->prox;
        free(p->info);
        free(p);
        p = t;
    }
    free(l);
}

/* Ex. 9 - versao iterativa */
ListaStr* copia(ListaStr* l) {
    ListaStr* nova = lst_str_cria();
    ListaNoStr* p;
    for (p = l->prim; p != NULL; p = p->prox) {
        lst_str_insere_fim(nova, p->info);
    }
    return nova;
}

static ListaNoStr* copia_nos_rec(ListaNoStr* p) {
    ListaNoStr* novo;
    if (p == NULL) {
        return NULL;
    }
    novo = (ListaNoStr*) malloc(sizeof(ListaNoStr));
    novo->info = duplica_str(p->info);
    novo->prox = copia_nos_rec(p->prox);
    return novo;
}

/* Ex. 9 - versao recursiva */
ListaStr* copia_rec(ListaStr* l) {
    ListaStr* nova = lst_str_cria();
    nova->prim = copia_nos_rec(l->prim);
    return nova;
}

/* EXERCICIOS 11 e 12: DUPLAMENTE ENCADEADA */
Lista2* lst2_cria(void) {
    Lista2* l = (Lista2*) malloc(sizeof(Lista2));
    l->prim = NULL;
    l->ult = NULL;
    return l;
}

void lst2_insere_fim(Lista2* l, int v) {
    Lista2No* novo = (Lista2No*) malloc(sizeof(Lista2No));
    novo->info = v;
    novo->prox = NULL;
    novo->ant = l->ult;
    if (l->ult != NULL) {
        l->ult->prox = novo;
    } else {
        l->prim = novo;
    }
    l->ult = novo;
}

void lst2_imprime(Lista2* l) {
    Lista2No* p;
    printf("[");
    for (p = l->prim; p != NULL; p = p->prox) {
        printf("%d", p->info);
        if (p->prox != NULL) {
            printf(" <-> ");
        }
    }
    printf("]\n");
}

void lst2_libera(Lista2* l) {
    Lista2No* p = l->prim;
    while (p != NULL) {
        Lista2No* t = p->prox;
        free(p);
        p = t;
    }
    free(l);
}

/* Ex. 11: retira do inicio da lista duplamente encadeada */
void retira_inicio(Lista2* l) {
    Lista2No* p = l->prim;
    if (p == NULL) {
        return;
    }
    l->prim = p->prox;
    if (l->prim != NULL) {
        l->prim->ant = NULL;
    } else {
        l->ult = NULL;
    }
    free(p);
}

/* Ex. 11: retira do final da lista duplamente encadeada */
void retira_final(Lista2* l) {
    Lista2No* p = l->ult;
    if (p == NULL) {
        return;
    }
    l->ult = p->ant;
    if (l->ult != NULL) {
        l->ult->prox = NULL;
    } else {
        l->prim = NULL;
    }
    free(p);
}

/* Ex. 12: insere no inicio de uma lista circular duplamente encadeada */
void lst2_circ_insere(Lista2* l, int v) {
    Lista2No* novo = (Lista2No*) malloc(sizeof(Lista2No));
    novo->info = v;
    if (l->prim == NULL) {
        novo->prox = novo;
        novo->ant = novo;
        l->prim = novo;
        l->ult = novo;
    } else {
        novo->prox = l->prim;
        novo->ant = l->ult;
        l->prim->ant = novo;
        l->ult->prox = novo;
        l->prim = novo;
    }
}

/* Ex. 12: retira a primeira ocorrencia de v da lista circular duplamente encadeada */
void lst2_circ_retira(Lista2* l, int v) {
    Lista2No* p = l->prim;
    if (p == NULL) {
        return;
    }
    do {
        if (p->info == v) {
            if (p->prox == p) {
                l->prim = NULL;
                l->ult = NULL;
            } else {
                p->ant->prox = p->prox;
                p->prox->ant = p->ant;
                if (p == l->prim) {
                    l->prim = p->prox;
                }
                if (p == l->ult) {
                    l->ult = p->ant;
                }
            }
            free(p);
            return;
        }
        p = p->prox;
    } while (p != l->prim);
}

void lst2_circ_imprime(Lista2* l) {
    Lista2No* p = l->prim;
    printf("[");
    if (p != NULL) {
        do {
            printf("%d", p->info);
            p = p->prox;
            if (p != l->prim) {
                printf(" <-> ");
            }
        } while (p != l->prim);
    }
    printf("]\n");
}

void lst2_circ_libera(Lista2* l) {
    if (l->prim != NULL) {
        l->ult->prox = NULL;
    }
    lst2_libera(l);
}