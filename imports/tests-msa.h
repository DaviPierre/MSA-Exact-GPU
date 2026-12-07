#ifndef TESTES_MSA_H
#define TESTES_MSA_H

#include <stddef.h>

typedef struct {
    const char *id;
    const char *descricao;
    const char *s1;
    const char *s2;
    const char *s3;
    int esperado;
} CasoTesteMSA;

 // match=0, mismatch=1, gap=1.
static const CasoTesteMSA TESTES_MSA[] = {
    {"T01", "Sequencias identicas", "ACGTA", "ACGTA", "ACGTA", 0},
    {"T02", "Substituicao", "ACGTA", "ACCTA", "ACGTA", 2},
    {"T03", "Divergencia completa", "AAAAA", "CCCCC", "GGGGG", 15},
    {"T04", "Insercao", "ACGTAC", "ACGTTAC", "ACGTAC", 2},
    {"T05", "Remocao", "ACGTTAC", "ACGTAC", "ACGTAC", 2},
    {"T06", "Comprimentos diferentes", "ACGTA", "ACGTACG", "ACGTACGTA", 6},
    {"T07", "Caracteres repetidos", "AAAAAAA", "AAAAAA", "AAAAA", 3},
    {"T08", "Ordem invertida", "ACGTACGT", "TGCATGCA", "ACGTACGT", 11},
    {"T09", "Multiplas substituicoes", "AACCGGTTAA", "AACCGATTAA", "AACCGGTCAA", 4},
    {"T10", "Tamanho 15", "ACGTACGTACGTACG", "ACGTACGTACGTACA", "ACGTACGTACGTACC", 3}
};

#define TOTAL_TESTES_MSA (sizeof(TESTES_MSA) / sizeof(TESTES_MSA[0]))

#endif

