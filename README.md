# MSA sequencial

Implementacao C11 do Codigo 6 e da Eq. 6.2 do TCC, com as condicoes de contorno aprovadas pelo autor.

- Match = 0, mismatch = 1, gap = 1.
- Origem = 0; eixos = 2 * indice * GAP; planos usam as transicoes validas da Eq. 6.2.
- Matriz completa, linearizada, liberada depois da leitura do escore final.
- Retorno -1 indica erro de entrada, tamanho ou alocacao.

## Execucao

`make test` compila e executa a suite original. `make clean` remove o executavel.


# Justificativa matemática da inicialização da matriz de MSA

**Contexto:** implementação sequencial do alinhamento múltiplo exato de três sequências — TCC de Davi Pierre, Universidade de Brasília.

**Decisão aprovada em:** 7 de dezembro de 2026.

## 1. Contextualização

O algoritmo utiliza uma matriz tridimensional de programação dinâmica D, de dimensões (N+1) × (M+1) × (P+1), para armazenar os menores custos de alinhamento dos prefixos de três sequências. A Equação 6.2 do TCC (p. 56) estabelece sete transições possíveis para cada célula interna.

O modelo adotado atribui custo zero a matches, um a mismatches entre caracteres e um a cada lacuna introduzida em uma coluna. Preserva-se a equação original, inclusive os termos que acrescentam apenas GAP quando dois caracteres são alinhados com uma lacuna. Essa convenção não equivale estritamente ao Sum-of-Pairs tradicional descrito na Seção 3.1, pois não contabiliza separadamente todas as comparações entre caracteres e lacunas.

## 2. Condições de contorno

A origem representa o alinhamento de três prefixos vazios. Nos eixos, apenas uma sequência fornece caracteres; as demais fornecem duas lacunas por coluna. Assim, para manter o mesmo custo estabelecido pelos termos d5, d6 e d7 da Equação 6.2, adotam-se as seguintes condições:

$$
\begin{aligned}
D(0,0,0)&=0\\
D(i,0,0)&=2i\cdot gap\\
D(0,j,0)&=2j\cdot gap\\
D(0,0,k)&=2k\cdot gap
\end{aligned}
$$

## 3. Demonstração

No eixo i, a única transição válida é o avanço de um caractere de S1. Conforme o termo d5:

$$D(i,0,0)=D(i-1,0,0)+2gap.$$

Partindo de D(0,0,0)=0, por indução, obtém-se:

$$D(i,0,0)=2i\cdot gap.$$

O mesmo raciocínio aplica-se aos eixos j e k pelos termos d6 e d7. Os três planos de contorno são preenchidos pelas transições válidas da mesma recorrência, sem acessar índices negativos.

Por exemplo, para cinco caracteres em S1 e prefixos vazios em S2 e S3:

```text
S1: A C G T A
S2: - - - - -
S3: - - - - -
```

Há dez lacunas, portanto o custo é 10 para GAP=1.

## 4. Motivação da alteração

A inicialização anterior, indice × GAP, cobrava apenas uma unidade por coluna nos eixos, enquanto a transição equivalente no interior cobrava duas. Isso introduzia uma penalização diferenciada para determinadas lacunas iniciais, sem previsão na função de custo da Equação 6.2.

A alteração para 2 × indice × GAP elimina essa discrepância, preserva a uniformidade da recorrência e permite interpretar D(N,M,P) como o menor custo global segundo o modelo de pontuação escolhido. Não há alteração nas sete transições internas nem introdução de uma nova função de pontuação.

## 5. Implementação em C

A alteração está restrita à inicialização dos eixos na função `inicializar_matriz()`:

```c
D[0] = 0;
for (size_t i = 1; i <= N; ++i)
    D[indice_linear(i, 0, 0, M, P)] = (int)i * 2 * GAP;
for (size_t j = 1; j <= M; ++j)
    D[indice_linear(0, j, 0, M, P)] = (int)j * 2 * GAP;
for (size_t k = 1; k <= P; ++k)
    D[indice_linear(0, 0, k, M, P)] = (int)k * 2 * GAP;
```

A matriz permanece integralmente alocada e preenchida em memória antes da extração do escore final. A alteração não modifica a complexidade assintótica do algoritmo.

## 6. Validação experimental

A execução de `make test` após a alteração produziu 10/10 testes aprovados, sem necessidade de alterar os valores esperados da suíte original. Em particular, T07 voltou a retornar 3 e T08 voltou a retornar 11, conforme os resultados esperados. Essa bateria constitui evidência de corretude nos casos avaliados, não uma demonstração exaustiva da implementação.

## 7. Referência interna

PIERRE, Davi. *Alinhamento Múltiplo de 3 Sequências Usando Unidades de Processamento Gráfico*. Universidade de Brasília, 2026. Seções 3.1 e 3.1.2 (Código 6), pp. 35–38, e Seção 6.2 (Equação 6.2), pp. 55–56.

A decisão deverá ser preservada nas futuras implementações paralelas para garantir que as comparações de corretude e desempenho utilizem a mesma especificação matemática.
