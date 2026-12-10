#include <stdio.h>
#include "lista.h"

int main(void) {
    Lista* a = lst_cria();
    Lista* b = lst_cria();
    Lista* resto;
    Lista* intercalada;
    Lista* copia;
    ListaNo* ult;
    lst_insere_fim(a, 10);
    lst_insere_fim(a, 20);
    lst_insere_fim(a, 30);
    lst_insere_fim(a, 20);
    printf("Lista A: ");
    lst_imprime(a);
    printf("1) Comprimento: %d\n", lst_comprimento(a));
    printf("2) Maiores que 15: %d\n", lst_maiores(a, 15));
    ult = lst_ultimo(a);
    if (ult != NULL) {
        printf("3) Ultimo: %d\n", ult->info);
    }
    lst_insere_fim(b, 40);
    lst_insere_fim(b, 50);
    lst_concatena(a, b);
    printf("4) A concatenada com B: ");
    lst_imprime(a);
    lst_retira_n(a, 20);
    printf("5) Sem o valor 20: ");
    lst_imprime(a);
    resto = lst_separa(a, 30);
    printf("6) Apos separar em 30 -> A: ");
    lst_imprime(a);
    printf("   Resto: ");
    lst_imprime(resto);
    intercalada = lst_merge(a, resto);
    printf("7) Merge de A e Resto: ");
    lst_imprime(intercalada);
    lst_inverte(intercalada);
    printf("8) Intercalada invertida: ");
    lst_imprime(intercalada);
    copia = lst_copia(intercalada);
    printf("9) Copia igual a intercalada? %d\n", lst_igual(intercalada, copia));
    printf("10) Copia: ");
    lst_imprime(copia);
    lst_insere_fim(copia, 99);
    printf("11) Copia com 99 no fim: ");
    lst_imprime(copia);
    lst_retira_ultimo(copia);
    printf("12) Copia sem o ultimo: ");
    lst_imprime(copia);
    lst_libera(a);
    lst_libera(b);
    lst_libera(resto);
    lst_libera(intercalada);
    lst_libera(copia);
    return 0;
}