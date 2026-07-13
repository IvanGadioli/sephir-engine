# CLAUDE.md — sephir-engine

Convenções herdadas por sessões futuras do Claude Code.

## Decisões de Arquitetura (não reabrir sem ADR)

1. **Clean Architecture**: `nbody` é biblioteca de domínio pura, zero dependências externas. Viewer depende da lib — nunca o contrário.
2. **Unidades canônicas**: UA / anos / M☉ / **G = 4π²** — não mudar sem justificar em `physics_notes.md`.
3. **Integrador baseline**: Velocity Verlet (simplético, 2ª ordem). Interface `Integrator` é trocável — alvo: Wisdom-Holman (ADR-001, deadline 2026-08-15).
4. **Escala e força**: N ≈ dezenas, força bruta O(N²). **Não implementar Barnes-Hut**.
5. **Viewer**: raylib, OPCIONAL, `BUILD_VIEWER=OFF` por default.

## Convenções de Código

- C++17, CMake, `snake_case` para arquivos, `PascalCase` para classes.
- Código e comentários em **inglês**.
- README e docs em **português** (evidência FAPDF).
- **Nunca backdatear commits** — datas reais sempre.

## Proibido

- Decidir ADR-001 sem benchmark.
- Barnes-Hut, multiplayer, integração UE5.
- Colocar o repo no mount do Drive (`~/Gsephir`).
- Sobre-projetar além do necessário.

## Ao Fim de Cada Sessão

Escrever resumo em `../sephir-vault/40-chats/chat-AAAA-MM-DD-code-<tema>.md`:

```yaml
---
type: chat-summary
date: AAAA-MM-DD
source: code
branch: "[[engine-core]]"
cycle: 2026-Q3-C0
---
```

Corpo: o que foi feito · hash do commit · resultados de testes (com números) · árvore (`git ls-files`) · decisões técnicas · pendências.
