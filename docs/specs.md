# Especificación Formal — Camino Mínimo en Digrafo Triangular Estratificado

## 1. Definición del grafo
Dado un entero $n \ge 1$, definimos el digrafo estratificado $G_n = (V, E, w)$:
- **Vértices:** $V = \{(i, j) \in \mathbb{Z}^2 \mid 0 \le i < n,\; 0 \le j \le i\}$.
  - Altura (número de filas): $n$.
  - Tamaño de la entrada (número de vértices): $N = |V| = \frac{n(n+1)}{2} = \Theta(n^2)$.
- **Aristas dirigidas:** $E = E_{\text{down}} \cup E_{\text{horiz}}$, con $|E| = \Theta(N)$:
  - Inter-capa descendentes: $E_{\text{down}} = \{((i-1, j-1) \to (i, j)) \mid 1 \le i < n,\; 1 \le j \le i\} \cup \{((i-1, j) \to (i, j)) \mid 1 \le i < n,\; 0 \le j < i\}$.
  - Intra-capa horizontales: $E_{\text{horiz}} = \{((i, j) \to (i, j+1)),\; ((i, j+1) \to (i, j)) \mid 1 \le i < n,\; 0 \le j < i\}$.
- **Convención de costo:** Cada vértice $(i, j)$ posee peso $w(i, j)$. El costo de una caminata $P = \langle u_0, u_1, \dots, u_k \rangle$ es $C(P) = \sum_{t=0}^{k} w(u_t)$, pagando el peso al ingresar a cada vértice, **incluido el ápice $u_0 = (0,0)$**.

## 2. Regímenes de pesos y problema
Se busca un camino desde $(0,0)$ hasta cualquier vértice de la base $\{(n-1, j) \mid 0 \le j < n\}$ de costo mínimo:
1. **Régimen A (Pesos estrictamente positivos, $w(u) > 0$):** toda caminata óptima es camino simple; valen tanto la PD desacoplada como la PD *in-place* y la observación de aristas dominadas en las esquinas.
2. **Régimen B (Pesos no negativos, $w(u) \ge 0$):** existe un camino simple óptimo; la PD desacoplada con registro explícito de predecesores evita bucles por empates de peso cero.
3. **Régimen C (Pesos reales arbitrarios, incluidos $w(u) < 0$):**
   - Para **caminos simples** (sin repetir vértices): cada fila es una componente fuertemente conexa (SCC) visitada en un único tramo contiguo y monótono. La PD desacoplada ($L/R$) lo resuelve exactamente en $\Theta(N)$ tiempo.
   - Para **caminatas** (walks): si existe un par adyacente en una misma fila con $w(i, j) + w(i, j+1) < 0$, el costo diverge a $-\infty$.

## 3. Salida y modelo de memoria
- **Costo óptimo** (escalar) y **camino óptimo comprimido por corridas**: lista de $n$ tuplas `(fila, col_entrada, col_salida)` en espacio $\Theta(n)$, expandible a la lista explícita de celdas bajo demanda ($\Omega(n)$ mejor caso, $\Theta(n^2)$ peor caso "serpiente").
- **Representación de reconstrucción sin errores de redondeo:** en lugar de comparar sumas en punto flotante (`OPT[f][c] - w == cand`), se almacena una máscara de **4 bits por vértice** (`up_same_col`, `L_from_left`, `R_from_right`, `opt_is_R`), manteniendo únicamente 2 filas activas de costos ($O(n)$) durante el cálculo.
