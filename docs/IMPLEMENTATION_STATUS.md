# Estado da implementação

**Etapa:** candidato a beta; gates automatizados passaram, validação final de produto pendente.

## Implementado

- DSP independente, parâmetros automatizáveis e integração JUCE com VST3/Standalone.
- Estado do plugin serializado, processamento mono/estéreo e editor G3X responsivo com controles acessíveis por nome e teclado.
- Tempo sync, stereo delay movement and feedback controls are integrated.

## Validação automatizada — 28/11/2026

- CTest Linux Debug passou.
- VST3 Linux MinSizeRel compilou; pluginval strictness 5 passou.
- Steinberg VST3 Validator passou: 47 testes, 0 falhas.
- Windows/MSVC Release, CTest e publicação do artefato passaram no [workflow](https://github.com/6uilhermeTeixeira/plugin-g3x-tempo-delay/actions/runs/46187586871).
- Logs e SHA do código estão em [docs/validation/2026-11-28](validation/2026-11-28/VALIDATION_RESULTS.md).

## Gates para declarar beta

- Confirmar PRD, presets de fábrica e critérios de desempenho/latência.
- Validar instalação e descoberta no FL Studio Windows; testar automação, bypass, estado, presets, sessões salvas, frequências e buffers previstos.
- Completar medições de CPU/latência, teste de escuta nivelada com fontes licenciadas e revisão de HiDPI, teclado e acessibilidade.
- Completar a cobertura de sinais exigida na seção de testes do PRD e registrar os resultados.

O beta ainda não está pronto para distribuição; ver o [checklist](RELEASE_CHECKLIST.md) para os itens humanos e de produto restantes.
