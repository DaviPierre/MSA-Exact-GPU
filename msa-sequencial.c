#include "msa-sequencial.h"
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { MATCH = 0, MISMATCH = 1, GAP = 1 };

static size_t indice_linear(size_t i, size_t j, size_t k, size_t M, size_t P)
{
    // Matriz (N+1) x (M+1) x (P+1), em memoria contigua.
    // Formula: index(i,j,k) = i*(M+1)*(P+1) + j*(P+1) + k.
    
    return i * (M + 1) * (P + 1) + j * (P + 1) + k;
}

static int custo_par(char a, char b)
{
    if (a == b) {return MATCH;}

    else{return MISMATCH;}
}

static int minimo(int a, int b)
{
    if(a < b){return a;}

    else{return b;}
}

static void inicializar_matriz(int *D, const char *s1, const char *s2, const char *s3, size_t N, size_t M, size_t P)
{
    D[0] = 0;
    // Condicoes de contorno explicitamente aprovadas pelo autor. 
    for (size_t i = 1; i <= N; ++i)
        D[indice_linear(i,0,0,M,P)] = (int)i * 2 * GAP;
    for (size_t j = 1; j <= M; ++j)
        D[indice_linear(0,j,0,M,P)] = (int)j * 2 * GAP;
    for (size_t k = 1; k <= P; ++k)
        D[indice_linear(0,0,k,M,P)] = (int)k * 2 * GAP;

    // Planos: somente as tres transicoes validas da Eq. 6.2.
    // Dois caracteres: custo_par + GAP; um caractere: 2*GAP.
     
    for (size_t i = 1; i <= N; ++i)
        for (size_t j = 1; j <= M; ++j) {
            int a = D[indice_linear(i-1,j-1,0,M,P)] + custo_par(s1[i-1],s2[j-1]) + GAP;
            int b = D[indice_linear(i-1,j,0,M,P)] + 2*GAP;
            int c = D[indice_linear(i,j-1,0,M,P)] + 2*GAP;
            D[indice_linear(i,j,0,M,P)] = minimo(a,minimo(b,c));
        }
    for (size_t i = 1; i <= N; ++i)
        for (size_t k = 1; k <= P; ++k) {
            int a = D[indice_linear(i-1,0,k-1,M,P)] + custo_par(s1[i-1],s3[k-1]) + GAP;
            int b = D[indice_linear(i-1,0,k,M,P)] + 2*GAP;
            int c = D[indice_linear(i,0,k-1,M,P)] + 2*GAP;
            D[indice_linear(i,0,k,M,P)] = minimo(a,minimo(b,c));
        }
    for (size_t j = 1; j <= M; ++j)
        for (size_t k = 1; k <= P; ++k) {
            int a = D[indice_linear(0,j-1,k-1,M,P)] + custo_par(s2[j-1],s3[k-1]) + GAP;
            int b = D[indice_linear(0,j-1,k,M,P)] + 2*GAP;
            int c = D[indice_linear(0,j,k-1,M,P)] + 2*GAP;
            D[indice_linear(0,j,k,M,P)] = minimo(a,minimo(b,c));
        }
}

int msa_sequencial(const char *s1, const char *s2, const char *s3)
{
    if (!s1 || !s2 || !s3) return -1;
    size_t N = strlen(s1), M = strlen(s2), P = strlen(s3);
    // Limite conservador para evitar overflow dos custos inteiros
    size_t limite = INT_MAX / 3;
    if (N > limite || M > limite - N || P > limite - N - M) return -1;
    if (N+1 > SIZE_MAX/(M+1)) return -1;
    size_t total = (N+1)*(M+1);
    if (total > SIZE_MAX/(P+1)) return -1;
    total *= P+1;
    if (total > SIZE_MAX/sizeof(int)) return -1;
    int *D = malloc(total * sizeof *D);
    if (!D) return -1;

    inicializar_matriz(D,s1,s2,s3,N,M,P);

    // Codigo 6 e Eq. 6.2: preenchimento integral do interior.
    for (size_t i = 1; i <= N; ++i)
        for (size_t j = 1; j <= M; ++j)
            for (size_t k = 1; k <= P; ++k) {
                int cij = custo_par(s1[i-1],s2[j-1]);
                int cik = custo_par(s1[i-1],s3[k-1]);
                int cjk = custo_par(s2[j-1],s3[k-1]);
                int d1 = D[indice_linear(i-1,j-1,k-1,M,P)] + cij + cik + cjk;
                int d2 = D[indice_linear(i-1,j-1,k,M,P)] + cij + GAP;
                int d3 = D[indice_linear(i-1,j,k-1,M,P)] + cik + GAP;
                int d4 = D[indice_linear(i,j-1,k-1,M,P)] + cjk + GAP;
                int d5 = D[indice_linear(i-1,j,k,M,P)] + 2*GAP;
                int d6 = D[indice_linear(i,j-1,k,M,P)] + 2*GAP;
                int d7 = D[indice_linear(i,j,k-1,M,P)] + 2*GAP;
                D[indice_linear(i,j,k,M,P)] = minimo(minimo(minimo(d1,d2),minimo(d3,d4)),minimo(minimo(d5,d6),d7));
            }

    // A matriz inteira existe em memoria ate a leitura do resultado
    int optimal_score = D[indice_linear(N,M,P,M,P)];
    free(D);
    return optimal_score;
}
