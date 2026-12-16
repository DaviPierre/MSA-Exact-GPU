#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "tests-msa.h"
#include "big-tests-msa.h"
#include "msa-sequencial.h"

#define VERDE    "\033[32m"
#define VERMELHO "\033[31m"
#define RESET    "\033[0m"

/* Converte a diferenca entre duas leituras do relogio em milissegundos. */
static double tempo_ms(struct timespec inicio, struct timespec fim) {
    return (double)(fim.tv_sec - inicio.tv_sec) * 1000.0
         + (double)(fim.tv_nsec - inicio.tv_nsec) / 1000000.0;
}

/* Escreve um campo textual com aspas e escape de aspas internas no CSV. */
static void csv_texto(FILE *csv, const char *texto) {
    fputc('"', csv);
    for (; *texto; ++texto) {
        if (*texto == '"') fputc('"', csv);
        fputc(*texto, csv);
    }
    fputc('"', csv);
}

int main(int argc, char *argv[]) {
    const CasoTesteMSA *testes = TESTES_MSA;
    size_t total = TOTAL_TESTES_MSA;
    size_t aprovados = 0;
    double tempo_total_ms = 0.0;
    const char *arquivo_csv = "resultados-testes.csv";

    if (argc == 2 && strcmp(argv[1], "--big") == 0) {
        testes = BIG_TESTES_MSA;
        total = TOTAL_BIG_TESTES_MSA;
        arquivo_csv = "resultados-big-tests.csv";
    } else if (argc != 1) {
        fprintf(stderr, "Uso: %s [--big]\n", argv[0]);
        return 2;
    }

    /* Cada execucao grava somente os resultados da suite selecionada. */
    FILE *csv = fopen(arquivo_csv, "w");
    if (!csv) {
        perror(arquivo_csv);
        return 2;
    }

    fprintf(csv, "id,descricao,n,m,p,esperado,obtido,tempo_ms,status\n");
    if (fflush(csv) == EOF) {
        perror(arquivo_csv);
        fclose(csv);
        return 2;
    }

    printf("%-4s | %-36s | %3s | %3s | %3s | %8s | %8s | %13s | %s\n",
           "ID", "Caso", "S1", "S2", "S3", "Esperado", "Obtido",
           "Tempo (ms)", "Status");
    puts("-----+--------------------------------------+-----+-----+-----+----------+----------+---------------+-------");
    fflush(stdout);

    for (size_t i = 0; i < total; ++i) {
        const CasoTesteMSA *t = &testes[i];
        size_t n = strlen(t->s1), m = strlen(t->s2), p = strlen(t->s3);
        struct timespec inicio, fim;

        /* Mede somente a chamada completa do algoritmo sequencial. */
        if (clock_gettime(CLOCK_MONOTONIC, &inicio) != 0) {
            perror("clock_gettime");
            fclose(csv);
            return 2;
        }
        int obtido = msa_sequencial(t->s1, t->s2, t->s3);
        if (clock_gettime(CLOCK_MONOTONIC, &fim) != 0) {
            perror("clock_gettime");
            fclose(csv);
            return 2;
        }

        double duracao = tempo_ms(inicio, fim);
        int ok = obtido == t->esperado;
        const char *status = ok ? "OK" : "ERRO";
        aprovados += (size_t)ok;
        tempo_total_ms += duracao;

        printf("%-4s | %-36s | %3zu | %3zu | %3zu | %8d | %8d | %13.6f | %s\n",
               t->id, t->descricao, n, m, p, t->esperado, obtido, duracao,
               ok ? VERDE "OK" RESET : VERMELHO "ERRO" RESET);
        fflush(stdout);

        fprintf(csv, "%s,", t->id);
        csv_texto(csv, t->descricao);
        fprintf(csv, ",%zu,%zu,%zu,%d,%d,%.6f,%s\n",
                n, m, p, t->esperado, obtido, duracao, status);
        /* Preserva resultados ja obtidos durante testes demorados. */
        if (fflush(csv) == EOF || ferror(csv)) {
            perror(arquivo_csv);
            fclose(csv);
            return 2;
        }
    }

    if (fclose(csv) == EOF) {
        perror(arquivo_csv);
        return 2;
    }
    printf("\nTotal: %zu/%zu testes aprovados\n", aprovados, total);
    printf("Tempo total dos alinhamentos: %.6f ms (%.6f s)\n",
           tempo_total_ms, tempo_total_ms / 1000.0);
    printf("CSV: %s\n", arquivo_csv);

    return aprovados == total ? 0 : 1;
}
