# Trabalho 2 — Simulador de Trens (Qt + mutex)

Seis trens (A–F), cada um em sua própria `QThread`, percorrem uma malha ferroviária no sentido anti-horário.
As 9 regiões críticas (AB, AC, BC, BD, BE, CE, CF, DE, EF) são protegidas por um `QMutex` cada,
evitando colisões. Para evitar deadlock, os trens travam as regiões seguindo uma ordem fixa
e, nos cantos, seguram duas regiões ao mesmo tempo.

Cada trem tem um slider de velocidade (0 a 200); o slider mestre (M) sobrescreve todos os outros.


## O que o trabalho pedia
- Cada trem em uma thread independente, sem colisões nem deadlocks e com o maior aproveitamento possível da malha.
- No mínimo 9 mutexes ou semáforos, um para cada região crítica.
- Sliders de velocidade (0 a 200) para cada trem, com o trem parado na velocidade mínima, e um controle mestre que sobrescreve todos.
- Os trens começam a se mover automaticamente ao abrir o programa.

## Compilar e executar

Com CMake (Qt6):
```bash
cmake -S . -B build
cmake --build build
./build/trabalho2so
```

Ou com qmake / Qt Creator: abra `Trem.pro`.

## Estrutura
```
main.cpp, mainwindow.*   interface (sliders e tela da malha)
trem.cpp / trem.h        thread do trem + mutexes das regiões críticas
CMakeLists.txt, Trem.pro arquivos de build
docs/enunciado.pdf       especificação do trabalho
```

## Vídeos
- Compilando e testando: https://youtu.be/Zf3MXf7-7rA
- Explicação do trabalho: https://youtu.be/y-odEbPwt2c

