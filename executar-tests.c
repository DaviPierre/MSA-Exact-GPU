#include <stdio.h>
#include "tests-msa.h"
#include "msa-sequencial.h"

#define VERDE    "\033[32m"
#define VERMELHO "\033[31m"
#define RESET    "\033[0m"

int main(void) {
    size_t aprovados = 0;

    for (size_t i = 0; i < TOTAL_TESTES_MSA; ++i) {
        const CasoTesteMSA *t = &TESTES_MSA[i];

        int obtido = msa_sequencial(t->s1, t->s2, t->s3);
        int ok = obtido == t->esperado;

        printf("[%s] %s: esperado=%d, obtido=%d (%s)\n",
               t->id,
               t->descricao,
               t->esperado,
               obtido,
               ok ? VERDE "OK" RESET : VERMELHO "ERRO" RESET);

        aprovados += (size_t)ok;
    }

    printf("Total: %zu/%zu testes aprovados\n",
           aprovados, (size_t)TOTAL_TESTES_MSA);

    return aprovados == TOTAL_TESTES_MSA ? 0 : 1;
}
