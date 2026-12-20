import heapq
import math
import random
from typing import List, Tuple, Sequence

Number = int | float
Run = Tuple[int, int, int]  # (fila, col_entrada, col_salida)


# ==============================================================================
# 1. ALGORITMO V2: PD DESACOPLADA L/R + BANDERAS DE 4 BITS + SALIDA POR CORRIDAS
#    Valido para caminos simples con pesos positivos, ceros Y NEGATIVOS.
#    Inmune a redondeo float y a bucles por empates de peso 0.
# ==============================================================================
def dp_decoupled_v2(piramide: Sequence[Sequence[Number]]) -> Tuple[Number, List[Run]]:
    if not piramide:
        return 0, []
    n = len(piramide)
    if n == 1:
        return piramide[0][0], [(0, 0, 0)]

    # Bit 0 (1): In[j] vino de (i-1, j) [si 0, vino de (i-1, j-1)]
    # Bit 1 (2): L[j] vino de L[j-1]    [si 0, entro en j]
    # Bit 2 (4): R[j] vino de R[j+1]    [si 0, entro en j]
    # Bit 3 (8): OPT[j] eligio R[j]     [si 0, eligio L[j]]
    flags = [bytearray(i + 1) for i in range(n)]
    prev_opt: List[Number] = [piramide[0][0]]

    for i in range(1, n):
        row = piramide[i]
        row_flags = flags[i]

        # Paso 1: Entradas verticales puras desde la fila i-1
        in_cost: List[Number] = [0] * (i + 1)
        in_cost[0] = prev_opt[0] + row[0]
        row_flags[0] |= 1  # unico padre: (i-1, 0)

        for j in range(1, i):
            up_left = prev_opt[j - 1]
            up_same = prev_opt[j]
            if up_same < up_left:
                in_cost[j] = up_same + row[j]
                row_flags[j] |= 1
            else:
                in_cost[j] = up_left + row[j]

        in_cost[i] = prev_opt[i - 1] + row[i]  # unico padre: (i-1, i-1), bit 0 = 0

        # Paso 2: Barrido L (solo movimientos hacia la derecha)
        L: List[Number] = [0] * (i + 1)
        L[0] = in_cost[0]
        for j in range(1, i + 1):
            cand = L[j - 1] + row[j]
            if cand < in_cost[j]:
                L[j] = cand
                row_flags[j] |= 2
            else:
                L[j] = in_cost[j]

        # Paso 3: Barrido R (solo movimientos hacia la izquierda)
        R: List[Number] = [0] * (i + 1)
        R[i] = in_cost[i]
        for j in range(i - 1, -1, -1):
            cand = R[j + 1] + row[j]
            if cand < in_cost[j]:
                R[j] = cand
                row_flags[j] |= 4
            else:
                R[j] = in_cost[j]

        # Paso 4: Consolidacion OPT[i] = min(L, R)
        curr_opt: List[Number] = [0] * (i + 1)
        for j in range(i + 1):
            if R[j] < L[j]:
                curr_opt[j] = R[j]
                row_flags[j] |= 8
            else:
                curr_opt[j] = L[j]

        prev_opt = curr_opt

    # Mejor destino en la base
    best_col = 0
    min_val = prev_opt[0]
    for j in range(1, n):
        if prev_opt[j] < min_val:
            min_val = prev_opt[j]
            best_col = j

    # Reconstruccion por corridas (inmune a floats y ceros)
    runs: List[Run] = []
    col = best_col
    for i in range(n - 1, 0, -1):
        exit_col = col
        if flags[i][col] & 8:  # vino de R (hacia la izquierda -> deshacer hacia la derecha)
            while flags[i][col] & 4:
                col += 1
        else:                  # vino de L (hacia la derecha -> deshacer hacia la izquierda)
            while flags[i][col] & 2:
                col -= 1
        enter_col = col
        runs.append((i, enter_col, exit_col))
        # Subir a fila i-1
        col = enter_col if (flags[i][enter_col] & 1) else (enter_col - 1)

    runs.append((0, 0, 0))
    runs.reverse()
    return min_val, runs


def expand_runs(runs: Sequence[Run]) -> List[Tuple[int, int]]:
    cells: List[Tuple[int, int]] = []
    for r, enter, exit_c in runs:
        step = 1 if exit_c >= enter else -1
        for c in range(enter, exit_c + step, step):
            cells.append((r, c))
    return cells


def validate_simple_path(
    piramide: Sequence[Sequence[Number]],
    cells: Sequence[Tuple[int, int]],
    expected_cost: Number,
    tol: float = 1e-9,
) -> None:
    n = len(piramide)
    assert cells, "Camino vacio"
    assert cells[0] == (0, 0), f"No empieza en (0,0): {cells[0]}"
    assert cells[-1][0] == n - 1, f"No termina en la base: {cells[-1]}"
    seen = set()
    total: Number = 0
    for idx, (r, c) in enumerate(cells):
        assert 0 <= r < n and 0 <= c <= r, f"Fuera de rango: {(r, c)}"
        assert (r, c) not in seen, f"Camino NO simple (repite {(r, c)})"
        seen.add((r, c))
        total += piramide[r][c]
        if idx > 0:
            pr, pc = cells[idx - 1]
            valid_down = (r == pr + 1) and (c == pc or c == pc + 1)
            valid_horiz = (r == pr) and abs(c - pc) == 1
            assert valid_down or valid_horiz, f"Arista ilegal: {(pr, pc)} -> {(r, c)}"

    if isinstance(expected_cost, float) or isinstance(total, float):
        assert math.isclose(total, expected_cost, rel_tol=tol, abs_tol=tol), (
            f"Costo real {total} != esperado {expected_cost}"
        )
    else:
        assert total == expected_cost, f"Costo real {total} != esperado {expected_cost}"


# ==============================================================================
# 2. VERSION IN-PLACE V1 (Solo valor, para verificar donde falla con negativos)
# ==============================================================================
def dp_inplace_v1_value(piramide: Sequence[Sequence[Number]]) -> Number:
    n = len(piramide)
    if n == 0:
        return 0
    if n == 1:
        return piramide[0][0]
    OPT = [[0] * (i + 1) for i in range(n)]
    OPT[0][0] = piramide[0][0]
    OPT[1][0] = piramide[1][0] + OPT[0][0]
    OPT[1][1] = piramide[1][1] + OPT[0][0]
    for i in range(2, n):
        a = i - 1
        OPT[i][a] = piramide[i][a] + min(OPT[i - 1][a - 1], OPT[i - 1][a])
        for j in range(a - 1, 0, -1):
            OPT[i][j] = piramide[i][j] + min(OPT[i - 1][j - 1], OPT[i - 1][j], OPT[i][j + 1])
        OPT[i][0] = piramide[i][0] + min(OPT[i - 1][0], OPT[i][1])
        for j in range(2, i):
            OPT[i][j] = min(OPT[i][j], piramide[i][j] + OPT[i][j - 1])
        OPT[i][i] = piramide[i][i] + min(OPT[i - 1][i - 1], OPT[i][i - 1])
    return min(OPT[n - 1])


# ==============================================================================
# 3. ORACULOS INDEPENDIENTES: FUERZA BRUTA DFS (CAMINOS SIMPLES) + DIJKSTRA
# ==============================================================================
def brute_force_simple_path(piramide: Sequence[Sequence[Number]]) -> Number:
    n = len(piramide)
    if n == 0:
        return 0
    best = float("inf")
    visited = [[False] * (i + 1) for i in range(n)]

    def dfs(r: int, c: int, cost: Number) -> None:
        nonlocal best
        if r == n - 1 and cost < best:
            best = cost
        # Horizontales
        if c > 0 and not visited[r][c - 1]:
            visited[r][c - 1] = True
            dfs(r, c - 1, cost + piramide[r][c - 1])
            visited[r][c - 1] = False
        if c < r and not visited[r][c + 1]:
            visited[r][c + 1] = True
            dfs(r, c + 1, cost + piramide[r][c + 1])
            visited[r][c + 1] = False
        # Descendentes
        if r + 1 < n:
            for nc in (c, c + 1):
                if not visited[r + 1][nc]:
                    visited[r + 1][nc] = True
                    dfs(r + 1, nc, cost + piramide[r + 1][nc])
                    visited[r + 1][nc] = False

    visited[0][0] = True
    dfs(0, 0, piramide[0][0])
    return best


def dijkstra_reference(piramide: Sequence[Sequence[Number]]) -> Number:
    n = len(piramide)
    if n == 0:
        return 0
    dist = [[float("inf")] * (i + 1) for i in range(n)]
    dist[0][0] = piramide[0][0]
    pq = [(piramide[0][0], 0, 0)]
    while pq:
        d, r, c = heapq.heappop(pq)
        if d > dist[r][c]:
            continue
        nbrs = []
        if r + 1 < n:
            nbrs.append((r + 1, c))
            nbrs.append((r + 1, c + 1))
        if c > 0:
            nbrs.append((r, c - 1))
        if c < r:
            nbrs.append((r, c + 1))
        for nr, nc in nbrs:
            nd = d + piramide[nr][nc]
            if nd < dist[nr][nc]:
                dist[nr][nc] = nd
                heapq.heappush(pq, (nd, nr, nc))
    return min(dist[n - 1])


# ==============================================================================
# 4. GENERADOR DE PIRAMIDE SERPIENTE REAL (Camino optimo exacto = n^2/4 + 1)
# ==============================================================================
def make_true_snake_pyramid(n: int, wall: int = 10**9) -> List[List[int]]:
    """Requiere n par >= 2 para que la base sea cuello de botella y fuerce cada barrido."""
    assert n >= 2 and n % 2 == 0, "Usar n par >= 2"
    pyr = [[wall] * (i + 1) for i in range(n)]
    pyr[0][0] = 1
    for i in range(1, n):
        rem = i % 4
        if rem == 1:
            pyr[i][i] = 1                      # cuello de botella derecho
        elif rem == 2:
            for j in range(0, i):              # barrido derecha -> izquierda
                pyr[i][j] = 1
        elif rem == 3:
            pyr[i][0] = 1                      # cuello de botella izquierdo
        else:
            for j in range(1, i + 1):          # barrido izquierda -> derecha
                pyr[i][j] = 1
    return pyr


# ==============================================================================
# 5. BATERIA DE VERIFICACION (PUERTA A)
# ==============================================================================
def run_all_checks() -> None:
    rng = random.Random(20261213)

    # Test 1: Fuerza bruta DFS con pesos NEGATIVOS, CEROS y POSITIVOS (n <= 6)
    print("[1/5] Verificando PD desacoplada v2 vs Fuerza Bruta DFS (pesos en [-50, 50])...")
    v1_failures_on_neg = 0
    total_dfs = 0
    for n, trials in [(1, 10), (2, 100), (3, 300), (4, 400), (5, 300), (6, 25)]:
        for _ in range(trials):
            pyr = [[rng.randint(-50, 50) for _ in range(i + 1)] for i in range(n)]
            bf = brute_force_simple_path(pyr)
            v2_cost, runs = dp_decoupled_v2(pyr)
            cells = expand_runs(runs)
            assert v2_cost == bf, f"DISCREPANCIA v2 vs DFS en n={n}: v2={v2_cost}, bf={bf}"
            validate_simple_path(pyr, cells, v2_cost)
            if dp_inplace_v1_value(pyr) != bf:
                v1_failures_on_neg += 1
            total_dfs += 1
    print(f"      OK ({total_dfs}/{total_dfs} exactos). Nota: v1 in-place fallo en {v1_failures_on_neg}/{total_dfs} casos con negativos.")

    # Test 2: Pesos no negativos (incluyendo muchos ceros) vs Dijkstra
    print("[2/5] Verificando pesos no negativos con empates de cero vs Dijkstra (n <= 25)...")
    for _ in range(300):
        n = rng.randint(1, 25)
        pyr = [[rng.choice([0, 0, 1, 2, 5]) for _ in range(i + 1)] for i in range(n)]
        dij = dijkstra_reference(pyr)
        v2_cost, runs = dp_decoupled_v2(pyr)
        assert v2_cost == dij
        validate_simple_path(pyr, expand_runs(runs), v2_cost)
    print("      OK (300/300 sin bucles ni discrepancias).")

    # Test 3: Punto flotante (floats) — el caso donde v1 se colgaba 379/400 veces
    print("[3/5] Verificando 500 instancias con floats aleatorios vs Dijkstra...")
    for _ in range(500):
        n = rng.randint(2, 30)
        pyr = [[rng.uniform(1e-6, 100.0) for _ in range(i + 1)] for i in range(n)]
        dij = dijkstra_reference(pyr)
        v2_cost, runs = dp_decoupled_v2(pyr)
        assert math.isclose(v2_cost, dij, rel_tol=1e-9, abs_tol=1e-9)
        validate_simple_path(pyr, expand_runs(runs), v2_cost, tol=1e-9)
    print("      OK (500/500 reconstrucciones exactas sin cuelgues).")

    # Test 4: Piramide Serpiente real (verifica exactamente n^2/4 + 1 celdas)
    print("[4/5] Verificando Piramide Serpiente real (camino optimo Theta(n^2))...")
    for n in (6, 20, 60, 120):
        pyr = make_true_snake_pyramid(n)
        expected_len = (n * n) // 4 + 1
        v2_cost, runs = dp_decoupled_v2(pyr)
        cells = expand_runs(runs)
        assert len(runs) == n, f"Corridas deberian ser O(n)={n}, fueron {len(runs)}"
        assert len(cells) == expected_len == v2_cost, (
            f"n={n}: esperadas {expected_len} celdas, obtenidas {len(cells)} (costo={v2_cost})"
        )
        if n <= 60:
            assert dijkstra_reference(pyr) == v2_cost
        validate_simple_path(pyr, cells, v2_cost)
    print("      OK (corridas = n exacto, celdas = n^2/4 + 1 exacto).")

    # Test 5: Pesos todos iguales (estres de empates) y rango extremo 1..10^9
    print("[5/5] Verificando pesos constantes y rango extremo [1, 10^9]...")
    for n in (1, 2, 3, 25):
        pyr_eq = [[7] * (i + 1) for i in range(n)]
        v2_cost, runs = dp_decoupled_v2(pyr_eq)
        assert v2_cost == 7 * n
        validate_simple_path(pyr_eq, expand_runs(runs), v2_cost)

        pyr_big = [[rng.randint(1, 10**9) for _ in range(i + 1)] for i in range(n)]
        dij = dijkstra_reference(pyr_big)
        v2_cost, runs = dp_decoupled_v2(pyr_big)
        assert v2_cost == dij
        validate_simple_path(pyr_big, expand_runs(runs), v2_cost)
    print("      OK.")
    print("\n>>> PUERTA A SUPERADA: 100% de las verificaciones en verde. <<<")


if __name__ == "__main__":
    run_all_checks()
