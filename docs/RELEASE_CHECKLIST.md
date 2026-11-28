# Checklist de validação e release — G3X Tempo Delay

## Antes de implementar

- [ ] Confirmar PRD, nome e casos de uso.
- [ ] Fechar IDs, faixas, padrões, unidades e compatibilidade.
- [ ] Definir orçamento de CPU, memória e latência.
- [ ] Definir sinais e material de escuta com origem/licença.
- [ ] Fixar versões de JUCE, CMake e toolchain.

## DSP e integração

- [ ] Testar critérios específicos da seção 6 do PRD.
- [ ] Testar silêncio, impulso, DC, ruído, extremos e NaN/Inf em mono/estéreo.
- [ ] Confirmar ausência de alocação, locks e I/O no áudio.
- [ ] Testar automação, bypass, presets, estado e transições do host.
- [ ] Medir latência, alinhamento dry/wet, CPU e memória.
- [ ] Executar CTest Linux Debug/Release e Windows Release.

## Host, UI e release

- [ ] Compilar VST3 x64 em MSVC e anexar SHA-256 do artefato.
- [ ] Validar instalação e descoberta no FL Studio Windows x64.
- [ ] Testar 44,1/48/96 kHz e buffers 64/256/1024 em mono/estéreo.
- [ ] Salvar/reabrir sessão e conferir presets, estado e automação.
- [ ] Validar HiDPI, redimensionamento, teclado e foco.
- [ ] Rodar pluginval strictness 5 e Steinberg VST3 Validator; guardar logs.
- [ ] Documentar escuta nivelada, limitações, changelog e pacote beta.

Crash, saída não finita, estado incorreto ou falha em validador bloqueia beta.
