#include <stdio.h>
#include <string.h>
#include "vetor_din.h"

void ler_texto(char* destino, int tam) {
    fgets(destino, tam, stdin);
    destino[strcspn(destino, "\n")] = '\0';
}

void mostrar_aluno(Aluno a) {
    printf("Nome: %s | Curso: %s | Matricula: %d | Nota: %.2f\n",
           a.nome, a.curso, a.matricular, a.nota);
}

int main(void) {
    VetorDin* turma = vd_cria(4);
    int opcao;
    do {
        printf("\n1 - Inserir aluno\n");
        printf("2 - Exibir todos os alunos\n");
        printf("3 - Remover aluno por matricula\n");
        printf("4 - Buscar aluno por nome\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();
        if (opcao == 1) {
            Aluno a;
            printf("Nome: ");
            ler_texto(a.nome, 50);
            printf("Curso: ");
            ler_texto(a.curso, 50);
            printf("Matricula: ");
            scanf("%d", &a.matricular);
            printf("Nota final: ");
            scanf("%f", &a.nota);
            getchar();
            vd_insere(turma, a);
            printf("Aluno cadastrado.\n");
        } else if (opcao == 2) {
            int i;
            int total = vd_tam(turma);
            if (total == 0) {
                printf("Nenhum aluno cadastrado.\n");
            } else {
                for (i = 0; i < total; i++) {
                    mostrar_aluno(vd_assa(turma, i));
                }
            }
        } else if (opcao == 3) {
            int mat, idx;
            printf("Matricula para remover: ");
            scanf("%d", &mat);
            getchar();
            idx = vd_remove_matricula(turma, mat);
            if (idx == -1) {
                printf("Aluno nao encontrado.\n");
            } else {
                printf("Aluno removido (indice %d). Capacidade atual: %d\n",
                       idx, vd_cap(turma));
            }
        } else if (opcao == 4) {
            char nome[50];
            int idx;
            printf("Nome para buscar: ");
            ler_texto(nome, 50);
            idx = vd_busca_nome(turma, nome);
            if (idx == -1) {
                printf("Aluno nao encontrado.\n");
            } else {
                Aluno a = vd_assa(turma, idx);
                mostrar_aluno(a);
            }
        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
    vd_libera(turma);
    return 0;
}