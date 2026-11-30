#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"
#include "hashTable.h"
#include "arvoreBinaria.h"
#include "filaDin.h"
#include "filaPrioridade.h"
#include "pilhaDin.h"
#include "listaDupla.h"

#define TABLE_SIZE 11

void lerOpcao(int* pointerOpcao) {
    int opcao;
    printf("|Digite a opção: ");
    scanf("%d", &opcao);
    *pointerOpcao = opcao;
}

void menu(int* pointerOpcao) {
    printf("=======+-Sistema de Secretaria-+=======\n");
    printf("|[1] - Cadastrar Aluno                |\n");
    printf("|[2] - Consultar Aluno                |\n");
    printf("|[3] - Listar Matrículas Ativas       |\n");
    printf("|[4] - Trancar Matrícula              |\n");
    printf("|[5] - Chegada para o Atendimento     |\n");
    printf("|[6] - Registrar Urgência             |\n");
    printf("|[7] - Atender Próximo                |\n");
    printf("|[8] - Despachar Requerimento         |\n");
    printf("|[9] - Relatório                      |\n");
    printf("|[0] - Sair                           |\n");
    printf("=======================================\n");
    lerOpcao(pointerOpcao);
}

void limparTela() {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}

// 1.
void cadastroAluno(Hash* tabelaAlunos, ArvBin* arvoreMatriculas) {
    Aluno alunoNovo;
    
    printf("Matrícula do aluno: ");
    scanf("%d", &alunoNovo.matricula);
    getchar();
    
    printf("Nome do aluno: ");
    fgets(alunoNovo.nome, sizeof(alunoNovo.nome), stdin);
    alunoNovo.nome[strcspn(alunoNovo.nome, "\n")] = '\0';
    
    printf("Nota 1: ");
    scanf("%f", &alunoNovo.nota1);
    
    printf("Nota 2: ");
    scanf("%f", &alunoNovo.nota2);
    
    printf("Nota 3: ");
    scanf("%f", &alunoNovo.nota3);
    
    limparTela();
    
    if(insertHash_EnderAberto(tabelaAlunos, alunoNovo) && insere_ArvBin(arvoreMatriculas, alunoNovo.matricula)) {
        printf("Aluno cadastrado com sucesso.\n");
    }
    else {
        printf("O cadastro de aluno falhou.\n");
    }
}

// 2.
void consultaAluno(Hash* tabelaAlunos) {
    Aluno alunoBuscado;
    int matriculaBuscada;
    
    printf("Digite a matríucla do aluno que busca: ");
    scanf("%d", &matriculaBuscada);
    
    if(buscaHash_EnderAberto(tabelaAlunos, matriculaBuscada, &alunoBuscado)) {
        limparTela();
        printf("|ALUNO ENCONTRADO:\n");
        printf("|Matrícula: %d\n", alunoBuscado.matricula);
        printf("|Nome: %s\n", alunoBuscado.nome);
        printf("|Nota 1: %.2f\n", alunoBuscado.nota1);
        printf("|Nota 2: %.2f\n", alunoBuscado.nota2);
        printf("|Nota 3: %.2f\n", alunoBuscado.nota3);
        printf("----------------------------------------\n");
    }
    else {
        printf("Aluno não encontrado.\n");
    }
}

// 3.
void listarMatriculasAtivas(ArvBin* arvoreMatriculas) {
    limparTela();
    printf("|Matrículas ativas: ");
    emOrdem(arvoreMatriculas);
    printf("\n------------------------------\n");
}

// 4.
void trancarMatricula(ArvBin* arvoreMatriculas) {
    int matricula;
    printf("Digite a matrícula que deseja trancar: ");
    scanf("%d", &matricula);

    limparTela();

    if (remove_ArvBin(arvoreMatriculas, matricula)) {
        printf("Matrícula [%d] trancada com sucesso.\n", matricula);
        return;
    }
    else {
        printf("Não foi possível realizar o trancamento da matrícula [%d].\n", matricula);
        return;
    }
}

// 5.
void chegadaParaAtendimento(Fila* filaAlunos, ArvBin* arvoreMatriculas, Hash* tabelaAlunos) {
    int matricula;
    Aluno alunoBuscado;

    printf("Digite a matrícula para registrar na fila: ");
    scanf("%d", &matricula);

    limparTela();

    // Procura o aluno na árvore
    if (consulta_ArvBin(arvoreMatriculas, matricula)) {
        // Procura o aluno na hash
        if (buscaHash_EnderAberto(tabelaAlunos, matricula, &alunoBuscado)) {
            // Se tudo ocorreu certo, insere na fila
            if(insereFila(filaAlunos, alunoBuscado)) {
                printf("Aluno registrado na fila de atendimento regular.\n");
            }
            else {
                printf("Não foi possível inserir o aluno na fila de atendimento regular.\n");
            }
        }
        else {
            printf("Aluno não cadastrado.\n");
        }
    }
    else {
        printf("Aluno não cadastrado ou com matrícula não ativa.\n");
        return;
    }
}

// 6.
void registrarUrgencia(FilaPrio* filaAlunosPrio, ArvBin* arvoreMatriculas, Hash* tabelaAlunos) {
    int matricula, prioridade;
    Aluno alunoBuscado;

    printf("Digite a matrícula para registrar na fila: ");
    scanf("%d", &matricula);

    printf("Digite a prioridade do aluno: ");
    scanf("%d", &prioridade);

    if (prioridade < 1 || prioridade > 5) {
        printf("Prioridade inválida. Informe um valor de 1 a 5.\n");
        return;
    }

    limparTela();

    if(consulta_ArvBin(arvoreMatriculas, matricula)) {
        if(buscaHash_EnderAberto(tabelaAlunos, matricula, &alunoBuscado)) {
            if(insere_FilaPrio(filaAlunosPrio, alunoBuscado.nome, prioridade)) {
                printf("Aluno %s adicionado na fila com prioridade %d.\n", alunoBuscado.nome, prioridade);
                return;
            }
            else {
                printf("Não foi possível adicionar o aluno na fila com prioridade.\n");
                return;
            }
        }
        else {
            printf("Aluno não registrado.\n");
            return;
        }
    }
    else {
        printf("Aluno não cadastrado ou com matrícula não ativa.\n");
        return;
    }
}

// 7.
void atenderProximo(FilaPrio* filaAlunosPrio, Fila* filaAlunos, Pilha* pilhaRequerimentos) {
    char nome[30];
    Aluno proximoAluno;

    if (!estaVazia_FilaPrio(filaAlunosPrio)) {
        if (consulta_FilaPrio(filaAlunosPrio, nome) && remove_FilaPrio(filaAlunosPrio))
            printf("Urgência atendida no balcão: %s.\n", nome);
        else
            printf("Não foi possível atender a urgência.\n");
        return;
    }

    if (!consultaFila(filaAlunos, &proximoAluno)) return;

    if (!insere_Pilha(pilhaRequerimentos, proximoAluno)) {
        printf("Não foi possível registrar o requerimento; o aluno permanece na fila.\n");
        return;
    }

    removeFila(filaAlunos);
    printf("Atendimento registrado para %s; requerimento aguardando despacho.\n", proximoAluno.nome);
}

// 8.
void despacharRequerimento(Pilha* pilhaRequerimentos, Lista* atendimentosConcluidos) {
    Aluno aluno;

    if (!acessa_topo_Pilha(pilhaRequerimentos, &aluno)) {
        printf("Não há requerimentos aguardando despacho.\n");
        return;
    }

    if (!insere_lista_final(atendimentosConcluidos, aluno)) {
        printf("Não foi possível concluir o despacho; o requerimento continua na pilha.\n");
        return;
    }

    remove_Pilha(pilhaRequerimentos);
    printf("Requerimento de %s despachado.\n", aluno.nome);
}

// 9.
void relatorio(Lista* atendimentosConcluidos) {
    int quantidade = tamanho_lista(atendimentosConcluidos);
    Aluno aluno;

    printf("===== Atendimentos concluídos =====\n");
    if (quantidade == 0) {
        printf("Nenhum atendimento concluído.\n");
        return;
    }

    for (int pos = 0; pos < quantidade; pos++) {
        if (busca_lista_pos(atendimentosConcluidos, pos, &aluno))
            printf("%d. %s (matrícula %d)\n", pos + 1, aluno.nome, aluno.matricula);
    }
}

// 0.
void freeAll(Hash* tabelaAlunos, ArvBin* arvoreMatriculas, Fila* filaAlunos,
             FilaPrio* filaAlunosPrio, Pilha* pilhaRequerimentos,
             Lista* atendimentosConcluidos) {
    liberarHash(tabelaAlunos);
    libera_ArvBin(arvoreMatriculas);
    liberaFila(filaAlunos);
    libera_FilaPrio(filaAlunosPrio);
    libera_Pilha(pilhaRequerimentos);
    libera_lista(atendimentosConcluidos);
}

int main(){
    Hash* tabelaAlunos = inicializarHash(TABLE_SIZE);
    ArvBin* arvoreMatriculas = cria_ArvBin();
    Fila* filaAlunos = criaFila();
    FilaPrio* filaAlunosPrio = cria_FilaPrio();
    Pilha* pilhaRequerimentos = cria_Pilha();
    Lista* atendimentosConcluidos = cria_lista();

    int opcao;
    int* pointerOpcao = &opcao;

    do {
        menu(pointerOpcao);
        switch (opcao) {
            case 1:
                limparTela();        
                cadastroAluno(tabelaAlunos, arvoreMatriculas);
                break;

            case 2:
                limparTela();
                consultaAluno(tabelaAlunos);
                break;

            case 3:
                limparTela();
                listarMatriculasAtivas(arvoreMatriculas);
                break;

            case 4:
                limparTela();
                trancarMatricula(arvoreMatriculas);
                break;

            case 5:
                limparTela();
                chegadaParaAtendimento(filaAlunos, arvoreMatriculas, tabelaAlunos);
                break;

            case 6:
                limparTela();
                registrarUrgencia(filaAlunosPrio, arvoreMatriculas, tabelaAlunos);
                break;

            case 7:
                limparTela();
                atenderProximo(filaAlunosPrio, filaAlunos, pilhaRequerimentos);
                break;

            case 8:
                limparTela();
                despacharRequerimento(pilhaRequerimentos, atendimentosConcluidos);
                break;

            case 9:
                limparTela();
                relatorio(atendimentosConcluidos);
                break;

            case 0:
                limparTela();
                freeAll(tabelaAlunos, arvoreMatriculas, filaAlunos, filaAlunosPrio,
                        pilhaRequerimentos, atendimentosConcluidos);
                printf("Fechando programa...\n");
                break;
            
            default:
                limparTela();
                printf("Opção Inválida, digite novamente.\n");
                break;
        }

    } while (opcao != 0);
}
