# Notas de Física — sephir-engine

## Unidades Canônicas

| Grandeza | Unidade | Símbolo |
|---|---|---|
| Comprimento | Unidade Astronômica | UA |
| Tempo | Ano Juliano | yr |
| Massa | Massa Solar | M☉ |
| Constante Gravitacional | **4π²** | G |

**Por que G = 4π²?**
Da 3ª lei de Kepler:

```
T² = (4π² / G·M) · a³
```

Com G = 4π², M = 1 M☉, a = 1 UA → **T = 1 ano**. Isso elimina fatores numéricos chatos e torna as condições iniciais do Sistema Solar triviais de escrever.

Conversão de referência:

```
G_SI = 6.674e-11 m³ kg⁻¹ s⁻²
G_canônico = 4π² ≈ 39.478  UA³ yr⁻² M☉⁻¹
```

---

## Integrador: Velocity Verlet

Algoritmo de 2ª ordem, **simplético** (preserva a estrutura simpléctica do hamiltoniano). Isso garante que o erro de energia *oscila* sem deriva secular, ao contrário de integradores Runge-Kutta explícitos.

### Algoritmo

Dado o estado `(xⁿ, vⁿ)`:

```
1. aⁿ   = F(xⁿ) / m            [acelerações no instante n]
2. xⁿ⁺¹ = xⁿ + vⁿ·dt + ½·aⁿ·dt²
3. aⁿ⁺¹ = F(xⁿ⁺¹) / m          [acelerações no instante n+1]
4. vⁿ⁺¹ = vⁿ + ½·(aⁿ + aⁿ⁺¹)·dt
```

### Propriedades
- Ordem: 2 (erro local O(dt³), global O(dt²))
- Simplético: sim → erro de energia é **limitado** (não cresce no tempo)
- Custo: 2 avaliações de força por passo

### Critério de dt
Para o teste de conservação (órbita de 1 UA):

```
T = 1 yr,  dt = 1e-3 yr  →  1000 passos/órbita
Drift medido: 1.3e-14  (critério: < 1e-6)
```

Para N-body com escalas menores (órbitas internas), reduzir dt proporcionalmente ao menor período.

---

## Força Gravitacional

Força sobre o corpo i causada pelo corpo j:

```
Fᵢⱼ = G · mᵢ · mⱼ / rᵢⱼ² · r̂ᵢⱼ
```

Implementação usa pares (i < j) e aplica a 3ª lei de Newton para economizar N²/2 avaliações.

---

## Alvo Futuro: Wisdom-Holman (ADR-001)

O integrador Wisdom-Holman (WHM) é um mapa simplético de ordem elevada específico para N-body com um corpo dominante (ex: Sistema Solar). Explora a separação hamiltoneana:

```
H = H_kepler + H_interações
```

Passos muito maiores que Velocity Verlet para a mesma precisão. Decisão de adoção em benchmark — ver `adr/ADR-001_physics_model.md`.

---

## Referências

- Wisdom & Holman (1991), *AJ* 102:1528 — mapa simplético original
- Hairer, Lubich & Wanner (2006), *Geometric Numerical Integration* — teoria simpléctica
- Murray & Dermott (1999), *Solar System Dynamics* — condições iniciais e unidades
