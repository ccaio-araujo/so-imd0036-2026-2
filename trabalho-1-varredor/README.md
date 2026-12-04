# Trabalho 1 — Varredor (Conjectura de Collatz com threads e processos)

Programa que calcula, para cada inteiro do intervalo `[A, B]`, o número de passos da Conjectura de Collatz,
dividindo o trabalho entre `W` threads (pthreads) ou `W` processos (`fork`) e medindo os tempos para
analisar desbalanceamento, saturação de CPUs e a parte não paralelizável (Lei de Amdahl).


## O que o trabalho pedia
Medir separadamente quatro efeitos de dividir um problema entre várias unidades de execução, usando uma carga propositalmente irregular:
1. o custo de criar threads e processos;
2. o tempo total ser o do filho mais lento (desbalanceamento);
3. a falta de CPUs livres, quando o sistema operacional passa a revezar as unidades;
4. a parte do programa que não é dividida.

Foram 16 execuções (W = 1, 2, 4 e 8 × thread e processo × bloco e cíclico) e um relatório que responde a quatro questões com os dados medidos.

## Compilar
```bash
make
```
(usa `g++ -O3 -Wall -pthread`)

## Executar
```bash
./varredor <A> <B> <W> <modo> <particao> <arquivo_saida>
```

| Argumento | Valores |
|---|---|
| `W` | 1, 2, 4 ou 8 |
| `modo` | `thread` ou `processo` |
| `particao` | `bloco` ou `ciclico` |

Exemplo:
```bash
./varredor 12 20 3 thread bloco parcial.csv
```

Saída (uma linha):
`modo,particao,W,L,tempo_total,tempo_max_filho,tempo_min_filho,tempo_agregacao`
(tempos em segundos, notação científica com 2 casas; com `W=1` os campos dos filhos ficam `-1`).

## Rodar as 16 configurações
```bash
./scripts/rodar_testes.sh <M>        # M = 6 últimos dígitos da matrícula; A = 100000000 + M, B = 8000000000
```
Gera `resultados/resultados_gerais.csv`.

## Estrutura
```
src/varredor.cpp     código-fonte
Makefile
scripts/             script que roda todas as configurações
resultados/          CSVs brutos das execuções
docs/                enunciado e relatório (PDF)
```

## Vídeo
https://youtu.be/uQc399w3wCs
