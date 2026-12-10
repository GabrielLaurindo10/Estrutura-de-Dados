#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vetor_din.h"

struct vetordin {
    int n;
    int cap;
    int cap_inicial;
    Aluno* v;
};

static void vd_realoca(VetorDin* vd, int nova_cap) {
    Aluno* novo = (Aluno*) realloc(vd->v, nova_cap * sizeof(Aluno));
    if (novo == NULL) {
        printf("Erro de memoria.\n");
        exit(1);
    }
    vd->v = novo;
    vd->cap = nova_cap;
}

VetorDin* vd_cria(int tamanho) {
    VetorDin* vd = (VetorDin*) malloc(sizeof(VetorDin));
    if (vd == NULL) {
        printf("Erro de memoria.\n");
        exit(1);
    }
    if (tamanho < 1) {
        tamanho = 1;
    }
    vd->n = 0;
    vd->cap = tamanho;
    vd->cap_inicial = tamanho;
    vd->v = (Aluno*) malloc(tamanho * sizeof(Aluno));
    if (vd->v == NULL) {
        free(vd);
        printf("Erro de memoria.\n");
        exit(1);
    }
    return vd;
}

void vd_insere(VetorDin* vd, Aluno aluno) {
    if (vd->n == vd->cap) {
        vd_realoca(vd, vd->cap * 2);
    }
    vd->v[vd->n] = aluno;
    vd->n++;
}

int vd_tam(VetorDin* vd) {
    return vd->n;
}

int vd_cap(VetorDin* vet) {
    return vet->cap;
}

Aluno vd_assa(VetorDin* vd, int i) {
    return vd->v[i];
}

void vd_libera(VetorDin* vd) {
    free(vd->v);
    free(vd);
}

int vd_remove_matricula(VetorDin* vd, int matricula) {
    int pos = -1;
    int i;
    for (i = 0; i < vd->n; i++) {
        if (vd->v[i].matricular == matricula) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        return -1;
    }
    for (i = pos; i < vd->n - 1; i++) {
        vd->v[i] = vd->v[i + 1];
    }
    vd->n--;
    if (vd->cap > vd->cap_inicial && vd->n < vd->cap / 2.0) {
        int nova_cap = vd->cap / 2;
        if (nova_cap < vd->cap_inicial) {
            nova_cap = vd->cap_inicial;
        }
        vd_realoca(vd, nova_cap);
    }
    return pos;
}

int vd_busca_nome(VetorDin* vd, char* nome) {
    int i;
    for (i = 0; i < vd->n; i++) {
        if (strcmp(vd->v[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}