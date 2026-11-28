# Contrato de parâmetros e preparação beta

IDs e valores atuais são os usados pelo estado serializado versão 1. Alterações futuras exigem migração explícita de sessão.

| ID | Nome | Tipo | Faixa ou opções | Padrão |
| --- | --- | --- | --- | --- |
| `timeMs` | Time | Float | 1.000000, 2000.000000 | 375.000000 |
| `sync` | Sync | Bool | false, true | true |
| `division` | Division | Choice | 1/32, 1/16, 1/8, 1/4, 1/2, 1/1 | 3 |
| `feedback` | Feedback | Float | 0.000000, 0.950000 | 0.350000 |
| `mode` | Mode | Choice | Mono, Dual, Ping-Pong | 0 |
| `lowCutHz` | Low cut | Float | 20.000000, 2000.000000 | 20.000000 |
| `highCutHz` | High cut | Float | 1000.000000, 20000.000000 | 16000.000000 |
| `modRateHz` | Mod rate | Float | 0.050000, 8.000000 | 0.500000 |
| `modDepth` | Mod depth | Float | 0.000000, 1.000000 | 0.000000 |
| `mix` | Mix | Float | 0.000000, 1.000000 | 0.350000 |
| `outputDb` | Output | Float | -24.000000, 12.000000 | 0.000000 |
| `bypass` | Bypass | Bool | false, true | false |

Presets de fábrica: Default, Slap, Ping Pong. Cada preset parte dos padrões e altera os controles indicados no código. O índice escolhido é salvo no estado; o host recebe as mudanças de parâmetro.

| Preset | Valores alterados em relação ao padrão |
| --- | --- |
| Slap | `sync` = 0.000000, `timeMs` = 110.000000, `feedback` = 0.160000, `mix` = 0.240000 |
| Ping Pong | `mode` = 2.000000, `feedback` = 0.480000, `mix` = 0.400000 |

Latência declarada: **0 samples**.

Varredura DSP em Release: 44,1/48/96 kHz, blocos 64/256/1024, mono/estéreo e sinais com silêncio, impulso, DC, seno, ruído, extremos, NaN/Inf e parâmetros finitos fora da faixa. Maior uso medido: **0.95% de um núcleo** nesta VM. A medida cobre apenas o motor DSP, sem custo de host, e deve ser repetida no equipamento de release.

Pico RSS do processo de varredura nesta VM: **6.8 MiB** (inclui runtime e processo).

Resultados completos: [validação de 28/11/2026](validation/2026-11-28/VALIDATION_RESULTS.md).
