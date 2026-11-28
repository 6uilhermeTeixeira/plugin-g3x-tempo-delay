# Checklist de validação e release — G3X Tempo Delay

## Antes de implementar

- [ ] Fechar as faixas, metas de CPU/latência e contrato de presets no PRD.
- [ ] Escolher material de escuta com origem/licença registrada.
- [x] Fixar JUCE, CMake e C++20.

## DSP e integração

- [x] Executar CTest Linux Debug.
- [ ] Cobrir PRD: silêncio, impulso, DC, ruído, extremos, parâmetros inválidos, NaN/Inf e mono/estéreo.
- [ ] Confirmar ausência de alocação, locks e I/O no callback.
- [ ] Testar automação, bypass, presets, estado e transições de host.
- [ ] Medir latência, alinhamento dry/wet, CPU e memória nos modos e taxas previstos.
- [ ] Executar CTest Release Linux.
- [x] Executar build e CTest Windows Release via CI.

## Host, UI e release

- [x] Compilar VST3 x64 com MSVC via CI e publicar artefato.
- [ ] Arquivar SHA-256 do artefato Windows.
- [ ] Validar instalação e descoberta no FL Studio Windows x64.
- [ ] Testar 44,1/48/96 kHz, buffers 64/256/1024, automação, mono/estéreo e salvar/reabrir sessão.
- [ ] Validar HiDPI, redimensionamento, teclado, foco e nomes acessíveis.
- [x] Rodar pluginval strictness 5 e Steinberg VST3 Validator; guardar logs em `docs/validation/2026-11-28/`.
- [ ] Documentar escuta nivelada, limitações, changelog e pacote beta.

Crash, saída não finita, estado incorreto ou falha de validador bloqueia beta. Ver [estado atual](IMPLEMENTATION_STATUS.md).
