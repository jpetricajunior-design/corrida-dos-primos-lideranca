# Corrida dos Primos — Lideranças

**Autor da corrida: Joel Petrica Junior**

A corrida dos primos por dígito terminal (1, 3, 7, 9), contada primo a primo,
sem pular nenhum, do zero até **18,3 trilhões em valor** — parada nesse
checkpoint por ordem do autor. Este repositório guarda a parte das
**lideranças**: quem está na frente, quantas vezes cada terminal assumiu o
1º lugar isolado e quanto tempo cada um passou lá.

É uma corrida separada da corrida ordinal até 300 bilhões de primos
(repositório `corrida-dos-primos`, com o cacho de triplos 201–243). Aqui os
blocos são de **100 bilhões em valor do primo**, não em ordinais.

## O formato

Três coisas, sempre separadas:

1. **Quem está em 1º lugar agora** — o contador maior no corte.
2. **Quantas vezes cada terminal assumiu o 1º lugar isolado.**
3. **Tempo total em 1º lugar isolado**, medido em ordinais (número de primos).

## Checkpoint final — 18,3 trilhões em valor

- Último primo: **18.299.999.999.993**
- Ordinal final (total de primos): **620.309.501.433**
- Amplitude (maior − menor contador): **137.672**

| Terminal | Contador |
|---|---:|
| **T7 (líder)** | **155.077.437.981** |
| T3 | 155.077.427.392 |
| T9 | 155.077.335.749 |
| T1 | 155.077.300.309 |

T7 lidera por **10.589** sobre T3. A ordem no corte é 7, 3, 9, 1 — os
terminais não quadráticos (3 e 7) na frente dos quadráticos (1 e 9), o viés
de Chebyshev de sempre.

### Vezes que assumiu o 1º lugar isolado (0 a 18,3 trilhões)

| Terminal | Vezes |
|---|---:|
| **T3** | **2.595.587** |
| T7 | 2.501.555 |
| T1 | 134.825 |
| T9 | 87.516 |

### Tempo total em 1º lugar isolado (ordinais)

| Terminal | Tempo |
|---|---:|
| **T3** | **346.426.569.805** |
| T7 | 268.264.254.926 |
| T1 | 3.366.523.723 |
| T9 | 2.241.513.230 |

Conferência: tempos isolados + 10.639.749 ordinais em empate =
620.309.501.433, o ordinal final exato. (Correção de 2026-12-15: os
acumulados anteriores tinham erro de soma; os valores acima vêm da soma
dos 183 relatórios de bloco.)

**Leitura:** T7 lidera agora, mas **T3 é o vencedor histórico** — mais
tomadas de liderança e mais tempo total em 1º lugar isolado. T1 e T9 ficaram
longe: desde 10,6 trilhões em valor, nenhum dos dois voltou ao 1º lugar
isolado em bloco algum até a parada.

### Empates na liderança

- Total: **10.639.749 ordinais** em empate na liderança, em **5.319.300
  episódios**.
- **Limitação declarada:** o recorte exato dos empates T3=T7 não foi salvo
  nos relatórios dos blocos. O número conhecido é o de passagens diretas
  entre T3 e T7 através de um empate: **2.222.210** — que **não** é o total
  de episódios T3=T7. O recálculo exato foi oferecido ao autor, que o
  dispensou. Não estime esse número a partir daqui.

## Método

- Peneira segmentada só de ímpares, com pré-peneira dos primos pequenos
  (3, 5, 7, 11, 13), trabalhadores em paralelo peneirando segmentos e uma
  varredura principal em ordem de ordinal, atualizando T1/T3/T7/T9 e o
  estado de liderança a cada primo.
- Convenção: os primos 2 e 5 ficam fora dos quatro contadores, então vale a
  invariante **T1 + T3 + T7 + T9 = ordinal − 2** em todo corte — conferida
  linha a linha na tabela de cortes deste repositório.
- Blocos de 100 bilhões em valor, cada um com relatório próprio e CSV de
  intervalos de liderança isolada (`lider, ordinal_inicio, ordinal_fim,
  primo_inicio, primo_fim`), guardados no Drive do autor. Blocos
  interrompidos por reinício de máquina foram refeitos do checkpoint
  anterior, sem pular primo; bloco interrompido não conta.
- A corrida parou em 18,3 trilhões por ordem do autor; o bloco seguinte
  (18,3–18,4 trilhões) foi interrompido e não contado. Retomada, se houver,
  é exatamente desse checkpoint.

## Arquivos

- `dados/resumo-final-18-3t.json` — checkpoint final, vezes e tempos.
- `dados/cortes-por-bloco.csv` — um corte por bloco de 100 bilhões em valor
  (corte, ordinal final, último primo, contadores, líder, amplitude),
  extraído dos relatórios dos blocos. **Cobertura completa:** os 183 cortes,
  de 100 bilhões a 18,3 trilhões em valor, sem lacunas — os 48 relatórios
  que faltavam localmente (8,2, 8,3 e 8,4 trilhões e de 13,9 a 18,3
  trilhões) foram recuperados do Drive do autor e conferidos linha a linha
  (soma dos contadores = ordinal − 2, amplitude, líder e checkpoint final).
  Nenhuma linha foi interpolada.
- `codigo/corrida_v2.cpp` — motor usado na maior parte da corrida
  (peneira segmentada + pré-peneira). `codigo/corrida_par.cpp` — motor
  paralelo anterior.
- Os CSVs de intervalos de todos os blocos somam cerca de **238 MB** e não
  cabem neste repositório pelo caminho de envio disponível; continuam
  guardados no Drive do autor, bloco a bloco.

## Como reproduzir

```sh
g++ -O3 -march=native -std=c++17 -pthread -o corrida_v2 codigo/corrida_v2.cpp
./corrida_v2 INICIO FIM CSV THREADS T1 T3 T7 T9
```

`INICIO`/`FIM` são valores de primo; os contadores são os do checkpoint
antes do bloco (o ordinal sai da soma + 2). Para refazer a corrida inteira,
comece do zero com contadores zerados e encadeie os blocos de 100 bilhões
usando o checkpoint de cada relatório como entrada do próximo.

## Licença

Pendente de decisão do autor. Nenhum direito é concedido por enquanto.
