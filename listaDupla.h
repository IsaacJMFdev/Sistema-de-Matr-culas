#ifndef LISTA_DUPLA_H
#define LISTA_DUPLA_H

#include "aluno.h"

typedef struct elemento* Lista;

Lista* cria_lista();
void libera_lista(Lista* lista);
int insere_lista_final(Lista* lista, Aluno aluno);
int tamanho_lista(Lista* lista);
int busca_lista_pos(Lista* lista, int pos, Aluno* aluno);

#endif
