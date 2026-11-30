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

    while (*pilha != NULL) {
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

int insere_Pilha(Pilha* pilha, Aluno aluno) {
    if (pilha == NULL) return 0;

    struct elemento* novo = (struct elemento*)malloc(sizeof(struct elemento));
    if (novo == NULL) return 0;

    novo->aluno = aluno;
    novo->prox = *pilha;
    *pilha = novo;
    return 1;
}

int remove_Pilha(Pilha* pilha) {
    if (pilha == NULL || *pilha == NULL) return 0;

    struct elemento* removido = *pilha;
    *pilha = removido->prox;
    free(removido);
    return 1;
}

int Pilha_vazia(Pilha* pilha) {
    return pilha == NULL || *pilha == NULL;
}
