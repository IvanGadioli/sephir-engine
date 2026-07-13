# Arquitetura do sephir-engine

## Visão Geral

O `sephir-engine` é uma biblioteca C++17 de simulação gravitacional N-corpos. O projeto segue Clean Architecture: a biblioteca de domínio (`nbody`) não tem dependências externas e compila sozinha. Visualizadores e exportadores dependem da lib — nunca o contrário.

```
┌─────────────────────────────────────────┐
│           viz/raylib_viewer              │  ← opcional, BUILD_VIEWER=ON
│  (depende de nbody + raylib)            │
└────────────────┬────────────────────────┘
                 │
┌────────────────▼────────────────────────┐
│           lib nbody (domínio puro)      │
│  Vec3 · Body · Integrator interface     │
│  VelocityVerlet · Simulation            │
└─────────────────────────────────────────┘
```

## Módulos

| Arquivo | Responsabilidade |
|---|---|
| `vec3.hpp` | Álgebra de vetores 3D (header-only) |
| `body.hpp` | `Body` — massa, posição, velocidade |
| `integrator.hpp` | Interface abstrata `Integrator::step()` |
| `velocity_verlet.hpp/.cpp` | Integrador simplético baseline (2ª ordem) |
| `simulation.hpp/.cpp` | Laço O(N²) + cálculo de energia total |
| `constants.hpp` | `G = 4π²` em unidades canônicas |

## Decisões de Design

### Unidades Canônicas
- Distância: UA (Unidade Astronômica)
- Tempo: anos julianos
- Massa: massas solares
- **G = 4π²** — resulta em T = 1 ano para a = 1 UA, M = 1 M☉ (lei de Kepler trivial)

### Integrador
Baseline: **Velocity Verlet** (simplético, 2ª ordem). A interface `Integrator` permite trocar o backend sem alterar `Simulation`. Alvo futuro: Wisdom-Holman para N pequeno (ADR-001).

### Escala
N ≈ dezenas de corpos. Força bruta O(N²). **Não implementar Barnes-Hut** — complexidade desnecessária para a escala alvo.

### Viewer
Raylib viewer é OPCIONAL (`-DBUILD_VIEWER=ON`). Instalar com:
```bash
sudo pacman -S raylib
```

## Dependências
| Componente | Dependência |
|---|---|
| `nbody` | Nenhuma (só stdlib C++17) |
| `viz/raylib_viewer` | `nbody` + `raylib` |
| `tests/` | `nbody` |
