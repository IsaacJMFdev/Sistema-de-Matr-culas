#include <stdlib.h>
#include "listaDupla.h"

struct elemento {
    Aluno aluno;
    struct elemento* anterior;
    struct elemento* proximo;
};

Lista* cria_lista() {
    Lista* lista = (Lista*)malloc(sizeof(Lista));
    if (lista == NULL) return NULL;

    *lista = NULL;
    return lista;
}

void libera_lista(Lista* lista) {
    if (lista == NULL) return;

    struct elemento* atual = *lista;
    while (atual != NULL) {
        struct elemento* proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    free(lista);
}

int insere_lista_final(Lista* lista, Aluno aluno) {
    if (lista == NULL) return 0;

    struct elemento* novo = (struct elemento*)malloc(sizeof(struct elemento));
    if (novo == NULL) return 0;

    novo->aluno = aluno;
    novo->proximo = NULL;

    struct elemento* fim = *lista;
    if (fim == NULL) {
        novo->anterior = NULL;
        *lista = novo;
    } else {
        while (fim->proximo != NULL)
            fim = fim->proximo;
        fim->proximo = novo;
        novo->anterior = fim;
    }
    return 1;
}

int tamanho_lista(Lista* lista) {
    if (lista == NULL) return 0;
    int quantidade = 0;
    struct elemento* atual = *lista;
    while (atual != NULL) {
        quantidade++;
        atual = atual->proximo;
    }
    return quantidade;
}

int busca_lista_pos(Lista* lista, int pos, Aluno* aluno) {
    if (lista == NULL || aluno == NULL || pos < 0) return 0;

    int quantidade = tamanho_lista(lista);
    if (pos >= quantidade) return 0;

    struct elemento* atual;
    int indice;
    if (pos < quantidade / 2) {
        atual = *lista;
        for (indice = 0; indice < pos; indice++)
            atual = atual->proximo;
    } else {
        atual = *lista;
        for (indice = 0; indice < quantidade - 1; indice++)
            atual = atual->proximo;
        for (indice = quantidade - 1; indice > pos; indice--)
            atual = atual->anterior;
    }

    *aluno = atual->aluno;
    return 1;
}
