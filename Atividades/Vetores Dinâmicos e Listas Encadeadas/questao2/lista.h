#ifndef LISTA_H
#define LISTA_H

typedef struct listano ListaNo;
typedef struct lista Lista;

struct listano {
    int info;
    ListaNo* prox;
};

struct lista {
    ListaNo* prim;
};

Lista* lst_cria(void);
void lst_libera(Lista* l);
void lst_insere(Lista* l, int v);
void lst_imprime(Lista* l);
int lst_comprimento(Lista* l);                 /* Ex. 1 */
int lst_maiores(Lista* l, int x);              /* Ex. 2 */
ListaNo* lst_ultimo(Lista* l);                 /* Ex. 3 */
void lst_concatena(Lista* l1, Lista* l2);      /* Ex. 4 */
void lst_retira_n(Lista* l, int x);            /* Ex. 5 */
Lista* lst_separa(Lista* l, int x);            /* Ex. 6 */
Lista* lst_merge(Lista* l1, Lista* l2);        /* Ex. 7 */
void lst_inverte(Lista* l);                    /* Ex. 8 */
int lst_igual(Lista* l1, Lista* l2);           /* Ex. 9 */
Lista* lst_copia(Lista* l);                    /* Ex. 10 */
void lst_insere_fim(Lista* l, int v);          /* Ex. 11 */
void lst_retira_ultimo(Lista* l);              /* Ex. 12 */

#endif