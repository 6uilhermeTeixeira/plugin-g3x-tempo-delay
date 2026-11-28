# Checklist de validação e release — G3X Tempo Delay

## Antes de implementar

- [x] Fixar faixas, padrões, latência declarada, meta local de CPU e contrato de presets no PRD.
- [ ] Escolher material de escuta com origem/licença registrada.
- [x] Fixar JUCE, CMake e C++20.

## DSP e integração

- [x] Executar CTest Linux Debug.
- [ ] Completar todos os sinais específicos do PRD; varredura automatizada cobre silêncio, impulso, DC, seno, ruído, extremos, NaN/Inf, parâmetros finitos fora da faixa e mono/estéreo.
- [ ] Confirmar ausência de alocação, locks e I/O no callback.
- [ ] Testar automação, bypass, presets, estado e transições de host.
- [ ] Medir latência, alinhamento dry/wet, CPU e memória nos modos e taxas previstos.
- [x] Executar CTest Release Linux.
- [x] Executar build e CTest Windows Release via CI.

## Host, UI e release

- [x] Compilar VST3 x64 com MSVC via CI e publicar artefato.
- [x] Arquivar SHA-256 do pacote Windows e Linux em `docs/validation/2026-11-28/PACKAGE_CHECKSUMS.md`.
- [ ] Validar instalação e descoberta no FL Studio Windows x64.
- [ ] Testar 44,1/48/96 kHz, buffers 64/256/1024, automação, mono/estéreo e salvar/reabrir sessão.
- [x] Abrir e inspecionar visualmente o Standalone Linux no tamanho padrão; captura em `docs/validation/2026-11-28/`.
- [ ] Reduzir as casas decimais mostradas nos campos numéricos.
- [ ] Validar HiDPI real, redimensionamento mínimo, teclado, foco e leitor de tela.
- [x] Rodar pluginval strictness 5 e Steinberg VST3 Validator; guardar logs em `docs/validation/2026-11-28/`.
- [ ] Documentar escuta nivelada, limitações, changelog e pacote beta.

Crash, saída não finita, estado incorreto ou falha de validador bloqueia beta. Ver [estado atual](IMPLEMENTATION_STATUS.md).
