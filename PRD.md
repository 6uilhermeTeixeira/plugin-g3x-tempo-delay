# G3X Tempo Delay — Product Requirements Document

| Campo | Definição |
| --- | --- |
| Versão | 0.1.0 |
| Status | Protótipo funcional; validação e preparação para beta em andamento |
| Target | C++20, JUCE com versão fixada, CMake |
| Entrega inicial | VST3 64-bit Windows; Standalone e Linux para desenvolvimento |

## 1. Visão e posição na coleção

Delay criativo para ecos rítmicos e espaciais, de slapback a repetições longas, em pistas ou sends.

**Usuários:** Produtores de voz, bateria, instrumentos e sintetizadores.

**Complemento ao catálogo atual:** O Air Reverb cria ambiente; não oferece repetições rítmicas controláveis.

A referência funcional é [H-Delay Hybrid Delay](https://www.waves.com/plugins/h-delay-hybrid-delay). Seu algoritmo, valores,
interface e resultado sonoro não definem o G3X.

## 2. Objetivos

- Entregar a função central com fluxo rápido e resultado controlável.
- Preservar sessões com IDs estáveis, automação e estado versionado.
- Suportar mono e estéreo com comportamento documentado.
- Garantir bypass sem clique, saída finita, latência correta e tempo real.
- Avaliar qualidade por medidas e escuta nivelada, além de validadores.

## 3. Controles públicos da versão 0.1

Os IDs, faixas e padrões da versão 0.1 estão fixados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md). Alterações futuras exigem migração explícita do estado.

- Tempo livre de 1 a 2000 ms ou divisão musical de 1/32 a 1 compasso, com tercina e pontuado.
- Feedback de 0 a 95%; roteamento Mono, Dual e Ping-Pong.
- Filtros low-cut de 20 Hz a 2 kHz e high-cut de 1 a 20 kHz, limitados por Nyquist.
- Modulação com rate de 0,05 a 8 Hz e depth de 0 a 100%; mix, output e bypass.

Cada controle terá valor legível, unidade quando aplicável, padrão definido,
automação suavizada e restauração exata de estado.

## 4. Processamento proposto

- Linhas de atraso circulares e leitura interpolada por canal; memória alocada em prepareToPlay.
- Mudanças de BPM, divisão e modo por crossfade curto entre leituras, sem saltos de tempo.
- Feedback filtrado e limitado, com controle de energia e saída finita.

O callback de áudio não poderá alocar memória, acessar disco/rede, usar mutex,
registrar logs ou chamar UI. Meta inicial: 44,1–192 kHz, buffers de 16–2048
amostras, com testes também para bloco vazio e tamanho variável. Mudança de
topologia ou latência deve ser informada corretamente ao host.

## 5. Interface

Tempo e feedback em destaque; filtros, modulação e modo estéreo em grupos secundários.

A janela será redimensionável, HiDPI, navegável por teclado, com foco visível e
nomes acessíveis. A arte e composição serão G3X originais.

## 6. Testes e aceitação

- Medir o intervalo entre impulsos a 60, 120 e 180 BPM, inclusive tercinas e pontuados.
- Verificar roteamento Mono/Dual/Ping-Pong e decaimento com feedback máximo.
- Automatizar BPM e tempo durante áudio e confirmar ausência de clique, NaN e crescimento instável.

- Testes DSP em silêncio, impulso, DC, ruído, extremos e parâmetros inválidos,
  em mono e estéreo; nunca produzir NaN ou Inf.
- Builds Linux Debug/Release e Windows Release via MSVC.
- CTest, pluginval strictness 5 e Steinberg VST3 Validator aprovados.
- FL Studio Windows: 44,1/48/96 kHz, buffers 64/256/1024, automação, bypass,
  presets, salvar/reabrir, mono/estéreo e CPU.
- Escuta nivelada documentada com pelo menos três fontes adequadas.

## 7. Limites e riscos

**Fora do primeiro release:** Emulação de hardware, curvas de saturação da Waves, reverse e granular delay.

**Riscos do protótipo:** Continuidade sonora ao trocar tempo e memória no atraso máximo.

## 8. Marcos e decisões pendentes

1. M0: confirmar PRD, nome, arquitetura, faixas, CPU/latência e métricas.
2. M1: DSP independente de JUCE, sinais de teste e parâmetros estáveis.
3. M2: VST3/Standalone, estado, automação, tempo real e presets originais.
4. M3: UI G3X, medidores, HiDPI e acessibilidade.
5. M4: CI MSVC, artefato Windows e validação no FL Studio.
6. M5: regressão, pluginval, Steinberg, escuta, desempenho e pacote beta.

## 9. Fontes

- [Página oficial do produto de referência](https://www.waves.com/plugins/h-delay-hybrid-delay)
- [Imagem oficial usada para pesquisa](https://media.wavescdn.com/images/products/plugins/600/h-delay-hybrid-delay.png)
- [Registro de origem e SHA-256](docs/references/README.md)

Consultadas em 28 de novembro de 2026.

## Critérios locais de preparação beta (28/11/2026)

- Três programas: Default e dois presets G3X documentados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md).
- Latência declarada: 0 samples. O alinhamento deve continuar correto em todos os modos.
- Meta provisória de motor DSP nesta VM: até 5% de um núcleo na varredura Release de 44,1/48/96 kHz, 64/256/1024 amostras e mono/estéreo. Pior caso medido: 0.95%.
- Gates de formato: CTest Debug/Release, pluginval strictness 5, Steinberg Validator e CI Windows Release.
- Validação em FL Studio, escuta e revisão manual da interface permanecem necessárias para distribuição beta.
