# MSA sequencial

Implementacao C11 do Codigo 6 e da Eq. 6.2 do TCC, com as condicoes de contorno aprovadas pelo autor.

- Match = 0, mismatch = 1, gap = 1.
- Origem = 0; eixos = 2 * indice * GAP; planos usam as transicoes validas da Eq. 6.2.
- Matriz completa, linearizada, liberada depois da leitura do escore final.
- Retorno -1 indica erro de entrada, tamanho ou alocacao.

## Execução

| Comando | Função |
|---|---|
| `make` | Compila o projeto |
| `make test` | Executa os 10 testes pequenos (5 a 15 caracteres) |
| `make big-test` | Executa os 10 testes maiores (50 a 100 caracteres) |
| `make check` | Verifica a sintaxe do executor |
| `make clean` | Remove o executável |
| `make rebuild` | Limpa e recompila o projeto |

O executor exibe **OK** em verde para os testes aprovados e **ERRO** em
vermelho quando o resultado obtido diverge do esperado.

## Justificativa matemática da inicialização da matriz de MSA

### 1. Contextualização

O algoritmo utiliza uma matriz tridimensional de programação dinâmica D, de dimensões (N+1) × (M+1) × (P+1), para armazenar os menores custos de alinhamento dos prefixos de três sequências. A Equação 6.2 do TCC (p. 56) estabelece sete transições possíveis para cada célula interna.

O modelo adotado atribui custo zero a matches, um a mismatches entre caracteres e um a cada lacuna introduzida em uma coluna. Preserva-se a equação original, inclusive os termos que acrescentam apenas GAP quando dois caracteres são alinhados com uma lacuna. Essa convenção não equivale estritamente ao Sum-of-Pairs tradicional descrito na Seção 3.1, pois não contabiliza separadamente todas as comparações entre caracteres e lacunas.

### 2. Condições de contorno

A origem representa o alinhamento de três prefixos vazios. Nos eixos, apenas uma sequência fornece caracteres; as demais fornecem duas lacunas por coluna. Assim, para manter o mesmo custo estabelecido pelos termos d5, d6 e d7 da Equação 6.2, adotam-se as seguintes condições:

$$
\begin{aligned}
D(0,0,0)&=0\\
D(i,0,0)&=2i\cdot gap\\
D(0,j,0)&=2j\cdot gap\\
D(0,0,k)&=2k\cdot gap
\end{aligned}
$$

### 3. Demonstração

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

### 4. Motivação da alteração

A inicialização anterior, indice × GAP, cobrava apenas uma unidade por coluna nos eixos, enquanto a transição equivalente no interior cobrava duas. Isso introduzia uma penalização diferenciada para determinadas lacunas iniciais, sem previsão na função de custo da Equação 6.2.

A alteração para 2 × indice × GAP elimina essa discrepância, preserva a uniformidade da recorrência e permite interpretar D(N,M,P) como o menor custo global segundo o modelo de pontuação escolhido. Não há alteração nas sete transições internas nem introdução de uma nova função de pontuação.

### 5. Implementação em C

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

## Suítes de testes

Cada caso contém três sequências de DNA e o escore ótimo esperado, calculado
segundo a recorrência e as condições de contorno aprovadas.

### Testes pequenos — 5 a 15 caracteres

Arquivo: [imports/tests-msa.h](imports/tests-msa.h). Executar com `make test`.

Cada célula de sequência apresenta a entrada e seu comprimento entre parênteses.

| ID | Caso | S1 | S2 | S3 | Escore esperado |
|---|---|---|---|---|---:|
| T01 | Sequências idênticas | `ACGTA` (5) | `ACGTA` (5) | `ACGTA` (5) | 0 |
| T02 | Substituição pontual | `ACGTA` (5) | `ACCTA` (5) | `ACGTA` (5) | 2 |
| T03 | Divergência completa | `AAAAA` (5) | `CCCCC` (5) | `GGGGG` (5) | 15 |
| T04 | Inserção | `ACGTAC` (6) | `ACGTTAC` (7) | `ACGTAC` (6) | 2 |
| T05 | Remoção | `ACGTTAC` (7) | `ACGTAC` (6) | `ACGTAC` (6) | 2 |
| T06 | Comprimentos diferentes | `ACGTA` (5) | `ACGTACG` (7) | `ACGTACGTA` (9) | 6 |
| T07 | Caracteres repetidos | `AAAAAAA` (7) | `AAAAAA` (6) | `AAAAA` (5) | 3 |
| T08 | Ordem invertida | `ACGTACGT` (8) | `TGCATGCA` (8) | `ACGTACGT` (8) | 11 |
| T09 | Múltiplas substituições | `AACCGGTTAA` (10) | `AACCGATTAA` (10) | `AACCGGTCAA` (10) | 4 |
| T10 | Tamanho máximo (15) | `ACGTACGTACGTACG` (15) | `ACGTACGTACGTACA` (15) | `ACGTACGTACGTACC` (15) | 3 |

### Testes maiores — B01 a B10 (50 a 100 caracteres)

Arquivo: [imports/big-tests-msa.h](imports/big-tests-msa.h). Executar com `make big-test`.

As entradas são sintéticas e fixas no alfabeto DNA. O executor seleciona a suíte maior com `--big` (B01 a B20).
Os resultados esperados foram calculados independentemente, por relaxação
das sete transições em ordem crescente de i+j+k, contando cada lacuna e
cada mismatch entre caracteres. A implementação sequencial e os testes
originais permanecem inalterados.

| ID | Caso | Tam. S1 | Tam. S2 | Tam. S3 | Escore esperado |
|---|---|---:|---:|---:|---:|
| B01 | Sequências idênticas | 50 | 50 | 50 | 0 |
| B02 | Substituição pontual | 55 | 55 | 55 | 2 |
| B03 | Divergência completa | 60 | 60 | 60 | 180 |
| B04 | Inserção interna | 65 | 66 | 65 | 2 |
| B05 | Remoção de cinco caracteres | 72 | 67 | 72 | 5 |
| B06 | Comprimentos diferentes | 50 | 75 | 100 | 75 |
| B07 | Repetições | 95 | 85 | 70 | 35 |
| B08 | Ordem invertida | 80 | 80 | 80 | 68 |
| B09 | Múltiplas substituições | 90 | 90 | 90 | 22 |
| B10 | Divergência aleatória | 100 | 100 | 100 | 133 |

### Testes maiores — B11 a B20 (600 a 700 caracteres)

Os casos foram acrescentados ao mesmo vetor `BIG_TESTES_MSA` em
[imports/big-tests-msa.h](imports/big-tests-msa.h). As três sequências de cada
teste têm entre 600 e 700 caracteres. As entradas são sintéticas, fixas e
não dependem de geração aleatória durante a execução.

Os escores foram calculados por uma implementação independente da recorrência
que mantém apenas dois planos consecutivos da matriz para reduzir o custo de
memória da referência. A implementação sequencial do TCC continua preenchendo
a matriz completa.

| ID | Caso | Tam. S1 | Tam. S2 | Tam. S3 | Escore esperado |
|---|---|---:|---:|---:|---:|
| B11 | Sequências idênticas | 600 | 600 | 600 | 0 |
| B12 | Substituição pontual | 610 | 610 | 610 | 2 |
| B13 | Divergência completa | 620 | 620 | 620 | 1860 |
| B14 | Inserção interna de 20 caracteres | 630 | 650 | 630 | 40 |
| B15 | Remoção de 30 caracteres | 650 | 620 | 650 | 30 |
| B16 | Comprimentos diferentes | 600 | 650 | 700 | 150 |
| B17 | Caracteres repetidos | 690 | 665 | 640 | 75 |
| B18 | Ordem invertida | 680 | 680 | 680 | 607 |
| B19 | Múltiplas substituições | 690 | 690 | 690 | 85 |
| B20 | Divergência aleatória | 700 | 700 | 700 | 888 |

### Custo de memória

A matriz completa possui `(N+1)*(M+1)*(P+1)` células. Considerando
`sizeof(int) = 4` bytes:

| Comprimentos iguais | Células | Memória da matriz |
|---|---:|---:|
| 600 | 217.081.801 | 0,81 GiB |
| 700 | 344.472.101 | 1,28 GiB |

O consumo é por caso, pois a matriz é liberada antes do próximo teste.
O consumo total do processo pode ser maior. A execução de `make big-test`
agora realiza os vinte casos em sequência e demanda significativamente mais
tempo que a versão anterior. Não foram modificadas as flags do Makefile.

## Validação

A validação da implementação sequencial do algoritmo de MSA foi realizada por meio de duas suítes de testes automatizados, totalizando 30 casos de teste. O objetivo é verificar a corretude das pontuações obtidos e analisar o comportamento do algoritmo diante de diferentes comprimentos e composições de sequências.

Para cada caso, são apresentados os comprimentos das três sequências, a pontuação esperada, a pontuação obtida, o tempo de execução em milissegundos e o status de aprovação.

### Testes de controle

Esta suíte é composta por 10 casos de teste com sequências de 5 a 15 caracteres, destinados à verificação das funcionalidades fundamentais do algoritmo e da aplicação correta da equação de recorrência.

![Resultados dos testes de controle](./pictures/tests.png)

### Testes de limites

Esta suíte é composta por 20 casos de teste, com sequências distribuídas em duas faixas de comprimento: de 50 a 100 caracteres e de 600 a 700 caracteres. Seu objetivo é avaliar a corretude do algoritmo diante de instâncias maiores, bem como observar o impacto do crescimento das sequências sobre o tempo de execução.

![Resultados dos testes de limites](./pictures/big-tests.png)

Os resultados obtidos estabelecem uma referência inicial para a validação das futuras implementações paralelas em CUDA. Os tempos registrados também servirão de subsídio para os experimentos de desempenho e as análises de aceleração (*speedup*).
