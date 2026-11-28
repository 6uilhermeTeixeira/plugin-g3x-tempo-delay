# Revisão visual do editor — tempo-delay

**Ambiente:** Standalone Linux MinSizeRel, Xvfb 1280×900, abertura no tamanho padrão. Captura: [editor-linux-1280x900.png](editor-linux-1280x900.png).

- Cabeçalho, seletor de presets, rótulos e controles apareceram na primeira abertura.
- Não observei sobreposição na área visível da janela padrão. Tempo Delay e Multiband Dynamics exibem uma barra de rolagem para os controles adicionais.
- Os campos numéricos exibem precisão excessiva (até oito casas); esse acabamento permanece pendente.
- Uma execução com `JUCE_SCALE_FACTOR=2` no Xvfb não mudou a geometria observada. HiDPI real, redimensionamento mínimo, foco por teclado e leitor de tela ainda exigem uma sessão interativa.

Esta revisão é visual em Linux Standalone; não atesta a janela do FL Studio Windows.
