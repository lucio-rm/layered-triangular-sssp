#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <string>
#include <tuple>
#include <vector>
 
using i64 = int64_t;
using u32 = uint32_t;
using u8 = uint8_t;
 
constexpr i64 INF = std::numeric_limits<i64>::max() / 4;
 
struct Run {
    int row;
    int enter_col;
    int exit_col;
};
 
inline size_t flat_idx(int r, int c) {
    return (static_cast<size_t>(r) * (r + 1)) / 2 + static_cast<size_t>(c);
}
 
inline size_t total_vertices(int n) {
    return (static_cast<size_t>(n) * (n + 1)) / 2;
}
 
// ============================================================================
// 1. DP DESACOPLADA V2 (4-bit packed flags + O(n) rows + run reconstruction)
//    Valida para pesos positivos, ceros y negativos (caminos simples).
// ============================================================================
struct DPResult {
    i64 cost;
    std::vector<Run> runs;
    double ms_solve;
    double ms_reconstruct;
    size_t aux_bytes;
};
 
DPResult solve_dp_v2(int n, const std::vector<i64>& w) {
    using Clock = std::chrono::steady_clock;
    auto t0 = Clock::now();
 
    size_t N = total_vertices(n);
    std::vector<u8> packed_flags((N + 1) / 2, 0);
    std::vector<i64> prev_opt(n), curr_opt(n), in_cost(n), L(n), R(n);
    std::vector<u8> row_flags(n);
 
    prev_opt[0] = w[0];
 
    for (int i = 1; i < n; ++i) {
        size_t base = flat_idx(i, 0);
        std::fill(row_flags.begin(), row_flags.begin() + i + 1, u8{0});
 
        // 1) Bajadas verticales puras
        in_cost[0] = prev_opt[0] + w[base];
        row_flags[0] = 1;
        for (int j = 1; j < i; ++j) {
            i64 up_l = prev_opt[j - 1];
            i64 up_s = prev_opt[j];
            if (up_s < up_l) {
                in_cost[j] = up_s + w[base + j];
                row_flags[j] = 1;
            } else {
                in_cost[j] = up_l + w[base + j];
            }
        }
        in_cost[i] = prev_opt[i - 1] + w[base + i];
 
        // 2) Barrido L (hacia la derecha)
        L[0] = in_cost[0];
        for (int j = 1; j <= i; ++j) {
            i64 cand = L[j - 1] + w[base + j];
            if (cand < in_cost[j]) {
                L[j] = cand;
                row_flags[j] |= 2;
            } else {
                L[j] = in_cost[j];
            }
        }
 
        // 3) Barrido R (hacia la izquierda)
        R[i] = in_cost[i];
        for (int j = i - 1; j >= 0; --j) {
            i64 cand = R[j + 1] + w[base + j];
            if (cand < in_cost[j]) {
                R[j] = cand;
                row_flags[j] |= 4;
            } else {
                R[j] = in_cost[j];
            }
        }
 
        // 4) Consolidacion + empaquetado 4-bit (2 celdas por byte)
        for (int j = 0; j <= i; ++j) {
            if (R[j] < L[j]) {
                curr_opt[j] = R[j];
                row_flags[j] |= 8;
            } else {
                curr_opt[j] = L[j];
            }
            size_t idx = base + j;
            if (idx & 1) {
                packed_flags[idx >> 1] |= static_cast<u8>(row_flags[j] << 4);
            } else {
                packed_flags[idx >> 1] |= row_flags[j];
            }
        }
        prev_opt.swap(curr_opt);
    }
 
    int best_col = 0;
    i64 min_val = prev_opt[0];
    for (int j = 1; j < n; ++j) {
        if (prev_opt[j] < min_val) {
            min_val = prev_opt[j];
            best_col = j;
        }
    }
    auto t1 = Clock::now();
 
    auto get_flag = [&](int r, int c) -> u8 {
        size_t idx = flat_idx(r, c);
        return (packed_flags[idx >> 1] >> ((idx & 1) * 4)) & 0xF;
    };
 
    std::vector<Run> runs;
    runs.reserve(n);
    int col = best_col;
    for (int i = n - 1; i > 0; --i) {
        int exit_col = col;
        if (get_flag(i, col) & 8) {
            while (get_flag(i, col) & 4) ++col;
        } else {
            while (get_flag(i, col) & 2) --col;
        }
        int enter_col = col;
        runs.push_back({i, enter_col, exit_col});
        col = (get_flag(i, enter_col) & 1) ? enter_col : (enter_col - 1);
    }
    runs.push_back({0, 0, 0});
    std::reverse(runs.begin(), runs.end());
    auto t2 = Clock::now();
 
    size_t aux = packed_flags.capacity() + 5 * n * sizeof(i64) + n * sizeof(u8);
    return {
        min_val,
        std::move(runs),
        std::chrono::duration<double, std::milli>(t1 - t0).count(),
        std::chrono::duration<double, std::milli>(t2 - t1).count(),
        aux
    };
}
 
// ============================================================================
// 2. DP SOLO-VALOR CON PODA DE ESQUINAS (Para medir impacto real de la poda)
//    Solo pesos estrictamente positivos. Espacio auxiliar O(n).
// ============================================================================
std::pair<i64, double> solve_dp_pruned_value(int n, const std::vector<i64>& w) {
    using Clock = std::chrono::steady_clock;
    auto t0 = Clock::now();
    if (n == 1) return {w[0], 0.0};
 
    std::vector<i64> prev(n), curr(n);
    prev[0] = w[0];
    curr[0] = w[0] + w[1];
    curr[1] = w[0] + w[2];
    prev.swap(curr);
 
    for (int i = 2; i < n; ++i) {
        size_t base = flat_idx(i, 0);
        int a = i - 1;
        // Fase 1: derecha -> izquierda (poda esquina derecha)
        curr[a] = w[base + a] + std::min(prev[a - 1], prev[a]);
        for (int j = a - 1; j >= 1; --j) {
            curr[j] = w[base + j] + std::min({prev[j - 1], prev[j], curr[j + 1]});
        }
        // Fase 2: izquierda -> derecha (poda esquina izquierda en j=1)
        curr[0] = w[base] + std::min(prev[0], curr[1]);
        for (int j = 2; j < i; ++j) {
            curr[j] = std::min(curr[j], w[base + j] + curr[j - 1]);
        }
        curr[i] = w[base + i] + std::min(prev[i - 1], curr[i - 1]);
        prev.swap(curr);
    }
 
    i64 ans = *std::min_element(prev.begin(), prev.begin() + n);
    auto t1 = Clock::now();
    return {ans, std::chrono::duration<double, std::milli>(t1 - t0).count()};
}
 
// ============================================================================
// 3. DIJKSTRA IMPLICITO CON HEAP BINARIO (Baseline general justo, sin adj list)
// ============================================================================
struct GraphResult {
    i64 cost;
    size_t path_len;
    double ms_solve;
    double ms_reconstruct;
    size_t aux_bytes;
};
 
GraphResult solve_dijkstra(int n, const std::vector<i64>& w) {
    using Clock = std::chrono::steady_clock;
    auto t0 = Clock::now();
 
    size_t N = total_vertices(n);
    std::vector<i64> dist(N, INF);
    std::vector<int32_t> parent(N, -1);
 
    struct Node {
        i64 d;
        u32 rc;
        bool operator>(const Node& o) const { return d > o.d; }
    };
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
 
    dist[0] = w[0];
    pq.push({w[0], 0});
 
    while (!pq.empty()) {
        auto [d, rc] = pq.top();
        pq.pop();
        int r = static_cast<int>(rc >> 16);
        int c = static_cast<int>(rc & 0xFFFF);
        size_t u = flat_idx(r, c);
        if (d > dist[u]) continue;
 
        auto relax = [&](int nr, int nc, size_t v) {
            i64 nd = d + w[v];
            if (nd < dist[v]) {
                dist[v] = nd;
                parent[v] = static_cast<int32_t>(u);
                pq.push({nd, (static_cast<u32>(nr) << 16) | static_cast<u32>(nc)});
            }
        };
 
        if (r + 1 < n) {
            relax(r + 1, c, u + r + 1);
            relax(r + 1, c + 1, u + r + 2);
        }
        if (c > 0) relax(r, c - 1, u - 1);
        if (c < r) relax(r, c + 1, u + 1);
    }
 
    size_t base_last = flat_idx(n - 1, 0);
    size_t best_u = base_last;
    for (int j = 1; j < n; ++j) {
        if (dist[base_last + j] < dist[best_u]) best_u = base_last + j;
    }
    i64 min_val = dist[best_u];
    auto t1 = Clock::now();
 
    std::vector<int32_t> path;
    for (int32_t cur = static_cast<int32_t>(best_u); cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    auto t2 = Clock::now();
 
    size_t aux = dist.capacity() * sizeof(i64) + parent.capacity() * sizeof(int32_t);
    return {
        min_val,
        path.size(),
        std::chrono::duration<double, std::milli>(t1 - t0).count(),
        std::chrono::duration<double, std::milli>(t2 - t1).count(),
        aux
    };
}
 
// ============================================================================
// 4. ALGORITMO DE DIAL (Buckets circulares de tamano W + 1 — baseline serio)
//    Requiere pesos enteros en [1, W].
// ============================================================================
GraphResult solve_dial(int n, const std::vector<i64>& w, int W) {
    using Clock = std::chrono::steady_clock;
    auto t0 = Clock::now();
 
    size_t N = total_vertices(n);
    std::vector<i64> dist(N, INF);
    std::vector<int32_t> parent(N, -1);
 
    int M = W + 1;
    std::vector<std::vector<u32>> buckets(M);
 
    dist[0] = w[0];
    i64 cur_d = w[0];
    buckets[cur_d % M].push_back(0);
    size_t active = 1;
 
    while (active > 0) {
        int b = static_cast<int>(cur_d % M);
        if (buckets[b].empty()) {
            ++cur_d;
            continue;
        }
        u32 rc = buckets[b].back();
        buckets[b].pop_back();
        --active;
 
        int r = static_cast<int>(rc >> 16);
        int c = static_cast<int>(rc & 0xFFFF);
        size_t u = flat_idx(r, c);
        if (cur_d > dist[u]) continue;
 
        auto relax = [&](int nr, int nc, size_t v) {
            i64 nd = cur_d + w[v];
            if (nd < dist[v]) {
                dist[v] = nd;
                parent[v] = static_cast<int32_t>(u);
                buckets[nd % M].push_back((static_cast<u32>(nr) << 16) | static_cast<u32>(nc));
                ++active;
            }
        };
 
        if (r + 1 < n) {
            relax(r + 1, c, u + r + 1);
            relax(r + 1, c + 1, u + r + 2);
        }
        if (c > 0) relax(r, c - 1, u - 1);
        if (c < r) relax(r, c + 1, u + 1);
    }
 
    size_t base_last = flat_idx(n - 1, 0);
    size_t best_u = base_last;
    for (int j = 1; j < n; ++j) {
        if (dist[base_last + j] < dist[best_u]) best_u = base_last + j;
    }
    i64 min_val = dist[best_u];
    auto t1 = Clock::now();
 
    std::vector<int32_t> path;
    for (int32_t cur = static_cast<int32_t>(best_u); cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    auto t2 = Clock::now();
 
    size_t aux = dist.capacity() * sizeof(i64) + parent.capacity() * sizeof(int32_t) + M * sizeof(std::vector<u32>);
    return {
        min_val,
        path.size(),
        std::chrono::duration<double, std::milli>(t1 - t0).count(),
        std::chrono::duration<double, std::milli>(t2 - t1).count(),
        aux
    };
}
 
std::vector<i64> gen_random(int n, int W, uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<i64> dist(1, W);
    size_t N = total_vertices(n);
    std::vector<i64> w(N);
    for (size_t k = 0; k < N; ++k) w[k] = dist(rng);
    return w;
}
 
int main(int argc, char** argv) {
    std::string mode = (argc > 1) ? argv[1] : "verify";
 
    if (mode == "verify") {
        for (int t = 0; t < 200; ++t) {
            int n = 2 + (t % 80);
            int W = (t % 2 == 0) ? 100 : 1000;
            auto w = gen_random(n, W, 1000 + t);
            auto r_dp = solve_dp_v2(n, w);
            auto [p_val, _] = solve_dp_pruned_value(n, w);
            auto r_dij = solve_dijkstra(n, w);
            auto r_dial = solve_dial(n, w, W);
 
            // Validar costo reconstruido de DP v2
            i64 check_sum = 0;
            for (const auto& run : r_dp.runs) {
                int step = (run.exit_col >= run.enter_col) ? 1 : -1;
                for (int c = run.enter_col; c != run.exit_col + step; c += step) {
                    check_sum += w[flat_idx(run.row, c)];
                }
            }
            if (!(r_dp.cost == p_val && p_val == r_dij.cost && r_dij.cost == r_dial.cost && check_sum == r_dp.cost)) {
                std::cerr << "FAIL en trial " << t << " n=" << n << "\n";
                return 1;
            }
        }
        std::cout << "[OK] C++20 verificado: 200/200 instancias coinciden entre DP_v2, DP_pruned, Dijkstra y Dial.\n";
        return 0;
    }
 
    if (mode == "bench") {
        // Warm-up
        auto w_warm = gen_random(500, 1000, 42);
        volatile i64 sink = solve_dp_v2(500, w_warm).cost;
        (void)sink;
 
        int W = 1000;
        std::vector<int> sizes = {250, 500, 1000, 2000, 3000, 4000};
        int reps = 15; // Subir a 30 para la corrida final del paper
 
        std::cout << "n,N,W,rep,dp_v2_solve_ms,dp_v2_rec_ms,dp_pruned_val_ms,dial_solve_ms,dijkstra_solve_ms,dp_v2_bytes,dijkstra_bytes\n";
        for (int n : sizes) {
            size_t N = total_vertices(n);
            for (int r = 0; r < reps; ++r) {
                auto w = gen_random(n, W, 20260000ULL + n * 100ULL + r);
                auto r_dp = solve_dp_v2(n, w);
                auto [p_val, p_ms] = solve_dp_pruned_value(n, w);
                auto r_dial = solve_dial(n, w, W);
                auto r_dij = solve_dijkstra(n, w);
 
                if (r_dp.cost != r_dij.cost || r_dp.cost != r_dial.cost || r_dp.cost != p_val) {
                    std::cerr << "MISMATCH en n=" << n << " rep=" << r << "\n";
                    return 2;
                }
                std::cout << n << "," << N << "," << W << "," << r << ","
                          << r_dp.ms_solve << "," << r_dp.ms_reconstruct << ","
                          << p_ms << "," << r_dial.ms_solve << "," << r_dij.ms_solve << ","
                          << r_dp.aux_bytes << "," << r_dij.aux_bytes << "\n";
            }
        }
    }
    return 0;
}

