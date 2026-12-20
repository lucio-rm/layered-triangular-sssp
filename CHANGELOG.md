# Changelog

## [2.0.0-wip] - Fase 0 & Fase 1 (2026-12)
### Fixed (Errores auditados en v1)
- **Definición del grafo:** Se corrige la terminología ("aristas entre capas" → aristas bidireccionales *intra-capa*; el grafo no es un DAG sino un DAG de SCCs).
- **Bug de reconstrucción con punto flotante:** En v1, comparar `OPT[f][c] - w == cand` fallaba/colgaba en 379/400 instancias con `float` por redondeo IEEE 754. Se reemplaza por banderas explícitas de 4 bits por vértice (cero aritmética en la reconstrucción).
- **Caminos simples con pesos negativos:** La sobrescritura *in-place* de v1 fallaba en 683/1135 instancias aleatorias con pesos negativos (rebotes no simples entre Fase 1 y Fase 2). La PD desacoplada `L/R` resuelve el camino simple mínimo con pesos arbitrarios en $\Theta(N)$.
- **Contraejemplo "Serpiente":** El ejemplo 5×5 de v1 tenía solo 1 paso lateral (longitud 6). Se reemplaza por un generador verificado de longitud exacta $n^2/4 + 1$.
- **Reclamos eliminados:** Se purgan las afirmaciones sin sustento de v1 (ahorro "75 % memoria" contra baseline artificial $2n^2$, "un orden de magnitud" en Python, y aplicaciones no formalizadas a Seam Carving, OCT, CRR y Juegos).
- **Estado del arte:** Se incorpora comparación explícita contra HKRS (1997), Rosenfeld–Pfaltz (1966), Yen (1970) y baselines competitivos en C++20 (Dijkstra heap binario y Dial).

## [1.0.0-draft] - 2026-10-17 (Archivada en `archive/v1-initial-draft/`)
- Borrador inicial (`Investigacion.pdf`) y script Python original congelados como registro histórico.
