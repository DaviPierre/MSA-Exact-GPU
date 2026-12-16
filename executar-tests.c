#include <stdio.h>
#include <string.h>
#include "tests-msa.h"
#include "big-tests-msa.h"
#include "msa-sequencial.h"

#define VERDE    "\033[32m"
#define VERMELHO "\033[31m"
#define RESET    "\033[0m"

int main(int argc, char *argv[]) {
    const CasoTesteMSA *testes = TESTES_MSA;
    size_t total = TOTAL_TESTES_MSA;
    size_t aprovados = 0;

    if (argc == 2 && strcmp(argv[1], "--big") == 0) {
        testes = BIG_TESTES_MSA;
        total = TOTAL_BIG_TESTES_MSA;
    } else if (argc != 1) {
        fprintf(stderr, "Uso: %s [--big]\n", argv[0]);
        return 2;
    }

    for (size_t i = 0; i < total; ++i) {
        const CasoTesteMSA *t = &testes[i];
        int obtido = msa_sequencial(t->s1, t->s2, t->s3);
        int ok = obtido == t->esperado;

        printf("[%s] %s: esperado=%d, obtido=%d (%s)\n",
               t->id, t->descricao, t->esperado, obtido,
               ok ? VERDE "OK" RESET : VERMELHO "ERRO" RESET);
        aprovados += (size_t)ok;
    }

    printf("Total: %zu/%zu testes aprovados\n", aprovados, total);
    return aprovados == total ? 0 : 1;
}
