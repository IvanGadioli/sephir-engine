# ADR-001 — Modelo Físico e Integrador de Longo Prazo

**Status:** EM ABERTO  
**Data de abertura:** 2026-07-13  
**Deadline de decisão:** 2026-08-15  
**Responsável:** Ivan

---

## Contexto

O integrador baseline (Velocity Verlet) é simples, correto e suficiente para N ≈ dezenas de corpos em escala de anos. No entanto, para simulações de longo prazo (milhões de anos, Sistema Solar completo), um integrador especializado oferece vantagens significativas de precisão e custo computacional.

O candidato principal é o **mapa simplético de Wisdom-Holman (WHM)**, que explora a estrutura hamiltoniana do problema de N-body com um corpo dominante.

---

## Questão em Decisão

> Qual integrador usar para simulações de longo prazo? Velocity Verlet (robusto, geral) ou Wisdom-Holman (mais rápido, mais preciso para configurações solar-análogas)?

---

## Opções

### Opção A — Manter Velocity Verlet
- Simples, já implementado, bem testado
- Adequado para N pequeno e horizonte de ~100 anos
- Limite: drift de energia O(dt²) por passo (oscilante, mas maior dt → maior erro)

### Opção B — Implementar Wisdom-Holman
- Permite passos ~10-100× maiores para mesma precisão em configurações heliocêntricas
- Requer separação H = H_kepler + H_perturbação (assume corpo dominante)
- Maior complexidade de implementação (~300 linhas adicionais)
- Referência: Wisdom & Holman (1991), requerido para simulações > 10⁶ anos

### Opção C — Usar REBOUND (biblioteca externa)
- Implementação WHM pronta e validada
- Introduz dependência externa (conflito com Clean Arch)
- Descartada preliminarmente — manter controle total do núcleo

---

## Critérios de Decisão (benchmark)

A decidir por benchmark com as seguintes métricas:
1. Deriva de energia relativa após 10⁶ anos de Sistema Solar (8 planetas)
2. Tempo de CPU para 10⁶ anos com dt escolhido
3. Fidelidade orbital de Júpiter (excentricidade, período)

---

## Decisão

_Pendente — resultado do benchmark até 2026-08-15_

---

## Consequências

_A preencher após decisão_
