# Estado da implementação

**Etapa:** candidato a beta; gates automatizados passaram, validação final de produto pendente.

## Implementado

- DSP independente, parâmetros automatizáveis e integração JUCE com VST3/Standalone.
- Estado do plugin serializado, processamento mono/estéreo e editor G3X responsivo com controles acessíveis por nome e teclado.
- Tempo sync, stereo delay movement and feedback controls are integrated.

## Validação automatizada — 28/11/2026

- CTest Linux Debug e Release passaram; varredura de sinais e benchmark em 18 combinações de taxa, buffer e canais passaram.
- Três presets de fábrica estão acessíveis na interface e pela API do host; estado e índice são serializados.
- VST3 Linux MinSizeRel compilou; pluginval strictness 5 passou.
- Steinberg VST3 Validator passou: 47 testes, 0 falhas.
- Windows/MSVC Release, CTest e publicação do artefato passaram no [workflow](https://github.com/6uilhermeTeixeira/plugin-g3x-tempo-delay/actions/runs/46190098916).
- Logs, benchmarks e checksums dos pacotes estão em [docs/validation/2026-11-28](validation/2026-11-28/VALIDATION_RESULTS.md).

## Gates para declarar beta

- Revisar por escuta os presets de fábrica e confirmar desempenho/latência no ambiente de distribuição.
- Validar instalação e descoberta no FL Studio Windows; testar automação, bypass, estado, presets, sessões salvas, frequências e buffers previstos.
- Completar medições de CPU/latência, teste de escuta nivelada com fontes licenciadas e revisão de HiDPI, teclado e acessibilidade.
- Completar o restante da cobertura específica do PRD e revisar o resultado auditivo dos sinais.

O beta ainda não está pronto para distribuição; ver o [checklist](RELEASE_CHECKLIST.md) para os itens humanos e de produto restantes.

Ver também o [contrato de parâmetros](PARAMETER_CONTRACT.md).

Revisão visual em Linux: [captura e achados](validation/2026-11-28/UI_REVIEW.md). Escuta nivelada: [roteiro](validation/2026-11-28/LISTENING_PROTOCOL.md).
