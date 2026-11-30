#include "aluno.h"
typedef struct elemento* Pilha;
Pilha* cria_Pilha();
void libera_Pilha(Pilha* pilha);
int acessa_topo_Pilha(Pilha* pilha, Aluno *aluno);
int insere_Pilha(Pilha* pilha, Aluno aluno);
int remove_Pilha(Pilha* pilha);
int Pilha_vazia(Pilha* pilha);