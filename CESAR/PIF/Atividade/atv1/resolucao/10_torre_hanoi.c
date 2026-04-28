/*Alunos:
Lucas Farias
Arthur Victor
*/

#include <stdio.h>
#include <stdlib.h>

#define MAX 32

typedef struct {
    int dados[MAX];
    int topo;
    char nome;
} Pilha;

static int total_movimentos = 0;

void empilhar(Pilha *p, int disco) {
    if (p->topo < MAX - 1) {
        p->topo++;
        p->dados[p->topo] = disco;
    } else {
        printf("Erro: Pilha %c cheia!\n", p->nome);
        exit(1);
    }
}

int desempilhar(Pilha *p) {
    if (p->topo >= 0) {
        int disco = p->dados[p->topo];
        p->topo--;
        return disco;
    }
    return -1;
}

int topo(const Pilha *p) {
    if (p->topo >= 0) {
        return p->dados[p->topo];
    }
    return -1;
}

void mover(Pilha *origem, Pilha *destino) {
    int disco = desempilhar(origem);
    if (disco == -1) {
        printf("Erro: Tentativa de mover disco de uma pilha vazia (%c).\n", origem->nome);
        exit(1);
    }
    int topo_destino = topo(destino);
    if (topo_destino != -1 && disco > topo_destino) {
        printf("Erro: Movimento invalido! Tentou colocar o disco %d sobre o disco %d na pilha %c.\n",
                disco, topo_destino, destino->nome);
        exit(1);
    }
    empilhar(destino, disco);
    printf("Mover disco %d de %c para %c\n", disco, origem->nome, destino->nome);
    total_movimentos++;
}

void hanoi(int n, Pilha *origem, Pilha *destino, Pilha *aux) {
    if (n > 0) {
        hanoi(n - 1, origem, aux, destino);
        mover(origem, destino);
        hanoi(n - 1, aux, destino, origem);
    }
}

int main(void) {
    int n;
    printf("N (1..10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 10) return 1;

    Pilha A = { .topo = -1, .nome = 'A' };
    Pilha B = { .topo = -1, .nome = 'B' };
    Pilha C = { .topo = -1, .nome = 'C' };

    for (int d = n; d >= 1; d--) empilhar(&A, d);

    hanoi(n, &A, &C, &B);

    printf("Total de movimentos: %d\n", total_movimentos);
    return 0;
}