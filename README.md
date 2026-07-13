# sephir-engine

Motor de simulação gravitacional N-corpos em C++17, desenvolvido como núcleo do projeto **Sephir** (FAPDF 2026-Q3).

## Arquitetura

Clean Architecture: a biblioteca de domínio `nbody` é pura e não tem dependências externas. Visualizadores dependem da lib — nunca o contrário. Ver [docs/architecture.md](docs/architecture.md).

## Unidades Canônicas

| Grandeza | Unidade |
|---|---|
| Distância | UA |
| Tempo | Anos |
| Massa | Massas Solares |
| G | **4π²** |

## Compilar e Testar

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
```

## Estrutura

```
sephir-engine/
├── src/nbody/          # biblioteca de domínio (sem dependências externas)
│   ├── constants.hpp   # G = 4π²
│   ├── vec3.hpp
│   ├── body.hpp
│   ├── integrator.hpp  # interface trocável
│   ├── velocity_verlet.hpp/.cpp
│   └── simulation.hpp/.cpp
├── tests/
│   └── test_energy_conservation.cpp
├── docs/
│   ├── architecture.md
│   ├── physics_notes.md
│   └── adr/ADR-001_physics_model.md
└── viz/raylib_viewer/  # opcional — cmake -DBUILD_VIEWER=ON (requer raylib)
```

## Viewer (opcional)

```bash
sudo pacman -S raylib
cmake -B build -DBUILD_VIEWER=ON
cmake --build build
```

## Status

- [x] Biblioteca `nbody` compilando (v0.1.0)
- [x] Teste de conservação de energia passando (drift: 1.3e-14 < 1e-6 em 100 órbitas)
- [ ] Integrador Wisdom-Holman (ADR-001, deadline 2026-08-15)
- [ ] Raylib viewer

## Licença

Uso acadêmico — FAPDF. Ver LICENSE (a definir).
