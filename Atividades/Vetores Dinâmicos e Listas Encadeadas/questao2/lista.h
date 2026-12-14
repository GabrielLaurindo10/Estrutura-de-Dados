#ifndef LISTA_H
#define LISTA_H

/* Lista simplesmente encadeada (Exercicios 1 a 10) */
typedef struct listano {
    int info;
    struct listano* prox;
} ListaNo;

typedef struct lista {
    ListaNo* prim;
} Lista;

Lista* lst_cria(void);
void lst_libera(Lista* l);
void lst_insere(Lista* l, int v);
void lst_insere_fim(Lista* l, int v);
void lst_imprime(Lista* l);
void lst_imprime_circular(Lista* l);
int comprimento(Lista* l);                 /* Ex. 1 */
int maiores(Lista* l, int x);              /* Ex. 2 */
int ultimo(Lista* l);                      /* Ex. 3 */
void concatena(Lista* l1, Lista* l2);      /* Ex. 4 */
void retira_n(Lista* l, int x);            /* Ex. 5 */
Lista* separa(Lista* l, int x);            /* Ex. 6 */
Lista* merge(Lista* l1, Lista* l2);        /* Ex. 7 */
void inverte(Lista* l);                    /* Ex. 8 */
void para_circular(Lista* l);              /* Ex. 10 */

/* Exercicio 9: Lista de cadeias de caracteres (strings) */
typedef struct listano_str {
    char* info;
    struct listano_str* prox;
} ListaNoStr;

typedef struct lista_str {
    ListaNoStr* prim;
} ListaStr;

ListaStr* lst_str_cria(void);
void lst_str_insere_fim(ListaStr* l, char* s);
void lst_str_imprime(ListaStr* l);
void lst_str_libera(ListaStr* l);
ListaStr* copia(ListaStr* l);              /* Ex. 9 - iterativa */
ListaStr* copia_rec(ListaStr* l);          /* Ex. 9 - recursiva */

/* Exercicio 11: Lista duplamente encadeada */
typedef struct lista2no {
    int info;
    struct lista2no* ant;
    struct lista2no* prox;
} Lista2No;

typedef struct lista2 {
    Lista2No* prim;
    Lista2No* ult;
} Lista2;

Lista2* lst2_cria(void);
void lst2_insere_fim(Lista2* l, int v);
void lst2_imprime(Lista2* l);
void lst2_libera(Lista2* l);
void retira_inicio(Lista2* l);             /* Ex. 11 */
void retira_final(Lista2* l);              /* Ex. 11 */

/* Exercicio 12: Lista circular duplamente encadeada */
void lst2_circ_insere(Lista2* l, int v);   /* Ex. 12 */
void lst2_circ_retira(Lista2* l, int v);   /* Ex. 12 */
void lst2_circ_imprime(Lista2* l);
void lst2_circ_libera(Lista2* l);

#endif