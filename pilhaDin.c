#include <stdio.h>
#include <stdlib.h>
#include "pilhaDin.h"
#include "aluno.h"

struct elemento {
    Aluno aluno;
    struct elemento *prox;
};

Pilha* cria_Pilha() {
    Pilha* pilha = (Pilha*)malloc(sizeof(Pilha));
    if (pilha != NULL)
        *pilha = NULL;
    return pilha;
}

void libera_Pilha(Pilha* pilha) {
    if (pilha == NULL) return;

    struct elemento* no;

    while (pilha != NULL) {
        no = *pilha;
        *pilha = (*pilha)->prox;
        free(no);
    }

    free(pilha);
}

int acessa_topo_Pilha(Pilha* pilha, Aluno *aluno) {
    if (pilha == NULL) return 0;
    if(*pilha == NULL) return 0;

    *aluno = (*pilha)->aluno;
    return 1;
}