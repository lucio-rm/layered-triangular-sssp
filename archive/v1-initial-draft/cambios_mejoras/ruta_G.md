# Hoja de ruta de investigación: del algoritmo actual a una contribución científica sólida

**Versión:** 1.0\
**Fecha:** 17 de octubre de 2026\
**Objeto:** plan de corrección, validación, investigación bibliográfica
y desarrollo de impacto para el algoritmo de caminos mínimos en una
estructura triangular/piramidal con pesos positivos por vértice.

> **Advertencia central:** este documento es una hoja de ruta, no una
> certificación de originalidad. Un algoritmo puede ser correcto y útil
> sin ser novedoso; puede ser novedoso sin tener impacto amplio; y
> ningún plan puede garantizar una publicación en STOC ni un avance
> científico importante. El objetivo es maximizar las probabilidades
> mediante evidencia, rigor, comparación justa y revisión experta.

------------------------------------------------------------------------

## 0. Diagnóstico ejecutivo

### Lo que sabemos hasta ahora

A partir de la revisión preliminar del PDF y de pruebas independientes
de una traducción del algoritmo:

-   La idea parece abordar un problema de caminos mínimos sobre una
    estructura triangular organizada por filas, con pesos positivos en
    los vértices, movimientos horizontales dentro de una fila y
    movimientos entre filas.
-   La recurrencia de costos parece matemáticamente plausible para esa
    estructura.
-   Una traducción independiente del algoritmo superó pruebas aleatorias
    preliminares contra un método de referencia en instancias pequeñas y
    medianas, incluyendo comprobaciones de reconstrucción del camino.
    Esto es evidencia útil, pero **no equivale a una demostración formal
    ni a una auditoría completa del código original**.
-   El costo temporal puede ser lineal en el número de vértices si cada
    vértice se procesa un número constante de veces.
-   La tabla triangular de costos ocupa espacio lineal en el número de
    vértices, que es cuadrático en el número de filas.
-   La reducción de memoria anunciada solo es válida con respecto a una
    representación de referencia concreta; no debe presentarse como
    ventaja universal.
-   Las aplicaciones en imágenes médicas, vídeo, finanzas o teoría de
    juegos no están demostradas solo por mencionar analogías. Necesitan
    una reducción formal, una implementación y/o evidencia empírica
    apropiada.
-   Existe literatura cercana sobre caminos mínimos en retículas
    triangulares ponderadas y sobre programación dinámica para problemas
    de caminos en estructuras de rejilla. Una búsqueda preliminar no
    encontró una publicación idéntica al algoritmo descrito, pero **no
    encontrarla en una búsqueda inicial no prueba que sea original**.

### La pregunta científica principal

No preguntes solamente «¿mi algoritmo funciona?». Hay que responder, por
separado:

1.  **Corrección:** ¿calcula siempre un camino óptimo bajo las hipótesis
    declaradas?
2.  **Novedad:** ¿qué resultado exacto no estaba ya demostrado?
3.  **Ventaja:** ¿en qué modelo supera a los métodos conocidos y por
    cuánto?
4.  **Alcance:** ¿qué clase de grafos, pesos o consultas cubre?
5.  **Importancia:** ¿resuelve un cuello de botella relevante o abre una
    técnica nueva?
6.  **Reproducibilidad:** ¿otra persona puede verificar cada afirmación
    sin confiar en el autor?
7.  **Impacto:** ¿quién necesita el resultado, qué puede construir con
    él y qué cambia gracias a él?

Una respuesta positiva a la primera pregunta no implica respuestas
positivas a las otras seis.

------------------------------------------------------------------------

# PARTE I. Correcciones obligatorias al artículo actual

## 1. Definir el problema sin ambigüedades

Reescribe la sección de definición del problema antes de tocar la prosa.

### 1.1 Definición formal del grafo

Incluye explícitamente:

-   El conjunto de vértices (V).
-   El conjunto de aristas (E).
-   Cómo se identifican los vértices: por fila y posición, por ejemplo
    ((r,j)).
-   Qué vértices existen en cada fila.
-   Qué aristas horizontales existen.
-   Qué aristas conectan filas distintas.
-   Si las aristas son dirigidas o no dirigidas.
-   Si el costo pertenece a los vértices o a las aristas.
-   Qué significa exactamente el peso de un camino.
-   Cuáles son el origen y el destino.
-   Si se busca solo el costo mínimo, un camino concreto, todos los
    caminos óptimos o el número de caminos óptimos.
-   Qué ocurre con empates.
-   Qué ocurre con instancias de tamaño mínimo.
-   Qué restricciones se imponen a los pesos.

No dejes que una figura sea la única especificación del grafo. La
definición debe permitir que una persona reconstruya el grafo sin ver el
dibujo.

### 1.2 Convención de costo

Si el peso se asigna a cada vértice, declara si el costo del camino
incluye:

-   el peso del vértice inicial;
-   el peso del vértice final;
-   cada vértice una sola vez;
-   o alguna convención diferente.

Incluye un ejemplo numérico pequeño y calcula su costo paso a paso. Usa
la misma convención en la definición, la recurrencia, el pseudocódigo,
el código, los experimentos y las conclusiones.

### 1.3 Hipótesis de pesos

Separa estos casos:

1.  Pesos enteros estrictamente positivos.
2.  Pesos reales estrictamente positivos.
3.  Pesos no negativos, incluidos ceros.
4.  Pesos negativos.
5.  Pesos que pueden cambiar durante la consulta.
6.  Pesos aleatorios o provenientes de una distribución.

No afirmes que un resultado vale para todos los reales si la
implementación depende de enteros o de comparaciones exactas de coma
flotante. Si la demostración requiere positividad estricta, no extiendas
la conclusión a pesos cero o negativos sin demostrarlo.

### 1.4 Objetivo exacto

Especifica si el algoritmo resuelve:

-   un único origen y destino;
-   un origen fijo y todos los destinos;
-   todos los pares de vértices;
-   múltiples consultas sobre una misma estructura;
-   un grafo que cambia con el tiempo.

La complejidad y la utilidad práctica pueden cambiar radicalmente según
el objetivo.

## 2. Corregir la demostración de corrección

La demostración debe ser verificable línea por línea. Evita frases como
«es evidente» o «por construcción» cuando ahí está la parte difícil.

### 2.1 Estructura sugerida de la prueba

1.  **Lema de estructura del camino óptimo.** Demuestra que, con las
    hipótesis exactas, existe un camino óptimo con la forma que el
    algoritmo presupone.
2.  **Lema de barrido de izquierda a derecha.** Demuestra qué costos
    quedan correctos después del primer barrido.
3.  **Lema de barrido de derecha a izquierda.** Demuestra qué casos
    adicionales corrige el segundo barrido.
4.  **Lema de transición entre filas.** Demuestra que los candidatos
    heredados desde la fila anterior representan todas las posibilidades
    relevantes.
5.  **Invariante del algoritmo.** Define qué significa que una entrada
    de la tabla sea correcta en cada etapa.
6.  **Teorema de optimalidad.** Concluye que el valor final para el
    destino es exactamente el óptimo.
7.  **Teorema de reconstrucción.** Demuestra que la secuencia
    reconstruida es un camino válido y tiene el costo calculado.
8.  **Análisis de terminación.** Demuestra que los bucles terminan y que
    la reconstrucción no puede entrar en un ciclo.

No es necesario que la prueba use exactamente estos nombres, pero sí
debe cubrir cada obligación lógica.

### 2.2 Justificar la eliminación de retrocesos

La positividad puede permitir descartar ciclos o retrocesos en ciertos
argumentos, pero hay que demostrarlo para el grafo definido. No basta
con decir que «un camino óptimo nunca vuelve atrás».

Debes responder:

-   ¿Qué significa volver atrás en la geometría exacta del grafo?
-   ¿Qué vértice o arista se repetiría?
-   ¿Por qué el costo aumentaría estrictamente?
-   ¿El argumento depende de pesos estrictamente positivos?
-   ¿Sigue siendo válido si los pesos son cero?
-   ¿El camino puede cambiar de fila y después volver a una fila
    anterior?
-   ¿La demostración excluye todos los ciclos o solo una clase
    particular?

### 2.3 Reconstrucción del camino

La reconstrucción merece su propio análisis. Verifica:

-   que cada paso conecta dos vértices adyacentes;
-   que no se omite el costo de ningún vértice;
-   que no se agrega dos veces un costo por error;
-   que los empates se resuelven de forma definida;
-   que el algoritmo termina;
-   que el camino reconstruido alcanza el destino solicitado;
-   que el costo del camino coincide con el valor óptimo almacenado.

Si se reconstruye buscando predecesores mediante igualdad exacta entre
sumas, explica el riesgo numérico. Para pesos de coma flotante, no uses
una igualdad exacta sin una estrategia numérica justificada. Opciones
posibles, según el modelo matemático, incluyen guardar predecesores
durante la relajación, usar aritmética exacta o definir tolerancias con
análisis de error. No elijas una tolerancia arbitraria y la presentes
como prueba de corrección.

### 2.4 Casos límite que la prueba y el código deben cubrir

-   La instancia más pequeña permitida.
-   Una sola fila.
-   Todos los pesos iguales.
-   Un peso mínimo rodeado de pesos grandes.
-   Múltiples caminos óptimos.
-   Un óptimo que cambia de dirección dentro de una fila.
-   Un óptimo que utiliza el borde izquierdo.
-   Un óptimo que utiliza el borde derecho.
-   El origen o destino en una posición límite.
-   Pesos muy grandes.
-   Pesos de coma flotante, si se declaran admitidos.
-   Valores cero o negativos, si se pretende admitirlos.
-   Entradas inválidas y dimensiones inconsistentes.

No todos estos casos tienen que admitirse; sí debes definirlos y probar
el comportamiento correspondiente.

## 3. Corregir el análisis de complejidad

Define (n) como el número de filas y (N) como el número total de
vértices. Si la fila (r) contiene (r) vértices, entonces:

\[ N = `\frac{n(n+1)}{2}`{=tex} = `\Theta`{=tex}(n\^2). \]

Si cada vértice se procesa un número constante de veces:

-   tiempo: (`\Theta`{=tex}(N)), equivalente a (`\Theta`{=tex}(n\^2));
-   memoria de la tabla triangular de costos: (`\Theta`{=tex}(N)),
    equivalente a (`\Theta`{=tex}(n\^2));
-   memoria adicional: debe analizarse por separado;
-   reconstrucción: debe analizarse por separado y no suponerse
    constante.

### Debes corregir o demostrar

-   Que cada barrido visita exactamente qué celdas.
-   Que ninguna operación interna oculta un costo superior a constante.
-   Que la reconstrucción no vuelve a escanear repetidamente regiones
    grandes.
-   Si se almacena un predecesor por vértice, cuánto espacio adicional
    consume.
-   Si se guarda una tabla triangular completa o solo dos filas.
-   Si el código utiliza estructuras que tienen sobrecostos relevantes.
-   Si el análisis es del algoritmo abstracto o de una implementación
    concreta.

### No confundas estos parámetros

-   (n): número de filas.
-   (N): número de vértices.
-   (E): número de aristas.
-   Tamaño de entrada en bits.
-   Número de consultas.
-   Tamaño máximo de los pesos.

Una complejidad (`\Theta`{=tex}(n\^2)) no es lo mismo que
(`\Theta`{=tex}(N\^2)). La distinción importa porque
(N=`\Theta`{=tex}(n\^2)).

## 4. Corregir la afirmación de ahorro de memoria

La afirmación de una reducción cercana al 75 % debe ir acompañada de una
comparación concreta.

Incluye:

1.  Qué estructuras se comparan.
2.  Cuántas celdas almacena cada estructura.
3.  Si se cuentan valores, referencias, objetos o bytes reales.
4.  Si ambas implementaciones almacenan la misma información.
5.  Si ambas reconstruyen el camino.
6.  Si una implementación usa una matriz cuadrada y la otra una tabla
    triangular.
7.  Si el lenguaje y la representación física son iguales.
8.  Qué pasa cuando se compara contra una implementación de Dijkstra con
    cola de prioridad y listas de adyacencia.
9.  Qué pasa cuando se compara contra otra solución especializada para
    la misma estructura.

Formula la conclusión de manera limitada, por ejemplo: «En esta
representación y frente a esta implementación de referencia, el
almacenamiento de la tabla se reduce en X». No digas «consume 75 % menos
memoria» como propiedad universal si solo se ha medido una
representación específica.

Mide bytes reales con una herramienta adecuada, además de contar celdas.
Reporta memoria máxima residente cuando sea pertinente, repeticiones y
versión del entorno.

## 5. Corregir la comparación con Dijkstra

Dijkstra es un punto de referencia razonable para grafos con pesos no
negativos, pero no basta con compararse únicamente con un algoritmo
genérico si tu algoritmo explota la geometría especial del problema.

Compara, como mínimo:

-   tu algoritmo;
-   Dijkstra con cola binaria de prioridad y listas de adyacencia;
-   una implementación de referencia simple y correcta para grafos
    pequeños;
-   un algoritmo de programación dinámica especializado, si existe para
    la misma estructura;
-   un método de camino mínimo en DAG si la estructura puede orientarse
    como un grafo acíclico sin cambiar el problema;
-   variantes de memoria reducida, cuando la salida requerida lo
    permita.

Antes de comparar, verifica que todos resuelven exactamente el mismo
problema: misma definición de costo, mismos vértices permitidos, mismas
aristas, mismo origen y destino, misma necesidad de reconstrucción y
mismos tipos de pesos.

### Reglas de comparación justa

-   Mismo hardware.
-   Mismo lenguaje o explicación clara de por qué no.
-   Mismas entradas.
-   Mismo generador de instancias.
-   Mismas condiciones de compilación y optimización.
-   Sin ejecutar tareas pesadas simultáneamente durante la medición.
-   Separar tiempo de inicialización, lectura de entrada, cálculo y
    reconstrucción.
-   Informar mediana y dispersión, no solo el mejor tiempo.
-   Realizar suficientes repeticiones y justificar el número.
-   No elegir únicamente tamaños o distribuciones que favorezcan al
    algoritmo propio.
-   Publicar el código de cada implementación.
-   Publicar datos crudos, no solo gráficos.
-   Explicar las limitaciones de las conclusiones.

Si el algoritmo propuesto es lineal y Dijkstra es (O(E`\log `{=tex}V)),
explica que la ventaja teórica proviene de explotar la estructura
particular. No lo presentes como una mejora de Dijkstra para grafos
generales.

## 6. Corregir los experimentos

### 6.1 Diseño experimental

Define antes de medir:

-   la pregunta experimental;
-   la hipótesis;
-   las variables independientes;
-   las métricas;
-   las distribuciones de pesos;
-   los tamaños;
-   el número de repeticiones;
-   las condiciones de ejecución;
-   el criterio para excluir mediciones inválidas;
-   los gráficos que se presentarán.

No inventes una historia después de ver los resultados. Si los
experimentos son exploratorios, decláralos como tales.

### 6.2 Semillas aleatorias

Las semillas fijas son buenas para reproducibilidad, pero no significan
que se hayan probado suficientes instancias. Usa un conjunto de semillas
documentado, conserva las entradas exactas y evita medir repetidamente
una sola instancia como si fueran instancias independientes.

### 6.3 Paralelismo y contención

No ejecutes los algoritmos medidos en paralelo si compiten por CPU,
caché o memoria, salvo que estés estudiando explícitamente ese
escenario. La ejecución paralela puede distorsionar los tiempos. Ejecuta
los ensayos de forma controlada y alterna el orden de los algoritmos
para reducir sesgos sistemáticos.

### 6.4 Estadística

Para cada tamaño y condición, reporta:

-   número de instancias;
-   número de repeticiones por instancia;
-   mediana;
-   rango intercuartílico o una medida de dispersión justificada;
-   percentiles relevantes;
-   intervalos de confianza cuando corresponda;
-   tiempo de pared;
-   consumo de memoria;
-   hardware, sistema operativo, compilador/intérprete y versiones.

No declares una mejora general basándote en diferencias pequeñas sin
incertidumbre ni en un único tamaño.

### 6.5 Escalabilidad

Usa tamaños suficientemente amplios para distinguir tendencias
asintóticas de constantes de implementación. Grafica tanto:

-   tiempo contra (N);
-   tiempo normalizado por (N);
-   memoria contra (N).

Si el algoritmo es lineal en (N), el tiempo dividido por (N) debería
estabilizarse aproximadamente en un régimen donde el costo fijo deja de
dominar, aunque la caché y la asignación de memoria pueden afectar esa
tendencia.

### 6.6 Pruebas de corrección computacional

Para instancias pequeñas:

-   genera muchas instancias aleatorias;
-   calcula el resultado con el algoritmo propio;
-   calcula el resultado con un algoritmo de referencia independiente;
-   compara los costos;
-   verifica el camino reconstruido;
-   guarda automáticamente cualquier contraejemplo.

Incluye pruebas adversariales, no solo aleatorias. El algoritmo de
referencia debe ser independiente en su lógica; dos implementaciones que
comparten el mismo error no se validan entre sí.

## 7. Corregir las aplicaciones propuestas

No presentes como resultados demostrados las aplicaciones que solo son
posibilidades.

### Visión por computadora y seam carving

La programación dinámica se utiliza para encontrar costuras de energía
mínima en imágenes. Sin embargo, el modelo habitual de seam carving
impone una trayectoria que avanza por filas o columnas con transiciones
locales específicas. Eso no demuestra que el grafo piramidal de tu
artículo modele el mismo problema.

Para afirmar una conexión, debes:

1.  Definir qué representa cada vértice.
2.  Definir qué representa cada peso.
3.  Demostrar que las trayectorias admisibles coinciden.
4.  Mostrar cómo una instancia real se transforma en tu grafo.
5.  Demostrar que la transformación preserva el óptimo.
6.  Comparar contra el método estándar.
7.  Medir calidad de salida y rendimiento en imágenes reales.
8.  Informar cuándo el modelo no es aplicable.

Hasta entonces, usa «posible dirección de trabajo» y no «aplicación
validada».

### Imágenes médicas

No afirmes mejoras en reconstrucción médica, diagnóstico u oftalmología
sin una tarea definida, datos autorizados, evaluación técnica y revisión
de especialistas. Un algoritmo de caminos mínimos no se convierte
automáticamente en un método de diagnóstico.

Para avanzar: define una tarea de segmentación o reconstrucción
concreta, identifica un conjunto de datos público apropiado, establece
métricas clínicas/técnicas y compara con métodos usados en esa tarea. No
hagas afirmaciones médicas a partir de ejemplos sintéticos.

### Finanzas y teoría de juegos

Un grafo ponderado no basta para establecer una aplicación financiera o
de teoría de juegos. Debe haber una formulación del problema, una
correspondencia entre variables y vértices/aristas, hipótesis realistas
y una evaluación frente a métodos existentes.

Si no puedes mostrar esa correspondencia, elimina estas aplicaciones de
la sección de resultados. Puedes incluirlas brevemente en trabajo
futuro, sin prometer impacto.

### Regla general

Cada aplicación debe tener uno de estos estados claramente indicado:

-   **Demostrada teóricamente.**
-   **Implementada y evaluada.**
-   **Explorada en una prueba de concepto.**
-   **Solo propuesta como trabajo futuro.**

No mezcles estos estados.

## 8. Corregir la bibliografía y el posicionamiento

-   Verifica que cada referencia exista y que título, autores, año,
    revista/conferencia y DOI/URL sean correctos.
-   Añade referencias primarias, no solo libros de texto o material
    docente.
-   Incluye trabajos que sean técnicamente cercanos aunque usen nombres
    distintos.
-   Explica qué problema resuelve cada trabajo citado y cómo difiere del
    tuyo.
-   No cites una fuente porque menciona «caminos mínimos» de manera
    general.
-   Busca artículos que estudien grafos triangulares, grafos por capas,
    grafos de rejilla, pesos en vértices, programación dinámica por
    barridos, grafos acíclicos, caminos monótonos y reconstrucción de
    caminos.
-   Busca tesis y preprints además de artículos publicados.
-   Registra fecha y términos de búsqueda.
-   Comprueba referencias cruzadas: trabajos citados por los artículos
    relevantes y trabajos posteriores que los citan.
-   Distingue entre «no encontré un algoritmo idéntico» y «demostré que
    el algoritmo es nuevo». La segunda afirmación exige una revisión
    mucho más profunda.

Añade una tabla de posicionamiento con columnas como:

  ------------------------------------------------------------------------------------
  Trabajo    Modelo de  Pesos      Consulta   Complejidad   Reconstruye   Diferencia
             grafo                                          camino        respecto de
                                                                          este trabajo
  ---------- ---------- ---------- ---------- ------------- ------------- ------------

  ------------------------------------------------------------------------------------

No rellenes celdas por intuición: verifica cada dato en la fuente
correspondiente.

------------------------------------------------------------------------

# PARTE II. Lo que falta hacer, en orden de prioridad

## Fase 0. Congelar y documentar la versión actual

Antes de editar:

-   Guarda una copia inmutable del PDF actual.
-   Guarda el código exacto que generó los resultados.
-   Anota el hash o identificador de la versión.
-   Conserva los datos y gráficos originales.
-   Crea un registro de cambios.
-   No reemplaces resultados antiguos sin poder reconstruir de dónde
    salieron.

Entrega de esta fase: una versión reproducible del estado actual, aunque
todavía tenga defectos.

## Fase 1. Crear una especificación formal independiente del código

Escribe una nota de 2 a 5 páginas que contenga:

1.  Definición formal del grafo.
2.  Definición de los pesos.
3.  Definición del costo de un camino.
4.  Entrada y salida del algoritmo.
5.  Hipótesis.
6.  Pseudocódigo.
7.  Teorema que se quiere demostrar.
8.  Complejidad que se afirma.
9.  Casos que no están cubiertos.

Pide a otra persona que implemente el algoritmo a partir de esta nota
sin mirar tu código. Si no puede hacerlo sin preguntarte detalles, la
especificación no es suficientemente precisa.

## Fase 2. Auditar la prueba

-   Revisa cada afirmación de la demostración.
-   Convierte intuiciones en lemas.
-   Identifica hipótesis usadas en cada paso.
-   Comprueba que el pseudocódigo coincide con la prueba.
-   Comprueba que la prueba coincide con el código.
-   Pide una revisión adversarial a alguien que conozca algoritmos y
    grafos.
-   Registra objeciones y cómo se resolvieron.

Entrega: prueba corregida y una lista de hipótesis explícitas.

## Fase 3. Construir un paquete de validación

Estructura sugerida:

``` text
research-package/
├── README.md
├── problem/
│   ├── formal-definition.md
│   └── examples.md
├── src/
│   ├── proposed_algorithm.*
│   ├── dijkstra_reference.*
│   └── simple_oracle.*
├── tests/
│   ├── unit-tests.*
│   ├── adversarial-tests.*
│   └── randomized-tests.*
├── experiments/
│   ├── generator.*
│   ├── run-benchmarks.*
│   ├── raw-data/
│   └── analysis.*
├── figures/
├── environment/
│   └── versions.txt
└── LICENSE
```

Adapta las extensiones al lenguaje utilizado. No añadas archivos vacíos
solo para imitar la estructura.

El README debe indicar cómo instalar, ejecutar pruebas, regenerar datos
y producir las figuras. Un investigador externo no debería necesitar una
explicación privada del autor.

## Fase 4. Reproducir y ampliar los experimentos

-   Reejecuta todas las mediciones desde cero.
-   Usa scripts automatizados.
-   Publica los datos crudos.
-   Separa los tiempos de cálculo y reconstrucción.
-   Mide memoria real.
-   Incluye métodos de referencia fuertes.
-   Añade tamaños grandes.
-   Añade casos límite.
-   Añade intervalos de incertidumbre cuando corresponda.
-   Repite en un segundo entorno si el resultado depende del hardware.
-   Publica cualquier resultado negativo relevante.

## Fase 5. Revisar la literatura de manera sistemática

Crea un archivo `literature-review.md` y una hoja de cálculo con:

-   consulta usada;
-   base de datos o buscador;
-   fecha de búsqueda;
-   título;
-   autores;
-   año;
-   DOI/URL;
-   modelo exacto;
-   resultado principal;
-   complejidad;
-   relación con el algoritmo;
-   qué diferencia real queda por investigar.

No leas solo los artículos que parecen confirmar la novedad. Busca
también los que puedan refutarla.

## Fase 6. Obtener evaluación externa antes de enviar a una conferencia

Busca al menos:

1.  Una persona con experiencia en diseño y análisis de algoritmos.
2.  Una persona con experiencia en teoría de grafos o optimización
    combinatoria.
3.  Si sostienes aplicaciones, una persona del área aplicada
    correspondiente.

Pide una evaluación acotada y concreta:

-   ¿La prueba es correcta?
-   ¿Qué trabajos anteriores podrían anticipar el resultado?
-   ¿Cuál es la contribución novedosa en una frase?
-   ¿Qué comparación falta?
-   ¿Qué afirmación parece excesiva?
-   ¿Qué experimento podría refutar la hipótesis central?

Una respuesta cortés no equivale a validación. Las objeciones técnicas
son más valiosas que el elogio general.

------------------------------------------------------------------------

# PARTE III. Qué investigar en la literatura

## 9. Líneas bibliográficas prioritarias

Investiga estas líneas en el siguiente orden.

### A. Caminos mínimos en grafos estructurados

Palabras clave:

-   shortest paths in structured graphs;
-   shortest paths in triangular grids;
-   shortest paths in layered graphs;
-   shortest paths in grid graphs;
-   shortest paths with vertex weights;
-   monotone paths in weighted grids;
-   shortest path in triangular lattice;
-   shortest paths in planar graphs;
-   shortest paths in acyclic graphs;
-   dynamic programming shortest path.

Pregunta de investigación: ¿la geometría triangular/piramidal permite
una propiedad estructural que reduzca la complejidad frente a algoritmos
generales?

### B. Programación dinámica por barridos

Palabras clave:

-   row-wise dynamic programming;
-   left-to-right and right-to-left sweeps;
-   two-pass dynamic programming;
-   distance transform;
-   dynamic programming on grids;
-   separable distance transforms;
-   monotone path dynamic programming.

Pregunta: ¿el doble barrido ya es una técnica conocida en una
formulación equivalente? ¿Qué parte de la prueba o de la estructura
sería nueva?

### C. Grafos con pesos en vértices

Palabras clave:

-   vertex-weighted shortest path;
-   node-weighted graph shortest path;
-   vertex costs versus edge costs;
-   reduction from vertex-weighted to edge-weighted shortest paths.

Pregunta: ¿tu modelo puede transformarse de manera estándar en un
problema conocido? Si sí, esa transformación no invalida automáticamente
la contribución, pero puede revelar algoritmos y pruebas existentes.

### D. Grafos acíclicos y orden topológico

Palabras clave:

-   shortest paths in DAGs;
-   topological order shortest path;
-   dynamic programming on DAGs;
-   directed acyclic grid graph.

Pregunta: ¿el problema puede representarse como un DAG que preserve
exactamente todos los caminos válidos y sus costos? Si es posible,
compara con la solución lineal por orden topológico. Si no, explica qué
propiedad impide esa transformación.

### E. Distancias y transformadas en imágenes

Palabras clave:

-   distance transforms on grids;
-   chamfer distance;
-   weighted distance transform;
-   shortest path image segmentation;
-   seam carving dynamic programming;
-   shortest paths in triangular tessellations.

Pregunta: ¿hay una aplicación que requiera exactamente tu topología, o
la conexión con imágenes es solo una analogía?

### F. Algoritmos sensibles a la estructura

Palabras clave:

-   graph classes linear-time shortest paths;
-   parameterized shortest path algorithms;
-   implicit graph algorithms;
-   compact graph representations;
-   space-efficient shortest paths;
-   output-sensitive shortest path algorithms.

Pregunta: ¿la mejora se debe a una clase de grafos, a una representación
implícita, a menos memoria, a una salida particular o a un nuevo
principio algorítmico?

## 10. Fuentes iniciales verificadas para orientar la búsqueda

Estas fuentes son puntos de partida, no una revisión exhaustiva:

1.  **STOC 2027, sitio oficial y convocatoria.** Describe el alcance de
    la conferencia y sus expectativas de contribuciones originales de
    teoría de la computación.\
    https://acm-stoc.org/stoc2027/

2.  **STOC 2026, convocatoria oficial.** Explica que la presentación
    debe exponer claramente su importancia respecto del trabajo previo y
    sus ideas técnicas; sirve como referencia de estándares, no como
    garantía de aceptación futura.\
    https://acm-stoc.org/stoc2026/STOC-2026-CFP.html

3.  **Nagy y Khassawneh, "On the Number of Shortest Weighted Paths in a
    Triangular Grid" (2020).** Trata caminos ponderados en una retícula
    triangular, pero su foco es contar caminos mínimos, no
    necesariamente el mismo modelo ni el mismo algoritmo. Es relevante
    para descubrir bibliografía relacionada.\
    https://doi.org/10.3390/math8010118

4.  **Bose, Esteban, Orden y Silveira, "On approximating shortest paths
    in weighted triangular tessellations" (2023).** Estudia
    aproximaciones de caminos en teselaciones triangulares ponderadas.
    Es una línea relacionada, aunque el problema no debe asumirse
    idéntico.\
    https://doi.org/10.1016/j.artint.2023.103898

5.  **Princeton, material docente de Seam Carving.** Explica el uso de
    programación dinámica para encontrar costuras de energía mínima y
    ayuda a distinguir ese modelo de otros grafos triangulares.\
    https://www.cs.princeton.edu/courses/archive/spring19/cos226/assignments/seam/index.html

6.  **ACM, información sobre evaluación de artefactos y
    reproducibilidad.** Explica criterios como documentación,
    consistencia, integridad y posibilidad de ejecutar y verificar los
    artefactos.\
    https://www.acm.org/publications/policies/artifact-review-and-badging-current

### Cómo ampliar la búsqueda

Para cada artículo relevante:

-   lee el resumen y la definición del problema;
-   localiza el teorema principal;
-   revisa la sección de trabajos relacionados;
-   revisa las referencias que más se parecen al modelo;
-   busca trabajos posteriores que lo citen;
-   busca sinónimos de «piramidal», «triangular» y «por filas»;
-   busca tesis y preprints;
-   registra qué afirmaciones de tu artículo podría anticipar ese
    trabajo.

No uses un chatbot como sustituto de la búsqueda bibliográfica primaria.
Puede ayudarte a generar términos, resumir artículos y comparar
definiciones, pero cada referencia y cada afirmación deben verificarse
en el texto original.

------------------------------------------------------------------------

# PARTE IV. Cómo formular una contribución científica real

## 11. No confundas implementación con contribución

Estas afirmaciones tienen fuerzas científicas distintas:

-   «Implementé un algoritmo que parece funcionar».
-   «Demostré que el algoritmo es correcto».
-   «Demostré que resuelve una clase de instancias en tiempo lineal».
-   «Demostré que ninguna solución conocida cubre esta clase bajo estas
    condiciones».
-   «Demostré una mejora frente al mejor método conocido bajo un modelo
    de costo definido».
-   «Descubrí una técnica que se extiende a varias clases importantes de
    problemas».
-   «Resolví un problema abierto o cambié una barrera teórica conocida».

Tu trabajo debe decir con precisión cuál de estas afirmaciones puede
sostener.

## 12. Escribe una declaración de contribuciones

Cuando termines la revisión, redacta un párrafo con esta estructura:

> Estudiamos \[problema formal\]. Bajo las hipótesis \[A, B, C\],
> demostramos \[teorema exacto\]. Nuestro algoritmo utiliza \[tiempo\] y
> \[espacio\], y produce \[salida\]. En comparación con \[los métodos
> relevantes\], la contribución es \[diferencia concreta\]. La evidencia
> consiste en \[prueba formal, experimentos reproducibles o ambas\]. Las
> limitaciones conocidas son \[limitaciones\].

Si no puedes completar una parte con precisión, todavía falta
investigación.

## 13. Qué podría convertirlo en una contribución más fuerte

No persigas complejidad artificial. Investiga, en este orden, las
posibilidades que tengan fundamento:

1.  **Generalización estructural:** identificar la propiedad exacta que
    permite el algoritmo y extenderla a una clase mayor de grafos.
2.  **Caracterización necesaria y suficiente:** describir qué grafos
    admiten el método y por qué.
3.  **Mejora de complejidad demostrada:** probar una cota mejor que la
    de los algoritmos relevantes, bajo el mismo modelo.
4.  **Memoria reducida:** obtener una cota real menor sin perder la
    salida requerida.
5.  **Múltiples consultas:** acelerar consultas repetidas después de un
    preprocesamiento.
6.  **Pesos dinámicos:** estudiar actualizaciones sin recalcular todo,
    si la aplicación lo necesita.
7.  **Versión paralela:** demostrar y medir aceleración paralela si la
    estructura lo permite.
8.  **Algoritmo robusto para otra clase de pesos:** por ejemplo, ceros o
    determinadas restricciones, solo si existe una razón técnica.
9.  **Caracterización de empates o número de caminos óptimos:** una
    pregunta distinta, que puede tener valor propio.
10. **Aplicación concreta:** demostrar que el modelo representa un
    problema real y que la solución mejora una métrica relevante.

Estas son direcciones para investigar, no promesas de novedad. Algunas
pueden estar ya resueltas en la literatura.

## 14. Búsqueda de una pregunta que importe

Para cada dirección potencial, completa esta ficha:

-   **Problema:** ¿qué pregunta exacta se intenta resolver?
-   **Estado del arte:** ¿qué se sabe?
-   **Hueco:** ¿qué no se sabe y qué evidencia muestra que falta?
-   **Hipótesis:** ¿qué afirmas que podría ser cierto?
-   **Resultado esperado:** ¿qué teorema o evaluación concreta
    demostraría progreso?
-   **Método:** ¿cómo lo probarás?
-   **Riesgo de refutación:** ¿qué resultado demostraría que la idea no
    funciona?
-   **Relevancia:** ¿por qué alguien aparte de ti necesita la respuesta?
-   **Plan alternativo:** ¿qué resultado útil quedaría si la hipótesis
    falla?

No confundas «nadie lo ha publicado exactamente con esta notación» con
«existe una pregunta importante sin resolver».

------------------------------------------------------------------------

# PARTE V. Escalera de impacto: mínimo, medio, alto y extraordinario

Estas categorías describen posibles niveles de evidencia e influencia,
no resultados garantizados ni puntuaciones oficiales.

## 15. Nivel 1: impacto mínimo, pero legítimo

### Objetivo

Producir una contribución pequeña, correcta, transparente y útil para
alguien que trabaje con el problema.

### Trabajo necesario

-   Definición formal y sin ambigüedades.
-   Prueba de corrección completa.
-   Análisis de tiempo y espacio correcto.
-   Implementación legible.
-   Pruebas unitarias, aleatorias y adversariales.
-   Comparación contra un método de referencia correcto.
-   Corrección de la afirmación de memoria.
-   Experimentos reproducibles, aunque sean modestos.
-   Bibliografía verificada.
-   Limitaciones explícitas.
-   Revisión de al menos una persona con conocimientos pertinentes.
-   Publicación del código y de los datos, si las licencias y
    condiciones lo permiten.
-   Un informe técnico o preprint que no exagere la novedad.

### Qué contaría como éxito

-   Un docente o investigador confirma que el material es correcto y
    está bien presentado.
-   Otra persona reproduce los resultados.
-   El artículo sirve como nota técnica, recurso educativo o punto de
    partida.
-   Se identifica claramente si el método es una adaptación conocida o
    una contribución nueva.

### Qué no debes afirmar

-   Que es revolucionario.
-   Que tiene impacto médico o financiero.
-   Que es el mejor algoritmo en general.
-   Que es novedoso porque una búsqueda inicial no encontró
    coincidencias.

### Resultado razonable

Una nota técnica rigurosa, un informe de investigación de grado o una
contribución educativa. Esto puede ser valioso aunque no constituya un
avance importante en teoría de algoritmos.

## 16. Nivel 2: impacto medio

### Objetivo

Demostrar una mejora útil y verificable para una clase relevante de
problemas, o una generalización que amplíe el alcance del resultado.

### Trabajo adicional

-   Revisión bibliográfica más amplia y documentada.
-   Comparación contra los algoritmos especializados más cercanos.
-   Teorema que delimite con claridad la clase de grafos cubierta.
-   Demostración de la ventaja bajo hipótesis precisas.
-   Evaluación de escalabilidad en tamaños significativos.
-   Pruebas en datos realistas si existe una aplicación.
-   Código y datos reproducibles.
-   Evaluación externa de la prueba y los experimentos.
-   Análisis de las condiciones en que el algoritmo deja de ser
    ventajoso.
-   Comparación de memoria real, no solo del número de celdas.
-   Documento que explique por qué la mejora importa para una comunidad
    concreta.

### Evidencia que fortalecería la candidatura

-   Mejora asintótica demostrada sobre el mejor método relevante para la
    misma clase de instancias; o
-   mejora práctica sustancial, robusta y reproducible sobre métodos
    fuertes; o
-   una generalización teórica que cubra problemas que los métodos
    anteriores no cubrían; o
-   una aplicación validada que permita hacer algo antes inviable o
    claramente más costoso.

Una pequeña diferencia de tiempo frente a una implementación débil de
Dijkstra no suele bastar.

### Destinos posibles

Según el resultado y su alcance, puede tener sentido una revista o
conferencia especializada en algoritmos, grafos, optimización o
computación aplicada. La venue se elige después de establecer la
contribución, no antes.

## 17. Nivel 3: impacto alto

### Objetivo

Producir un resultado que especialistas del área consideren importante y
que otros investigadores puedan reutilizar.

### Lo que normalmente haría falta

-   Una pregunta reconocida como importante por la comunidad pertinente.
-   Una contribución claramente diferenciada del estado del arte.
-   Una idea técnica no trivial, no solo una implementación más
    ordenada.
-   Un teorema fuerte, una nueva técnica, una caracterización o una
    mejora relevante.
-   Una comparación profunda con todos los métodos cercanos.
-   Pruebas rigurosas que resistan objeciones.
-   Evidencia reproducible y, si corresponde, validación en problemas
    reales.
-   Revisión por investigadores independientes.
-   Escritura clara para lectores que no sean únicamente especialistas
    en el subproblema.
-   Explicación explícita de qué cambia gracias al resultado.
-   Un plan de seguimiento para generalizaciones o consecuencias.

### Señales de que la contribución podría tener alcance

-   Otros problemas pueden reducirse a tu formulación.
-   La técnica se reutiliza en una familia de algoritmos.
-   La mejora se mantiene bajo modelos y entradas diversos.
-   Se resuelve una dificultad que métodos conocidos no podían resolver.
-   El trabajo abre una nueva pregunta o elimina una barrera importante.
-   Investigadores independientes empiezan a utilizar, extender o citar
    el resultado por su contenido técnico.

### Lo que no garantiza impacto alto

-   Muchas páginas.
-   Una implementación compleja.
-   Gráficos visualmente atractivos.
-   Mencionar muchas áreas de aplicación.
-   Publicar un preprint.
-   Traducir al inglés.
-   Tener resultados más rápidos en un único benchmark.
-   Usar IA para generar o revisar el artículo.

## 18. Nivel 4: impacto extraordinario, objetivo tipo STOC

### Primero, qué significa realmente

STOC es una conferencia de primer nivel en teoría de la computación. Su
convocatoria busca investigación original y técnicamente sólida, y exige
explicar la importancia frente al trabajo previo y las ideas clave que
sostienen las afirmaciones. No es una categoría de estilo ni un premio
por escribir bien: es un proceso competitivo de selección de
contribuciones que la comunidad considera relevantes.

No existe una lista mecánica que convierta un algoritmo en un artículo
aceptable para STOC. No se puede prometer este resultado. Un algoritmo
lineal para una estructura particular podría ser correcto y útil, pero
no tener el alcance teórico suficiente para ese foro.

### La pregunta que debes poder contestar

**¿Qué idea nueva aprendería un teórico de la computación al leer este
artículo, más allá de que existe un algoritmo eficiente para esta
estructura?**

Si la respuesta es solo «hay dos barridos y usa menos memoria», la
contribución probablemente necesita una motivación y un resultado mucho
más fuertes, salvo que esa técnica resuelva una pregunta abierta
importante.

### Ruta de investigación para aspirar a ese nivel

1.  **Establecer el estado del arte con rigor.** Identifica el resultado
    más cercano, sus límites y las preguntas abiertas reales.
2.  **Buscar un problema importante, no solo una variante geométrica.**
    Explica por qué la clase de grafos importa y qué aplicaciones
    teóricas o algorítmicas dependen de ella.
3.  **Encontrar una idea técnica central.** Debe ser algo que no se
    obtenga inmediatamente aplicando un algoritmo estándar o una
    transformación conocida.
4.  **Demostrar un resultado fuerte.** Por ejemplo, una nueva
    caracterización, una cota óptima, un algoritmo para una clase
    amplia, un resultado de imposibilidad o una técnica transferible.
    Estos son ejemplos de formas posibles, no requisitos universales.
5.  **Probar que la mejora es real.** Comparar contra el mejor resultado
    conocido, no contra una implementación débil.
6.  **Explorar límites y optimalidad.** ¿Puede mejorarse la complejidad?
    ¿Qué barreras se conocen? ¿Hay límites inferiores relevantes? No
    afirmes optimalidad sin prueba o sin especificar el modelo.
7.  **Extraer consecuencias.** Muestra qué problemas adicionales se
    benefician de la idea.
8.  **Conseguir crítica especializada temprana.** Presenta la
    formulación a investigadores antes de invertir meses en una
    narrativa que pueda estar basada en un resultado conocido.
9.  **Escribir para la comunidad de teoría.** En las primeras páginas
    deben quedar claros el problema, el resultado, su importancia, la
    relación con trabajos previos y la idea técnica.
10. **Preparar pruebas verificables.** Cada afirmación matemática
    importante debe poder comprobarse.
11. **Seguir las normas de la convocatoria vigente.** Formato,
    anonimato, política de envíos simultáneos, calendario,
    disponibilidad de pruebas y requisitos de presentación.
12. **Aceptar el resultado del proceso.** Un rechazo no demuestra que la
    idea no tenga valor, pero sí exige interpretar cuidadosamente los
    comentarios y reevaluar el nivel de contribución.

### Qué podría cambiar la evaluación del algoritmo actual

No puedo afirmar que cualquiera de estas rutas sea novedosa sin
investigar y demostrarlo. Son hipótesis de investigación:

-   Encontrar una caracterización amplia de grafos para los que los
    barridos resuelven caminos mínimos.
-   Probar un teorema que unifique varias clases conocidas de grafos.
-   Demostrar una mejora óptima en un modelo relevante.
-   Resolver una pregunta abierta documentada sobre caminos mínimos en
    una clase estructurada.
-   Desarrollar una técnica que se aplique a problemas diferentes y
    demostrar esas aplicaciones.
-   Probar una cota inferior o una imposibilidad que cambie cómo se
    entiende el problema.
-   Descubrir que la estructura admite una transformación a un problema
    general importante y obtener una consecuencia teórica que no fuera
    conocida.

La tarea inicial es investigar si existe una pregunta abierta genuina en
estas direcciones. No se debe presentar una de ellas como hallazgo antes
de probarlo.

### Calendario realista

La próxima edición anunciada de STOC es STOC 2027, con fecha límite
publicada para el 2 de noviembre de 2026. Al 17 de octubre de 2026,
quedan aproximadamente 16 días. Si la investigación aún necesita
revisión bibliográfica, corrección de prueba y experimentos, **no es
sensato apresurar una presentación solo para alcanzar esa fecha**.
Verifica la convocatoria oficial y sus reglas antes de tomar una
decisión.

Una meta más inteligente es construir un resultado sólido y elegir
después la venue adecuada. Una contribución importante no se vuelve
importante por enviarse a STOC.

------------------------------------------------------------------------

# PARTE VI. Plan de trabajo concreto

## 19. Primeras 72 horas

1.  Congelar el PDF y el código actuales.
2.  Escribir la definición formal del problema.
3.  Enumerar todas las afirmaciones matemáticas y experimentales del
    artículo.
4.  Etiquetar cada afirmación como demostrada, medida, inferida o
    especulativa.
5.  Corregir las aplicaciones que se presentan como hechos sin
    evidencia.
6.  Verificar todas las referencias.
7.  Crear el repositorio reproducible.
8.  Crear una lista de preguntas para un especialista.

**No** inviertas las primeras 72 horas en traducir todo al inglés,
diseñar una web o enviar el PDF a decenas de personas. Primero hay que
saber qué afirma el trabajo y si esas afirmaciones se sostienen.

## 20. Primera semana

-   Completar la especificación formal.
-   Revisar la prueba.
-   Implementar un oráculo de fuerza bruta para instancias pequeñas.
-   Comparar el algoritmo con Dijkstra en grafos generados a partir de
    la definición formal.
-   Añadir pruebas adversariales.
-   Automatizar la reconstrucción y verificación del camino.
-   Rehacer los experimentos con un protocolo reproducible.
-   Empezar la matriz bibliográfica.
-   Contactar a una persona de FIUBA o de un grupo de algoritmos/grafos
    con una consulta breve y técnica.

## 21. Primer mes

-   Completar la revisión de literatura de las líneas prioritarias.
-   Comparar con algoritmos especializados relevantes.
-   Reformular la contribución según lo que realmente sea nuevo.
-   Investigar una generalización con una hipótesis clara.
-   Obtener crítica técnica independiente.
-   Publicar una versión interna reproducible.
-   Decidir si el trabajo es una nota técnica, un artículo aplicado o
    una investigación teórica más ambiciosa.

## 22. Meses 2 a 3

Solo si la revisión inicial muestra una oportunidad real:

-   Desarrollar la extensión con mayor potencial.
-   Buscar contraejemplos y límites.
-   Formalizar el nuevo teorema.
-   Realizar experimentos adicionales que respondan a preguntas
    concretas.
-   Evaluar si una aplicación real merece un proyecto separado.
-   Reescribir el artículo en torno a una contribución central.
-   Solicitar una revisión completa a un especialista.

No mantengas una generalización solo porque suena ambiciosa. Si no
funciona o ya está resuelta, documenta el resultado y cambia de
dirección.

------------------------------------------------------------------------

# PARTE VII. Cómo acercarte a investigadores

## 23. A quién contactar

Prioriza personas con experiencia real en:

-   análisis de algoritmos;
-   teoría de grafos;
-   optimización combinatoria;
-   algoritmos en grafos geométricos o estructurados;
-   programación dinámica;
-   algoritmos de caminos mínimos.

Empieza por docentes, investigadores o grupos de FIUBA/UBA y luego
amplía a especialistas externos. No envíes el mismo mensaje masivo a
investigadores de medicina, finanzas y teoría de juegos si todavía no
existe una aplicación validada.

## 24. Qué enviar

Prepara un paquete pequeño:

1.  Un resumen de una página.
2.  La definición formal del problema.
3.  El teorema principal y su prueba.
4.  Una tabla de comparación con trabajos cercanos.
5.  El repositorio reproducible.
6.  Tres preguntas técnicas concretas.
7.  Una descripción honesta de las limitaciones actuales.

Pide una crítica delimitada, no «¿qué te parece mi descubrimiento?». Es
más fácil responder a «¿conoces un resultado que ya implique este
teorema?» que a una solicitud general de validar un proyecto.

## 25. Cómo interpretar respuestas

-   **Sin respuesta:** no indica nada sobre la calidad del trabajo.
-   **Respuesta amable:** no es validación técnica.
-   **Crítica de un lema:** oportunidad de corregir o refutar.
-   **Referencia a un trabajo anterior:** investígalo antes de defender
    la originalidad.
-   **Confirmación de corrección:** no demuestra por sí sola que el
    resultado sea importante.
-   **Interés en colaborar:** aclara contribuciones, autoría y
    expectativas antes de avanzar.

No atribuyas una contribución a alguien sin acuerdo, y no incluyas como
coautor a una persona solo por haber dado comentarios menores. Sigue las
normas de autoría del área y de la institución.

------------------------------------------------------------------------

# PARTE VIII. Publicación, inglés y difusión

## 26. ¿Conviene traducirlo al inglés?

Sí, cuando la formulación, la prueba y la contribución estén
estabilizadas. El inglés aumenta la accesibilidad internacional, pero no
arregla problemas de originalidad o evidencia.

Orden recomendado:

1.  Corregir el contenido en el idioma en que puedas razonar con mayor
    precisión.
2.  Conseguir revisión técnica.
3.  Congelar una versión de contenido.
4.  Traducir con terminología consistente.
5.  Revisar las expresiones matemáticas y los términos técnicos.
6.  Pedir corrección a alguien que conozca escritura académica en
    inglés.
7.  Verificar que la traducción no fortalezca afirmaciones que el
    original formulaba con cautela.

No traduzcas todavía el artículo completo si aún vas a cambiar el
problema o el teorema central.

## 27. ¿Dónde publicarlo?

Decide según el resultado, no según el prestigio deseado.

-   **Repositorio de código:** para hacer verificable la implementación.
-   **Preprint:** para compartir una versión identificable y recibir
    comentarios; no implica revisión por pares ni certificación de
    originalidad.
-   **Informe técnico o trabajo de grado:** si la contribución es
    rigurosa pero acotada.
-   **Conferencia o revista especializada:** si el resultado coincide
    con su audiencia y satisface sus criterios.
-   **Conferencia de teoría de primer nivel:** solo si la novedad,
    importancia y profundidad técnica están justificadas.

Comprueba las políticas de publicación, envíos simultáneos, derechos de
autor, anonimato y artefactos de cada venue. No asumas que puedes enviar
el mismo artículo a varias conferencias con actas simultáneamente.

## 28. Qué hacer si se descubre que la idea ya existe

No es un fracaso. Hay varias opciones:

-   explicar con precisión la relación entre tu versión y la conocida;
-   documentar una implementación más clara o reproducible, si eso
    aporta valor;
-   estudiar un caso no cubierto por el trabajo anterior;
-   buscar una generalización que no se siga directamente del resultado
    conocido;
-   utilizar el hallazgo como base para una investigación más profunda;
-   convertir el material en recurso didáctico si esa es su contribución
    real.

No cambies nombres o notación para presentar como nueva una idea ya
publicada. La credibilidad científica es un activo acumulativo.

------------------------------------------------------------------------

# PARTE IX. Criterios de avance y puertas de decisión

## 29. Puerta A: corrección

No avances a la etapa de reivindicar novedad hasta poder responder «sí»
a todo:

-   [ ] El problema está definido formalmente.
-   [ ] Las hipótesis están explícitas.
-   [ ] La prueba cubre todas las etapas del algoritmo.
-   [ ] La reconstrucción está demostrada.
-   [ ] El código coincide con el pseudocódigo.
-   [ ] Las pruebas aleatorias y adversariales no muestran
    contraejemplos.
-   [ ] Un método independiente confirma los resultados en instancias
    pequeñas.
-   [ ] Los casos no admitidos están documentados.

Si aparece un contraejemplo, conserva el caso, minimízalo y corrige la
teoría o el algoritmo. No lo borres del conjunto de pruebas.

## 30. Puerta B: novedad

-   [ ] La búsqueda bibliográfica tiene consultas y fecha documentadas.
-   [ ] Se leyeron los trabajos más cercanos.
-   [ ] La tabla de posicionamiento está completa y verificada.
-   [ ] Se conoce el resultado anterior más cercano.
-   [ ] La diferencia con ese resultado es matemática, no solo de
    presentación.
-   [ ] La declaración de contribuciones puede formularse en una frase
    verificable.
-   [ ] Un especialista ha examinado la afirmación de novedad.

Si no puedes identificar la diferencia con precisión, no afirmes todavía
que el algoritmo es nuevo.

## 31. Puerta C: ventaja

-   [ ] Los competidores resuelven el mismo problema.
-   [ ] Se comparó con métodos generales y especializados relevantes.
-   [ ] La complejidad está expresada en el mismo parámetro.
-   [ ] El experimento puede reproducirse.
-   [ ] Se reportan dispersión y condiciones.
-   [ ] La memoria se mide de forma justa.
-   [ ] Se identifican los escenarios donde el algoritmo pierde.
-   [ ] La mejora es suficientemente importante para la audiencia
    objetivo.

## 32. Puerta D: impacto

-   [ ] Hay una comunidad que necesita el resultado.
-   [ ] El trabajo explica qué cambia para esa comunidad.
-   [ ] La contribución va más allá de una implementación.
-   [ ] La evidencia sostiene cada aplicación mencionada.
-   [ ] Las limitaciones son explícitas.
-   [ ] El documento es claro para lectores fuera del subgrupo
    inmediato.
-   [ ] Se recibió crítica independiente.
-   [ ] La venue elegida corresponde al alcance real.

------------------------------------------------------------------------

# PARTE X. Riesgos, errores de estrategia y principios

## 33. Errores que debes evitar

1.  **Perseguir STOC antes de identificar un resultado importante.** El
    nombre de la conferencia no define la pregunta científica.
2.  **Confundir corrección con novedad.** Muchos algoritmos correctos
    son conocidos.
3.  **Comparar contra un rival débil.** Una comparación favorable no
    demuestra superioridad frente al estado del arte.
4.  **Usar demasiadas aplicaciones especulativas.** Una aplicación no
    validada puede restar credibilidad.
5.  **Interpretar pruebas aleatorias como demostración.** Sirven para
    encontrar errores, no para probar todos los casos.
6.  **Medir en condiciones no controladas.** El ruido puede crear
    mejoras ficticias.
7.  **Afirmar ahorro de memoria sin una referencia definida.** La
    representación decide buena parte del resultado.
8.  **Usar igualdad exacta de coma flotante sin justificarla.** El
    código puede fallar aunque la matemática sea correcta.
9.  **Confiar exclusivamente en respuestas de IA.** Los sistemas pueden
    omitir literatura, confundir modelos o inventar referencias.
10. **Enviar antes de recibir crítica técnica.** Un error fundamental
    puede haberse evitado con una revisión temprana.
11. **Interpretar rechazo como prueba de inutilidad.** Puede ser
    problema de alcance, presentación, venue o corrección; hay que leer
    las razones.
12. **Interpretar silencio o elogios como validación.** Ninguno
    sustituye una evaluación técnica.
13. **Ocultar resultados negativos.** Un resultado negativo bien
    documentado evita repetir errores y puede revelar el límite real del
    método.
14. **Añadir complejidad solo para parecer más teórico.** La
    sofisticación debe resolver un problema real.
15. **Dejar la reproducibilidad para el final.** El código, las entradas
    y los resultados deben estar vinculados desde el comienzo.

## 34. Uso responsable de IA durante la investigación

La IA puede ayudar a:

-   generar términos de búsqueda;
-   explicar artículos difíciles;
-   revisar claridad de una prueba;
-   proponer contraejemplos;
-   escribir pruebas automatizadas;
-   analizar datos;
-   encontrar inconsistencias entre el texto y el código;
-   mejorar la escritura en inglés.

Pero debes verificar manualmente:

-   toda referencia;
-   toda cita;
-   todo teorema;
-   toda complejidad;
-   toda comparación;
-   toda afirmación de novedad;
-   todo resultado experimental.

Mantén un registro de qué partes se generaron o modificaron con
herramientas de IA y sigue las políticas de la institución o de la
publicación. No afirmes haber demostrado algo que solo produjo una
herramienta; la responsabilidad científica sigue siendo de los autores.

## 35. Principios de trabajo

-   Primero definición, después código.
-   Primero prueba, después afirmación.
-   Primero literatura, después novedad.
-   Primero protocolo, después benchmark.
-   Primero evidencia, después aplicación.
-   Primero revisión, después envío.
-   Cada afirmación importante debe tener una prueba, un dato o una
    referencia.
-   Cada resultado debe poder ser reproducido.
-   Cada limitación debe estar escrita antes de que la encuentre el
    revisor.
-   Si el resultado es pequeño, descríbelo como pequeño.
-   Si una hipótesis falla, úsala para aprender.
-   Si el resultado conocido es más fuerte, reconócelo y busca una
    pregunta mejor.

------------------------------------------------------------------------

# PARTE XI. Lista maestra de tareas

## Bloque 1: artículo y matemáticas

-   [ ] Congelar el PDF original.
-   [ ] Formalizar el grafo.
-   [ ] Formalizar el costo de los caminos.
-   [ ] Especificar origen, destino y salida.
-   [ ] Especificar hipótesis sobre pesos.
-   [ ] Escribir pseudocódigo inequívoco.
-   [ ] Revisar el lema de forma del camino óptimo.
-   [ ] Revisar ambos barridos.
-   [ ] Revisar las transiciones entre filas.
-   [ ] Probar la optimalidad.
-   [ ] Probar la reconstrucción.
-   [ ] Probar terminación.
-   [ ] Revisar los casos límite.
-   [ ] Corregir el análisis de complejidad.
-   [ ] Separar memoria de tabla y memoria adicional.
-   [ ] Corregir la afirmación del 75 %.
-   [ ] Retirar o calificar aplicaciones no validadas.
-   [ ] Corregir bibliografía.
-   [ ] Reescribir la declaración de contribuciones.
-   [ ] Añadir limitaciones.

## Bloque 2: código y experimentos

-   [ ] Publicar el código exacto.
-   [ ] Crear un oráculo simple para instancias pequeñas.
-   [ ] Implementar una referencia independiente.
-   [ ] Añadir pruebas unitarias.
-   [ ] Añadir pruebas aleatorias.
-   [ ] Añadir pruebas adversariales.
-   [ ] Verificar caminos reconstruidos.
-   [ ] Guardar contraejemplos automáticamente.
-   [ ] Documentar semillas.
-   [ ] Documentar hardware y software.
-   [ ] Evitar contención durante mediciones.
-   [ ] Medir tiempos por separado.
-   [ ] Medir memoria real.
-   [ ] Comparar métodos generales y especializados.
-   [ ] Publicar datos crudos.
-   [ ] Publicar scripts de gráficos.
-   [ ] Documentar cómo reproducir todo desde cero.

## Bloque 3: literatura

-   [ ] Buscar caminos mínimos en retículas triangulares.
-   [ ] Buscar grafos piramidales y por capas.
-   [ ] Buscar grafos con pesos por vértice.
-   [ ] Buscar programación dinámica por barridos.
-   [ ] Buscar caminos mínimos en DAG.
-   [ ] Buscar algoritmos de memoria reducida.
-   [ ] Buscar transformadas de distancia.
-   [ ] Buscar seam carving y segmentación.
-   [ ] Seguir citas hacia atrás y hacia adelante.
-   [ ] Revisar tesis y preprints.
-   [ ] Verificar cada DOI y metadato.
-   [ ] Crear tabla comparativa.
-   [ ] Registrar consultas y fechas.
-   [ ] Identificar el trabajo más cercano.
-   [ ] Formular la diferencia exacta con ese trabajo.

## Bloque 4: crítica externa

-   [ ] Identificar especialistas pertinentes.
-   [ ] Preparar resumen de una página.
-   [ ] Preparar la prueba y la tabla de literatura.
-   [ ] Pedir revisión de corrección.
-   [ ] Pedir revisión de novedad.
-   [ ] Registrar objeciones.
-   [ ] Corregir el artículo.
-   [ ] Obtener una segunda revisión independiente.

## Bloque 5: decidir la siguiente contribución

-   [ ] Evaluar si la novedad se sostiene.
-   [ ] Evaluar si la ventaja es teórica, práctica o ambas.
-   [ ] Elegir una generalización concreta.
-   [ ] Formular hipótesis falsables.
-   [ ] Definir un plan alternativo.
-   [ ] Evitar desarrollar aplicaciones sin correspondencia formal.
-   [ ] Decidir si corresponde nota técnica, artículo especializado o
    investigación teórica ambiciosa.

## Bloque 6: publicación y difusión

-   [ ] Congelar contenido antes de traducir.
-   [ ] Traducir al inglés con terminología consistente.
-   [ ] Verificar la traducción técnica.
-   [ ] Elegir venue según la contribución.
-   [ ] Verificar reglas vigentes.
-   [ ] Revisar políticas de envío simultáneo.
-   [ ] Revisar anonimato y formato.
-   [ ] Preparar código, datos y artefactos.
-   [ ] No confundir preprint con revisión por pares.
-   [ ] Difundir el trabajo a la comunidad pertinente.
-   [ ] Registrar correcciones y versiones posteriores.

------------------------------------------------------------------------

# Conclusión

La prioridad no es conseguir que el artículo parezca importante. Es
averiguar, con el menor autoengaño posible, qué resultado se ha
demostrado, qué parte es nueva, qué ventaja existe frente a los métodos
conocidos y por qué esa ventaja le importa a alguien.

La ruta de mayor valor es:

1.  formalizar;
2.  demostrar;
3.  validar con código independiente;
4.  medir de forma reproducible;
5.  revisar la literatura;
6.  obtener crítica experta;
7.  identificar la contribución real;
8.  desarrollar una pregunta más amplia solo si existe una oportunidad
    genuina;
9.  publicar en la venue adecuada.

El objetivo STOC puede servir como norte para elevar el rigor, pero no
debe convertirse en una obligación que distorsione la investigación. La
mejor posibilidad de producir un avance importante es encontrar una
pregunta verdadera, técnicamente profunda y relevante, y seguir la
evidencia incluso cuando contradiga la hipótesis inicial.

------------------------------------------------------------------------

# Referencias y enlaces de partida

-   STOC 2027, sitio oficial: https://acm-stoc.org/stoc2027/
-   STOC 2026, convocatoria oficial:
    https://acm-stoc.org/stoc2026/STOC-2026-CFP.html
-   Nagy, B. y Khassawneh, B. (2020), "On the Number of Shortest
    Weighted Paths in a Triangular Grid", *Mathematics*, 8(1), 118.
    https://doi.org/10.3390/math8010118
-   Bose, P., Esteban, G., Orden, D. y Silveira, R. I. (2023), "On
    approximating shortest paths in weighted triangular tessellations",
    *Artificial Intelligence*, 318, 103898.
    https://doi.org/10.1016/j.artint.2023.103898
-   Princeton COS 226, Seam Carving assignment:
    https://www.cs.princeton.edu/courses/archive/spring19/cos226/assignments/seam/index.html
-   ACM, Artifact Review and Badging:
    https://www.acm.org/publications/policies/artifact-review-and-badging-current

**Nota sobre el alcance bibliográfico:** los enlaces anteriores son
semillas verificadas para orientar la búsqueda. No constituyen una
revisión exhaustiva ni permiten concluir que el algoritmo sea original o
no original. La revisión debe continuar con bases bibliográficas,
referencias cruzadas y lectura de los artículos primarios.
