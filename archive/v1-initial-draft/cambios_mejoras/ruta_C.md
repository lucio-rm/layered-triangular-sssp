# Informe técnico y estratégico: "Relajación Bidireccional In-Place y Poda por Dominancia Geométrica"

Autor evaluado: L. Romero Mascaró (manuscrito del 17-oct-2026, 14 págs.). Informe del 24-oct-2026.

Marcas usadas:
- **[V]** verificado por mí con código o fuente abierta en esta sesión.
- **[M]** dato de memoria. Confirmalo antes de citarlo.
- **[D]** derivado por mí en papel. Todavía NO lo probé con código (se interrumpió la corrida). Tratalo como hipótesis hasta correr la prueba de fuerza bruta de la sección 4.

---

## 0. Veredicto

| Pregunta | Respuesta |
|---|---|
| ¿Es veraz? | El núcleo sí. El algoritmo es correcto [V]. Varias afirmaciones periféricas son falsas o están sin sustento (sección 2). |
| ¿Estuvo bien lo aplicado e investigado? | La PD de dos barridos y su prueba de optimalidad, sí. Las aplicaciones (seam carving, OCT, finanzas, juegos), no. |
| ¿Está bien explicado? | La estructura es buena. Faltan rigor en el Lema, el Teorema 1 y la inducción, y la metodología experimental. |
| Influencia 1–100 | Teoría de algoritmos: **3**. Ingeniería, docencia y código de referencia: **6–8**. Otros ámbitos: **1** (las aplicaciones no se sostienen). Techo realista con el trabajo de este informe: **10–20**. |
| ¿Nadie lo planteó antes? | Literalmente no encontré un paper con esta pirámide y esta poda. Pero la técnica es clásica y la cota Θ(N) ya está implicada por resultados de 1997 (sección 1). Mi búsqueda fue acotada, no sistemática. |
| ¿Digno de algo? | Sí, de una nota técnica, un repositorio y material docente. Todavía no de una revista de primer nivel, y menos de "avance científico importante". |
| ¿Con ciclos negativos se resuelve P = NP? | **No** (sección 6.5). |
| ¿Nivel STOC/FOCS/SODA con ESTE problema? | **No** (sección 6.4). Existe una ruta posible, pero cambiando de problema y con colaborador. |

Escala de influencia usada: 100 = Dijkstra 1959 o Bellman-Ford. 50 = resultado tipo HKRS 1997. 20 = buen paper de conferencia especializada. 5 = buen trabajo estudiantil o nota técnica.

### 0.1 Lo que verifiqué [V]

- **Corrección.** El algoritmo del paper se comparó contra Dijkstra con 30 000 instancias aleatorias (n ≤ 10, 4 distribuciones de pesos) y 300 más (n = 30…80).
  - La tabla de óptimos coincide en todas, con 0 fallos.
  - Dijkstra coincide con Bellman-Ford en n ≤ 6.
  - Los caminos reconstruidos son válidos y de costo óptimo.
  - La versión sin poda también es correcta.
- **Poda (Teorema 1).** A n = 2000 ahorra 3 997 evaluaciones de ≈ 4 000 000 (**0,1 %**). Son O(n) ahorros sobre Θ(n²).
- **La "pirámide serpiente" de 5×5 no es una serpiente.** Su camino óptimo es (0,0),(1,1),(2,1),(2,0),(3,0),(4,0): largo 6 y un solo paso lateral.
  - Con un corredor bien construido, el camino óptimo mide ≈ 0,25 n² celdas (n = 40…320), y el óptimo coincide con el corredor.
  - El fenómeno Θ(n²) de la reconstrucción es real, pero el ejemplo del paper no lo muestra.
- **Floats.**
  - La tabla es correcta en 400/400 instancias (contra Dijkstra, tolerancia 1e-9).
  - La reconstrucción del paper (`OPT[f][c] - piramide[f][c] == candidato`) **se cuelga en 379/400** por redondeo.
  - Cambiando la prueba a `piramide[f][c] + candidato == OPT[f][c]`, funciona 400/400.
- **Tiempos en Python** (secuencial, mejor de 3, `heapq`):
  - La PD gana ×3,9 (n = 200), ×4,4 (n = 400) y ×4,5 (n = 800).
  - Pendientes log-log: PD 2,06–2,16; Dijkstra 2,20–2,23.
  - Tu propia Fig. 4 muestra ≈ 5× en n = 1000. **"Un orden de magnitud" es falso en Python.**
- **Tiempos en C++ -O2** (benchmark previo, pesos enteros 1…100, n = 250…4000): la PD es 46–56× más rápida que Dijkstra con heap binario y 8–15× más rápida que Dial (buckets).
  - Ese benchmark corrió un binario anterior. El nuevo, con W = 1000, quedó sin correr.

### 0.2 Lo que NO pude verificar

- Chiu et al. 2010: la página devolvió captcha. No sé cómo construyen su grafo.
- Si HKRS cubre explícitamente dirigidos. El abstract que leí no lo dice.
- Premio y sede de Duan et al. 2025.
- Fechas de convocatoria de WICC, JAIIO y SOSA.
- Todo lo marcado [D].

---

## 1. Estado del arte (lo que ya existe)

| Referencia | Qué establece | Cómo te afecta | Estado |
|---|---|---|---|
| Henzinger, Klein, Rao, Subramanian, *J. Comput. Syst. Sci.* 55(1):3–23 (1997) | SSSP en tiempo lineal en grafos planares con longitudes no negativas | La pirámide es planar, así que **Θ(N) ya está implicado**. Se cita habitualmente para dígrafos planares. | Abstract [V]. Cobertura de dirigidos: confirmar en el texto. |
| Condensación en componentes fuertes (Tarjan 1972) | Digrafo = DAG de SCC | Tus SCC son exactamente las filas, y cada una es un camino bidireccional. Es el marco correcto. | [M] |
| Rosenfeld y Pfaltz, *JACM* 13(4):471–494 (1966) | Transformada de distancia con dos barridos (adelante y reverso) | Es el mismo truco de dos pasadas. | [V] |
| Yen, *Quart. Appl. Math.* 27(4) (1970) | Bellman-Ford relajando en dos subgrafos acíclicos, adelante y atrás | Es el mismo principio. | Título [V], contenido [M] |
| Felzenszwalb y Huttenlocher, *IJCV* 70 (2006) | Mensajes min-suma en tiempo lineal con dos pasadas para costo lineal | Es el análogo en visión de tu relajación por fila (Viterbi con costo L1). | Título [V], contenido [M] |
| Project Euler #82 y problemas de entrevista "min path con izq/der/abajo" | Mismo truco en grilla rectangular | El problema de grilla con pasos laterales es un ejercicio clásico. | [M]. Los foros que vi planteaban la pregunta sin respuesta. |
| Avidan y Shamir (2007) | Un seam es 8-conexo y tiene exactamente un píxel por fila | Invalida tu aplicación a seam carving como está escrita. | [V] |
| Duan, Mao, Mao, Shu, Yin, arXiv:2504.17033 | O(m log^{2/3} n) determinístico en dirigidos con pesos reales ≥ 0 | Contexto: Dijkstra ya no es el techo en general. | Abstract [V]. Sede no confirmada. |
| Dial (1969), Thorup (1999), Cherkassky-Goldberg-Radzik (1996) | Baselines para pesos enteros | Son los rivales serios, no `heapq`. | [M] |
| Chaudhuri y Zaroliagis, *Algorithmica* (2000) | Caminos mínimos en dígrafos de treewidth chico | Relevante para generalizar. | [M] |

**Qué es defendible como tuyo:** una exposición autocontenida, simple y verificada de la PD por filas con prueba, implementación y benchmark. La frase "nadie lo planteó con MIS podas, MI grafo y MI algoritmo" describe autoría, no novedad. Con esa frase en un paper, un revisor te la rechaza al primer intento.

**Redacción segura:** "Hasta donde sabemos, ningún trabajo previo trata exactamente esta pirámide con poda de esquinas, aunque la técnica se relaciona con [HKRS97, RP66, Yen70, FH06]".

**Búsqueda sistemática que falta.** Hacela en Google Scholar, DBLP, arXiv (cs.DS, cs.CV), Semantic Scholar y zbMATH. Cadenas sugeridas:
- "shortest path" "layered" "intra-layer" bidirectional
- "two-pass" "min-plus" row relaxation
- "strongly connected components" condensation shortest path linear
- "triangular grid" shortest path "lateral moves"
- "seam carving" "horizontal" moves seam
- "distance transform" "arbitrary weights" two-pass exact

Anotá las fechas de búsqueda y los resultados, incluidos los negativos.

---

## 2. Auditoría afirmación por afirmación

| # | Afirmación del manuscrito | Veredicto | Evidencia y acción |
|---|---|---|---|
| 1 | Óptimo global correcto | ✅ | 30 300 instancias sin fallos [V] |
| 2 | Tiempo Θ(N) | ✅ correcto, ⚠ no nuevo | HKRS97 y condensación. Presentalo como simplicidad y constantes. |
| 3 | "Dijkstra es lo estándar y queda forzado" | ❌ | Es un hombre de paja: el digrafo es un DAG de caminos bidireccionales. Reformulá el Obstáculo. |
| 4 | Poda de esquinas (Teorema 1) | ✅ correcta, ⚠ irrelevante | Ahorra ~2n evaluaciones de n². No la vendas como contribución central. |
| 5 | "75 % menos memoria" | ❌ | Compara contra 2n² celdas (baseline artificial). ESTRELLA nunca necesitó ser una matriz: es una fila temporal, O(n). Sacalo del resumen. |
| 6 | "Aceleración de un orden de magnitud" | ❌ | ≈ 4–5× en Python [V]. En C++: ≈ 50× vs heap binario y 8–15× vs Dial. Reportá ambos. |
| 7 | Cota inferior Ω(N) | ✅ | Falta la prueba por adversario (sección 3.6). |
| 8 | Reconstrucción O(n²) en el peor caso | ⚠ | El camino explícito es Θ(n²) celdas, pero su codificación por corridas (fila, columna de entrada, columna de salida) es O(n). |
| 9 | Ejemplo "serpiente" | ❌ ejemplo, ✅ fenómeno | La matriz dada tiene un solo paso lateral [V]. Corregí con un corredor real. |
| 10 | "Con ciclos negativos y camino simple es NP-hard" | ❌ para esta clase | Es cierto en grafos generales. En la pirámide, cada fila se visita en una única corrida monótona, y la DP L/R lo resuelve en Θ(N) [D]. |
| 11 | "v > 0 es indispensable" | ⚠ | Lo único necesario es no tener ciclos negativos. Eso equivale a v(i,j) + v(i,j+1) ≥ 0 en cada par lateral [D]. La poda sí requiere v > 0. |
| 12 | Isomorfismo con seam carving | ❌ | Un seam tiene un píxel por fila [V]. Un paso lateral intra-fila deja de ser seam y rompe la imagen rectangular. |
| 13 | Isomorfismo con OCT, "quirófano" y "tiempo real" | ⚠ sin sustento | El B-scan es rectangular, no triangular. No verifiqué el grafo de Chiu. No hay datos clínicos ni de tiempo real. |
| 14 | Isomorfismo con el árbol binomial CRR | ❌ | Los nodos (i,j) son precios exógenos. No se "rebalancea" lateralmente pagando un costo. |
| 15 | Juegos secuenciales con renegociación | ❌ | No hay modelo de juego definido. |
| 16 | Buchwald y Genender (2026) como fuente | ⚠ | Apuntes de cátedra. Sirven para el curso, no son fuente científica. |
| 17 | Mediciones en paralelo con `ProcessPoolExecutor` | ⚠ | Los procesos compiten por caché, memoria y frecuencia. Medí secuencialmente y fijá el núcleo. |
| 18 | "Error residual acotado, sin deriva" (Fig. 3) | ⚠ | Llega a ~0,03 s sobre 0,9 s (≈ 3 %) y oscila. Usá error relativo y ajustá a·n^b con b libre. |
| 19 | Extensión a pirámide 3D (líneas futuras) | ❌ ingenua | En una capa 2D los caminos no son monótonos y el Lema 1 no vale. Ver sección 7. |
| 20 | Hirschberg para espacio Θ(n) | ✅ idea, ⚠ incompleta | Requiere salida por corridas o streaming, no una lista de celdas. |

---

## 3. Correcciones formales y metodológicas inmediatas

### 3.1 Notación

1. `E_horiz` está rotulado "entre capas" y es **intra-capa**. Corregilo en toda la sección 2.
2. Unificá v(i,j) y w(i,j). Declará la convención: **el peso se paga al ingresar al vértice, incluido el ápice**.
3. Los punteros `p, d, u, a` chocan con otras letras y nombres. Usá `lo = 0`, `lo+1`, `hi = i`, `hi-1`.
4. Distinguí siempre n (filas) de N = n(n+1)/2 (vértices). Evitá "lineal" sin decir respecto de qué.
5. Justificá "planar": el grafo subyacente es la red triangular (dibujo en el plano sin cruces). Aclará que planar no es hipótesis que uses en la prueba.
6. Cambiá "Digrafos Planares Triangulares" por algo exacto: "digrafos estratificados con aristas laterales bidireccionales (pirámide triangular)".
7. Definí formalmente costo de camino, camino vs. caminata (walk), y distancia δ(s,(i,j)).
8. El texto mezcla persona ("defino", "demostramos", "mi algoritmo"). Elegí la impersonal o el "nosotros".

### 3.2 Lema 1 (monotonía horizontal)

- **Hecho estructural que falta decir.** Las filas son las componentes fuertemente conexas. Una vez que se sale de la fila i no se vuelve a ella, así que **cada fila se visita en un único tramo contiguo**.
- Una inversión de sentido dentro de un tramo contiguo revisita **inmediatamente** el vértice anterior. La prueba se reduce a una línea: con pesos positivos, eliminar el ciclo de longitud 2 baja el costo.
- El enunciado debe decir "toda caminata de costo mínimo es un camino simple y monótono dentro de cada fila".
- Con pesos ≥ 0 hay empates, y vale "existe un óptimo monótono". Explicitá qué usás (> 0 o ≥ 0).

### 3.3 Teorema 1 (poda)

- El enunciado "los extremos nunca pueden formar parte de un camino óptimo" es demasiado fuerte: una esquina puede ser el destino o un punto de entrada con corrida de largo 0.
- Lo correcto es hablar de **aristas dominadas**: (i,i)→(i,i−1) y (i,0)→(i,1), para i ≥ 2, con pesos > 0.
- Aclará que la poda ahorra O(1) por fila, es decir O(n) en total. Presentala como observación y no como pilar del resultado.
- Con pesos negativos, la poda puede fallar: si v(i,i) < 0, la entrada por la esquina puede ser estrictamente mejor [D].
- Definí OPT\*[i][j] formalmente como el mínimo costo entre caminos que entran a la fila i en k ≥ j y avanzan a la izquierda hasta j. Aclará que con la poda el valor almacenado en `OPT*[i][a]` es una **versión restringida** (≥ el verdadero), y probá que no cambia el OPT final.

### 3.4 Demostración inductiva (sección 4.1)

1. El caso base i = 1 cita el Teorema 1, que está enunciado para i ≥ 2. Probalo directamente (ambos vértices de la fila 1 tienen un único padre).
2. La "inducción interna" no está formalizada. Agregá **invariantes de bucle** explícitos:
   - Fase 1 (j decreciente): `OPT*[i][j]` = mínimo costo con entrada k ≥ j y avance a izquierda.
   - Fase 2 (j creciente): `OPT[i][j]` = min(`OPT*[i][j]`, v + `OPT[i][j−1]`) = δ(s,(i,j)).
3. Probá explícitamente que Fase 2 no introduce caminatas no simples. Con v > 0 es inocuo, porque cualquier revisita cuesta más.
4. Tratá los empates. Decí qué camino devuelve la reconstrucción y por qué termina.
5. Formulá P(i) como "para todo j, OPT[i][j] = δ(s,(i,j))" y cerrá con el mínimo sobre la base.

### 3.5 Hipótesis y modelo

- Declará el modelo: RAM de palabra, con sumas y comparaciones en tiempo O(1), enteros o reales. Aclará si usás float (el redondeo importa, ver 3.7).
- Declará que el resultado es para pesos en vértices estrictamente positivos. Los generalizá en la sección 4.2.
- Reformulá la hipótesis del Resumen: "Dijkstra fuerza O(N log N)" pasa a "el algoritmo genérico de Dijkstra cuesta O(N log N); este problema admite O(N) por estructura".

### 3.6 Complejidad

- Probá Ω(N) con un **argumento de adversario**: cualquier celda no leída puede reducirse a un valor que haga óptimo un camino por ella (todo vértice está en algún camino ápice→base).
- Aclará que Θ(N) es lineal en el tamaño de la entrada y Θ(n²) en la altura.
- Para la comparación con Dijkstra, escribí O(N log N) con heap binario y mencioná que con heap de Fibonacci es O(E + V log V) = O(N log N) igual, porque E = Θ(V).
- Eliminá "refutación del mito O(n)". No había mito: el espacio O(n) vale para el valor y Θ(N) para el camino con la tabla completa.

### 3.7 Reconstrucción

1. Cambiá la igualdad a `piramide[f][c] + candidato == OPT[f][c]`. Así el cálculo es idéntico al de la tabla y no depende del redondeo [V].
2. Alternativa mejor: guardar 2 bits por celda con la dirección del predecesor.
3. Devolvé el camino como **lista de corridas** (fila, col_entrada, col_salida): O(n) palabras. Expandí a celdas solo bajo demanda.
4. Eliminá `if destino[0] == float('inf')` (código muerto).
5. Probá terminación: con v > 0, las aristas "ajustadas" (tight) forman un DAG, porque OPT decrece estrictamente.

### 3.8 Metodología experimental (sección 5)

1. Medí **secuencialmente**, con núcleo fijo, calentamiento y ≥ 30 repeticiones. Reportá mediana e IQR con intervalo bootstrap.
2. Ajustá a·n^b y reportá b con su intervalo, en vez de imponer n². Mis pendientes: PD 2,06–2,16; Dijkstra 2,20–2,23 [V].
3. Agregá un benchmark en C++ o Rust, ya que Python mide sobre todo el intérprete.
4. Incluí baselines serios: Dial, radix heap, delta-stepping, Dijkstra de librería (Boost, igraph, SciPy). Contra Dial la ganancia es 8–15× en C++ [V].
5. Extendé n hasta 10⁴ o 3·10⁴ (N ≈ 5·10⁷ a 4,5·10⁸) y reportá memoria pico.
6. Informá hardware, versiones, semillas y publicá el repositorio con CI.
7. Agregá entradas adversarias (sección 4.4).
8. Fig. 3: usá error **relativo** y explicá la oscilación.
9. Fig. 4: aclará que Dijkstra no usa corte temprano. Medí también esa variante (la diferencia fue chica en mis pruebas).

### 3.9 Bibliografía

Agregá como mínimo: HKRS97, Rosenfeld–Pfaltz 1966, Yen 1970, Tarjan 1972, Dial 1969, Thorup, Cherkassky–Goldberg–Radzik 1996, Felzenszwalb–Huttenlocher 2006, Duan et al. 2025 y trabajos sobre seam carving mejorado. Sacá los apuntes de cátedra como fuente científica o marcalos como material docente.

### 3.10 Sección de aplicaciones

Reescribila como **"Aplicaciones potenciales"** con lenguaje condicional.
- Eliminá CRR y juegos, salvo que definas un modelo formal.
- Seam carving: reformulá sin pasos intra-fila, o con una definición explícita de "seam generalizado".
- OCT: solo si usás datos públicos y comparás con el método de Chiu.
- Conexión real y defendible: **Viterbi o min-suma con costo de transición lineal**, transformadas de distancia y escaneo estéreo.

### 3.11 Integridad científica

- Verificá vos mismo cada demostración. Los asistentes de IA, incluido yo, pueden errar, y [D] significa sin probar.
- Declará el uso de IA según la política de cada venue.
- Si el trabajo salió de la cátedra, nombrá a los docentes en agradecimientos o autoría según corresponda.

---

## 4. Brechas técnicas faltantes

### 4.1 Benchmark contra otras estructuras

| Estructura | Qué mide | Resultado esperado |
|---|---|---|
| Dijkstra con heap binario y d-ario | Baseline clásico | PD 4–5× (Python), ~50× (C++) |
| Dial (buckets) y radix heap | Baseline para enteros | PD 8–15× en C++ [V] |
| Delta-stepping | Baseline paralelizable | PD gana en un hilo. Medir con p hilos. |
| Bellman-Ford alternado (Yen) | Mismo principio generalizado | Con 2 barridos por fila empata. Sin la estructura por filas, pierde. |
| SPFA | Heurística popular | PD gana y es determinista |
| Barrido en grilla rectangular | Mismo código sin poda | Diferencia ≈ 0 (la poda ahorra ~2n) |
| Librerías (Boost, igraph, SciPy) | Software real | PD gana por órdenes de magnitud por overhead |
| HKRS97 y Duan et al. | Referencia teórica | No son prácticos. Compará solo en teoría. |

Métricas: tiempo, ciclos por vértice, fallos de caché (`perf stat`), memoria pico, escalabilidad en n y en p hilos.

### 4.2 Pesos en aristas y grafos no simétricos [D]

- Costos descendentes d(i,j,0) y d(i,j,1) arbitrarios, **incluso negativos**.
- Costos laterales asimétricos: r(i,j) de j→j+1 y l(i,j) de j+1→j.
- **Condición exacta de buena definición:** r + l ≥ 0 en cada par adyacente.
  - Todo ciclo cerrado dentro de una fila es combinación de ciclos de largo 2.
  - Las aristas descendentes no forman ciclos.
- Algoritmo: `L[j] = min(In[j], L[j−1] + r[j−1])`, `R[j] = min(In[j], R[j+1] + l[j])`, `S[j] = min(L[j], R[j])`. Esto es Θ(N) y no necesita la poda.
- **Prueba a correr:** comparar contra Bellman-Ford en 2 000+ instancias aleatorias con pesos negativos y r + l ≥ 0.

### 4.3 Variantes de frontera

- Rectangular (sin poda), trapezoidal y pirámide invertida.
- Filas circulares (cilindro): dos vueltas por fila.
- Obstáculos o paredes (peso ∞).
- Múltiples fuentes, destinos fijos o bordes absorbentes.
- Fronteras con costo especial: la poda deja de valer si cambia el signo o la estructura de padres de las esquinas.

### 4.4 Entradas adversarias y de borde

- Serpiente real (camino ≈ 0,25 n², [V]).
- Pesos todos iguales, para estresar los empates.
- Pesos con rango enorme (1 a 10⁹), para estresar Dial.
- Pesos float con denormales, para estresar el redondeo.
- n = 1, 2, 3.

### 4.5 Prueba de fuerza bruta que falta

Escribí (≈ 40 líneas) un DFS que enumere **todos los caminos simples** en pirámides de n ≤ 6 y compare con la DP L/R. Con pesos arbitrarios, incluidos los negativos, debería coincidir [D]. Si falla, la hipótesis del ítem 10 de la sección 2 cae y hay que retirarla.

---

## 5. Ejes de investigación teórica requeridos

1. **Clasificación de capas tratables.** ¿Para qué clases H de grafo intra-capa se resuelve SSSP en O(N)? Candidatos:
   - Caminos: tu caso.
   - Árboles bidireccionales: dos pasadas con raíz móvil.
   - Ciclos: dos vueltas.
   - Treewidth acotado: posiblemente ya conocido (Chaudhuri–Zaroliagis [M]).
2. **Condición mínima de pesos.** Dar la caracterización exacta de la buena definición y probar que las aristas descendentes pueden ser arbitrarias [D].
3. **Camino simple con pesos negativos.** ¿Cuándo es polinomial o NP-duro según H? Esto sí es una pregunta abierta de investigación [D].
4. **Cotas inferiores.** Ω(N) es trivial. Lo no trivial es buscar cotas condicionales para variantes donde el salto lateral tiene un costo arbitrario f(|Δ|). Ahí el problema por fila se parece a la **convolución (min,+)** [M], para la que no se conoce algoritmo O(n^{2−ε}).
   - Si f es convexa o Monge, SMAWK da O(n) por fila [M].
5. **Espacio.** Cota inferior y superior para reconstruir el camino: Hirschberg, checkpointing, salida por corridas. Distinguir caja negra vs. salida streaming.
6. **Paralelismo.** La relajación por fila es un escaneo asociativo (min,+). Estudiar trabajo Θ(N) y profundidad O(n log n).
7. **Dinámico.** Actualizar el óptimo tras cambiar un vértice, o tras eliminar un seam. ¿Costo O(n) por actualización?
8. **Relación con el estado del arte planar.** Entender HKRS97, SSSP planar con pesos negativos (Fakcharoenphol–Rao, Mozes–Wulff-Nilsen [M]) y Duan et al. 2025, para ver qué sigue abierto.

---

## 6. Hoja de ruta por niveles de impacto

Hoy es 24-oct-2026. Los plazos son estimaciones mías. Las fechas de convocatoria son aproximadas y hay que confirmarlas en cada CFP.

### 6.0 Fase 0, obligatoria para cualquier nivel

- **Qué lograr:** manuscrito v2 corregido, código y pruebas públicas.
- **Pasos:**
  1. Semana 1: aplicar las correcciones 3.1–3.5 y reescribir el Resumen.
  2. Semana 1: borrar las afirmaciones falsas (75 %, orden de magnitud, aplicaciones).
  3. Semana 2: corregir la reconstrucción, agregar corridas y probar el caso float.
  4. Semana 2: correr la fuerza bruta de 4.5 y los tests de 4.2.
  5. Semana 3: benchmark en C++ con Dial y Dijkstra, sin paralelismo.
  6. Semana 3: regresión a·n^b y gráficos con IC.
  7. Semana 4: pasar a v2 y revisión por pares (un compañero que no haya leído la v1).
- **Dedicación:** 8–10 h por semana, unas 35–45 h en total.
- **Fecha límite:** **22-nov-2026**.

### 6.1 Impacto MÍNIMO (nota técnica y workshop local)

- **¿Posible?** Sí. Probabilidad ≈ 85 % con la Fase 0 hecha.
- **Qué hay que descubrir:** nada nuevo. Hay que consolidar y comprobar qué es conocido.
- **Pasos:**
  1. Mostrar la v2 a la cátedra (Buchwald y Genender). Pedir críticas en 2 semanas.
  2. Hacer la búsqueda bibliográfica sistemática (sección 1) y registrar los resultados.
  3. Armar una versión corta de 4–6 páginas (nota técnica) con Teorema, prueba, código y benchmark.
  4. Subir a Zenodo (DOI) y GitHub (licencia MIT, `CITATION.cff`, CI con tests).
  5. Postear en arXiv cs.DS (puede requerir endorsement de un autor ya establecido).
  6. Enviar a la primera convocatoria disponible de un workshop o jornada local (WICC, JAIIO, track estudiantil; fechas a confirmar). Estimado: ene–mar 2027.
  7. Agregar el ejercicio como módulo interactivo en tu proyecto Visual TDA.
- **Dedicación:** 15–20 h adicionales sobre la Fase 0.
- **Fechas:** cátedra **30-nov-2026**. Repositorio y preprint **15-dic-2026**. Envío ene–mar 2027.
- **Qué logra:** una publicación citable, un DOI, un repositorio, feedback real y material docente.

### 6.2 Impacto MEDIO (conferencia de algoritmos o computación aplicada)

- **¿Posible?** Sí, pero exige más que lo actual. Probabilidad ≈ 35–45 %.
- **Qué hay que descubrir o demostrar:**
  1. El **teorema general** de DAG de caminos o árboles bidireccionales con condición exacta de no 2-ciclos negativos [D].
  2. Reconstrucción en espacio O(n) con tiempo Θ(N) (Hirschberg o corridas) y su trade-off.
  3. Ingeniería: escaneo (min,+) paralelo, SIMD y GPU, con benchmark serio.
  4. Una **aplicación real bien formulada** con datos públicos (Viterbi con costo L1, seam carving correcto, o OCT con un dataset público, verificando licencia).
- **Pasos:**
  1. Dic-2026: demostrar el teorema general y validarlo con fuerza bruta.
  2. Ene–feb 2027: implementación en C++ o Rust (escaneo SIMD, multihilo).
  3. Mar–abr 2027: benchmark completo (sección 4.1) con IC.
  4. Abr–may 2027: aplicación con datos reales y comparación contra el método de referencia.
  5. Jun 2027: redactar en inglés (ver sección 8) y pasar revisión externa (profesor o colega).
- **Dedicación:** 8–12 h por semana durante 6,5 meses, unas 220–280 h.
- **Fecha límite de "listo con pruebas y mediciones":** **30-jun-2027**.
- **Venues candidatos** (CFP a confirmar): SEA, ALENEX, ESA (track aplicado), LATIN, SOSA.
- **Qué logra:** un paper de conferencia revisado por pares con resultado de ingeniería sólido.
- **Riesgo:** que un revisor encuentre trabajo previo que cubra el teorema general. Por eso la búsqueda bibliográfica va primero.

### 6.3 Impacto ALTO (revista de primer cuartil en algoritmos u optimización combinatoria)

- **¿Posible?** Solo si aparece un resultado teórico nuevo. Probabilidad ≈ 10–15 % en 15 meses.
- **Qué hay que descubrir:**
  - Un **mapa de complejidad para grafos estratificados** según la clase H de la capa: tiempo lineal vs. casi-lineal vs. NP-duro para camino simple con negativos [D].
  - Generalización del teorema a SCC más complejas, verificando que no esté en Chaudhuri–Zaroliagis u otros.
  - Una **cota inferior condicional** para el salto lateral arbitrario f(|Δ|), vinculada a (min,+)-convolución [M].
  - Un resultado **dinámico**: actualización por seam en O(n).
- **Pasos:**
  1. Ene–mar 2027: leer la literatura de SSSP planar, de treewidth y de estratificados. Armar una tabla de lo conocido.
  2. Abr–jun 2027: formular y atacar la clasificación de H (empezar con caminos, ciclos, árboles, grillas).
  3. Jul–sep 2027: pruebas formales y contraejemplos por fuerza bruta.
  4. Oct–dic 2027: extensiones dinámica y paralela.
  5. Ene–feb 2028: redactar el artículo completo con todas las pruebas.
  6. Mar 2028: revisión externa de un especialista (ver 8).
- **Dedicación:** 10–12 h por semana durante 15 meses, unas 700–900 h.
- **Fecha límite:** **31-mar-2028**. Envío en **abril 2028**.
- **Revistas candidatas** (verificar cuartil actual en SJR/JCR): Algorithmica, ACM J. Experimental Algorithmics, Networks, INFORMS J. Computing, Discrete Applied Mathematics, Theoretical Computer Science.
- **Qué logra:** un artículo con teorema nuevo, pruebas completas y experimentos reproducibles.
- **Riesgo alto:** sin un teorema genuinamente nuevo, esto se queda en nivel Medio.

### 6.4 Impacto nivel STOC / FOCS / SODA

- **¿Posible con este problema y este algoritmo?** **NO.** Probabilidad < 1 %. Motivos:
  1. La cota Θ(N) ya está implicada por HKRS97 y por la condensación. No hay cota que mejorar.
  2. Ω(N) es trivial y ya se alcanza: no hay brecha entre cotas.
  3. No resuelve ningún problema abierto reconocido.
  4. Esos venues exigen un avance técnico profundo, no una especialización de una técnica clásica.
- **Ruta posible (no es este problema):** usar lo aprendido como entrenamiento y atacar un problema abierto cercano, con un colaborador experto. Candidatos:
  - SSSP en digrafos planares con longitudes negativas: ¿es posible O(n)? La mejor cota que recuerdo es casi lineal, con factores log [M]. Verificar el estado actual.
  - SSSP dinámico en grafos planares.
  - Cotas inferiores finas para grafos estratificados bajo hipótesis tipo (min,+)-convolución o APSP [M].
- **Pasos:**
  1. 2027: completar el nivel Medio y el Alto. Leer HKRS97, Klein–Subramanian, Fakcharoenphol–Rao, Mozes–Wulff-Nilsen, Bernstein–Nanongkai–Wulff-Nilsen y Duan et al. 2025.
  2. 2027: conseguir un colaborador o director con publicaciones en algoritmos de grafos (por ejemplo, en el grupo de teoría de grafos del Departamento de Computación de la FCEN-UBA o en CONICET, vía DBLP).
  3. 2028: elegir una subpregunta abierta donde la estructura por filas sea una palanca real.
  4. 2028–2030: intentar el resultado.
- **Dedicación:** más de 2 000 h repartidas en 3–4 años.
- **Fechas orientativas** (confirmar): FOCS 2028 (envío ≈ abril 2028), SODA 2029 (≈ julio 2028), STOC 2029 (≈ noviembre 2028).
- **Probabilidad realista:** ≈ 3–5 % en 3 años con un colaborador fuerte. Sin colaborador, < 1 %.

### 6.5 Impacto "HISTÓRICO": ¿resolver ciclos negativos resuelve P = NP?

**No.** Tres razones:
1. **Caminata (walk) con ciclo negativo alcanzable:** el costo es −∞ y se detecta en O(N). En la pirámide, basta un par lateral con v(i,j) + v(i,j+1) < 0.
2. **Camino simple con pesos negativos:** es NP-duro en digrafos generales, pero en esta pirámide parece lineal (cada fila se visita en una corrida monótona, así que la DP L/R lo resuelve) [D]. Un problema en P no demuestra nada sobre P vs NP.
3. Para acercarse a P vs NP haría falta una clase de grafos que **codifique** instancias NP-duras. La pirámide no puede, por su estructura.

Corregí en el manuscrito la afirmación de NP-dureza: debe decir "en grafos generales".

---

## 7. Extensiones algorítmicas y multidimensionales

| Extensión | ¿Se mantiene Θ(N)? | Notas |
|---|---|---|
| Grilla rectangular m×n | Sí | Mismo código sin poda |
| Capas con árboles bidireccionales | Sí [D] | Dos pasadas con raíz móvil |
| Capas circulares (cilindro) | Sí [D] | Dos vueltas por capa |
| Pesos en aristas, asimétricos, descendentes negativos | Sí [D] | Condición: r + l ≥ 0 (sección 4.2) |
| Pesos de vértice negativos con pares ≥ 0 | Sí [D] | La poda del Teorema 1 deja de valer |
| Salto lateral de hasta k celdas | **Hay que revisar** | El Lema 1 puede dejar de valer. Probar por fuerza bruta antes de afirmar. |
| Costo lateral f(\|Δ\|) arbitrario | Probable no | Se parece a (min,+)-convolución [M]. Si f es convexa, SMAWK ⇒ O(n) por fila [M]. |
| **Pirámide 3D (capas 2D)** | **No** [D] | En una capa 2D los caminos no son monótonos (laberinto, serpiente). Los barridos necesarios crecen con el tamaño. Hay que usar Dial, Dijkstra o métodos de barrido rápido. La "línea futura" del manuscrito es ingenua. |
| Múltiples fuentes y destinos | Sí | Triviales |
| k caminos disjuntos | Posible | Flujo de costo mínimo en un DAG de SCC |
| Actualización dinámica (seam carving iterativo) | Abierto | Candidato a resultado propio |
| Paralelo y GPU | Sí | Escaneo (min,+): trabajo Θ(N), profundidad ≈ O(n log n) |
| Cache-oblivious o fuera de memoria | Sí | Solo hacen falta dos filas vivas para el valor |
| Reconstrucción en O(n) de espacio | Sí | Corridas más Hirschberg o checkpointing |

Para la fila 3D en particular, el contraejemplo en una capa 2D es una serpiente (corredores horizontales unidos por una celda en extremos alternos). Mi script `verify2.py` lo mide con barridos en 4 direcciones. **No llegué a correrlo.** Corrélo antes de citarlo.

---

## 8. Qué hacer con el PDF y a quién mandarlo

**¿Entre profesores o expandirlo?** Las dos cosas, en este orden:
1. Cátedra primero (2 semanas), con la v2 ya corregida.
2. Después preprint público (arXiv y Zenodo). Fija prioridad y recibe feedback. Es mejor no demorarlo mucho, pero **no lo publiques con las afirmaciones falsas de la sección 2**.

**Si lo pasás al inglés, a quién le puede interesar** (de más a menos probable):
1. **Algorithm engineering:** ALENEX, SEA, ESA (track aplicado), SOSA (simplicidad). Les interesa el benchmark serio y el código.
2. **Docencia de algoritmos:** SIGCSE, ITiCSE. Caso didáctico de "DAG de SCC más DP por filas".
3. **Programación competitiva:** autores de CSES, Codeforces e ICPC. Un problema nuevo con solución elegante.
4. **Visión y Viterbi/HMM:** quienes usan costo de transición L1 o transformadas de distancia (conexión con Felzenszwalb–Huttenlocher), solo si hay aplicación real.
5. **Imágenes médicas (OCT):** solo con datos públicos y comparación contra Chiu et al. Antes no.
6. **Expertos en grafos planares** (autores de HKRS97, Mozes y Wulff-Nilsen): un email breve y preciso, una vez hecha la búsqueda bibliográfica: "¿es conocido este teorema general sobre DAG de caminos bidireccionales?". No los contactes con afirmaciones de novedad.

**Qué NO hacer:**
- No hables de "avance revolucionario", "primer algoritmo" ni de P vs NP.
- No mandes el PDF actual a nadie fuera de la cátedra.
- No cites OCT, finanzas ni juegos sin modelo y datos.
- No uses la poda ni el 75 % como argumentos de venta.

---

## 9. Cronograma resumido y próximos pasos

| Hito | Fecha | Dedicación |
|---|---|---|
| Fase 0: v2, pruebas y benchmark | 22-nov-2026 | 35–45 h |
| Cátedra: feedback | 30-nov-2026 | 5 h |
| Zenodo, GitHub y arXiv | 15-dic-2026 | 15–20 h |
| Envío a workshop o jornada local | ene–mar 2027 | 5 h |
| Nivel Medio: teorema general, C++, aplicación real | 30-jun-2027 | 220–280 h |
| Envío a conferencia especializada | jul–sep 2027 | 20 h |
| Nivel Alto: mapa de complejidad y artículo | 31-mar-2028 | 700–900 h |
| Envío a revista | abr-2028 | 20 h |
| Ruta STOC/FOCS/SODA | 2028–2030 | > 2 000 h |

**Esta semana:**
1. Correr la fuerza bruta de 4.5 (camino simple con negativos) y el test de aristas asimétricas de 4.2.
2. Corregir la reconstrucción para floats.
3. Reescribir el Resumen sin los claims 3, 5 y 6 de la sección 2.
4. Armar el benchmark en C++ con Dial y Dijkstra.
5. Empezar la búsqueda bibliográfica sistemática con las cadenas de la sección 1.

**Resumen de probabilidades (subjetivas):** Mínimo ≈ 85 %. Medio ≈ 35–45 %. Alto ≈ 10–15 %. STOC/FOCS/SODA con este problema < 1 %. P = NP por esta vía: 0.