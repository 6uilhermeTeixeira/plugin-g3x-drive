# G3X Drive — Product Requirements Document

| Campo | Definição |
| --- | --- |
| Versão | 0.1.0 |
| Status | Protótipo funcional; validação e preparação para beta em andamento |
| Target | C++20, JUCE com versão fixada, CMake |
| Entrega inicial | VST3 64-bit Windows; Standalone e Linux para desenvolvimento |

## 1. Visão e posição na coleção

Saturação progressiva, de calor sutil a distorção criativa, para fontes variadas.

**Usuários:** Produtores e mixadores de voz, bateria, baixo e sintetizadores.

**Complemento ao catálogo atual:** Abre uma categoria própria de saturação; o modo Warm do Compressor não é um efeito de drive dedicado.

A referência funcional é [OneKnob Driver](https://www.waves.com/plugins/oneknob-driver). Seu algoritmo, valores,
interface e resultado sonoro não definem o G3X.

## 2. Objetivos

- Entregar a função central com fluxo rápido e resultado controlável.
- Preservar sessões com IDs estáveis, automação e estado versionado.
- Suportar mono e estéreo com comportamento documentado.
- Garantir bypass sem clique, saída finita, latência correta e tempo real.
- Avaliar qualidade por medidas e escuta nivelada, além de validadores.

## 3. Controles públicos da versão 0.1

Os IDs, faixas e padrões da versão 0.1 estão fixados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md). Alterações futuras exigem migração explícita do estado.

- Drive de 0 a 10, com zero neutro; Tone de -100 a +100.
- Mix de 0 a 100%, output de -24 a +12 dB, qualidade Normal/High e bypass.

Cada controle terá valor legível, unidade quando aplicável, padrão definido,
automação suavizada e restauração exata de estado.

## 4. Processamento proposto

- Estágios de saturação suave com curvas G3X próprias, pré/pós-filtros e compensação de nível.
- Oversampling 2× ou 4× em High, com latência correta e dry/wet alinhado.
- Proteção contra DC, aliasing excessivo e saída não finita.

O callback de áudio não poderá alocar memória, acessar disco/rede, usar mutex,
registrar logs ou chamar UI. Meta inicial: 44,1–192 kHz, buffers de 16–2048
amostras, com testes também para bloco vazio e tamanho variável. Mudança de
topologia ou latência deve ser informada corretamente ao host.

## 5. Interface

Macro Drive dominante com Tone, Mix e Output acessíveis sem menus.

A janela será redimensionável, HiDPI, navegável por teclado, com foco visível e
nomes acessíveis. A arte e composição serão G3X originais.

## 6. Testes e aceitação

- Null test em Drive 0 e análise de harmônicos em vários níveis de entrada.
- Comparar aliasing, latência e mix entre Normal e High.
- Automatizar Drive e qualidade; testar silêncio, DC e níveis extremos.

- Testes DSP em silêncio, impulso, DC, ruído, extremos e parâmetros inválidos,
  em mono e estéreo; nunca produzir NaN ou Inf.
- Builds Linux Debug/Release e Windows Release via MSVC.
- CTest, pluginval strictness 5 e Steinberg VST3 Validator aprovados.
- FL Studio Windows: 44,1/48/96 kHz, buffers 64/256/1024, automação, bypass,
  presets, salvar/reabrir, mono/estéreo e CPU.
- Escuta nivelada documentada com pelo menos três fontes adequadas.

## 7. Limites e riscos

**Fora do primeiro release:** Modelagem de equipamento específico, curvas da Waves, simulador de amplificador e fita.

**Riscos do protótipo:** Aliasing, saltos de loudness e alinhamento ao trocar qualidade.

## 8. Marcos e decisões pendentes

1. M0: confirmar PRD, nome, arquitetura, faixas, CPU/latência e métricas.
2. M1: DSP independente de JUCE, sinais de teste e parâmetros estáveis.
3. M2: VST3/Standalone, estado, automação, tempo real e presets originais.
4. M3: UI G3X, medidores, HiDPI e acessibilidade.
5. M4: CI MSVC, artefato Windows e validação no FL Studio.
6. M5: regressão, pluginval, Steinberg, escuta, desempenho e pacote beta.

## 9. Fontes

- [Página oficial do produto de referência](https://www.waves.com/plugins/oneknob-driver)
- [Imagem oficial usada para pesquisa](https://media.wavescdn.com/images/products/plugins/600/oneknob-driver.png)
- [Registro de origem e SHA-256](docs/references/README.md)

Consultadas em 28 de novembro de 2026.

## Critérios locais de preparação beta (28/11/2026)

- Três programas: Default e dois presets G3X documentados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md).
- Latência declarada: 2 samples. O alinhamento deve continuar correto em todos os modos.
- Meta provisória de motor DSP nesta VM: até 5% de um núcleo na varredura Release de 44,1/48/96 kHz, 64/256/1024 amostras e mono/estéreo. Pior caso medido: 2.02%.
- Gates de formato: CTest Debug/Release, pluginval strictness 5, Steinberg Validator e CI Windows Release.
- Validação em FL Studio, escuta e revisão manual da interface permanecem necessárias para distribuição beta.
