# Changelog

## [0.1.0] — 2026-07-13

### Adicionado
- Estrutura inicial do projeto (`sephir-engine`)
- Biblioteca `nbody`: `Vec3`, `Body`, `Integrator`, `VelocityVerlet`, `Simulation`
- Unidades canônicas: UA / anos / M☉ / G = 4π²
- Teste de conservação de energia: drift 1.3e-14 em 100 órbitas (< 1e-6)
- `docs/architecture.md`, `docs/physics_notes.md`
- `docs/adr/ADR-001_physics_model.md` (decisão em aberto, deadline 2026-08-15)
- CMakeLists.txt com viewer opcional (`BUILD_VIEWER=OFF` por default)
