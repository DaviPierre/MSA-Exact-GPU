
#include <stdio.h>
#include "imports/tests-msa.h"

// Exepmlo da implementação do algorítimo sequencial
extern int msa_sequencial(const char *s1, const char *s2, const char *s3);

int main(void) {
    size_t aprovados = 0;
    for (size_t i = 0; i < TOTAL_TESTES_MSA; ++i) {
        const CasoTesteMSA *t = &TESTES_MSA[i];
        int obtido = msa_sequencial(t->s1, t->s2, t->s3);
        int ok = obtido == t->esperado;
        printf("[%s] %s: esperado=%d, obtido=%d (%s)\n",
               t->id, t->descricao, t->esperado, obtido,
               ok ? "PASSOU" : "FALHOU");
        aprovados += (size_t)ok;
    }
    printf("Total: %zu/%zu testes aprovados\n", aprovados, (size_t)TOTAL_TESTES_MSA);
    return aprovados == TOTAL_TESTES_MSA ? 0 : 1;
}

