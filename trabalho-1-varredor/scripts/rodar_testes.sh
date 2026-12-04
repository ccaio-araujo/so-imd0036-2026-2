#!/usr/bin/env bash
# Roda as 16 configurações (W x modo x particao) e junta tudo em um CSV.
# Uso: ./scripts/rodar_testes.sh <M> [B]
#   M = número formado pelos 6 últimos dígitos da matrícula  ->  A = 100000000 + M
#   B = fim do intervalo (padrão: 8000000000)
set -e
if [ -z "$1" ]; then
  echo "Uso: $0 <M> [B]   (ex.: $0 123456)"; exit 1
fi
A=$((100000000 + 10#$1))
B=${2:-8000000000}
OUT=resultados/resultados_gerais.csv
mkdir -p resultados
make -s
echo "modo,particao,W,L,tempo_total,tempo_max_filho,tempo_min_filho,tempo_agregacao" > "$OUT"
for W in 1 2 4 8; do
  for modo in thread processo; do
    for part in bloco ciclico; do
      echo ">> W=$W modo=$modo particao=$part"
      ./varredor "$A" "$B" "$W" "$modo" "$part" /tmp/linha.csv
      cat /tmp/linha.csv >> "$OUT"
    done
  done
done
echo "Pronto: $OUT"
