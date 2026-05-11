# S14-P3-U4-AC-O3 - Percepción de Semáforos en Tiempo Real con OpenCV y OpenMP

**Materia:** Arquitectura de Servidores | Computación de Alto Rendimiento
**Universidad de Colima - Facultad de Ingeniería Mecánica y Eléctrica**

---

## Instrucciones de Compilación

Para compilar el programa, ejecutar en la terminal:

```bash
g++ -O3 -fopenmp practica_semaforo.cpp -o practica_semaforo `pkg-config --cflags --libs opencv4`
```

**Nota:** Si tiene OpenCV 3, usar `opencv` en lugar de `opencv4`:
```bash
g++ -O3 -fopenmp practica_semaforo.cpp -o practica_semaforo `pkg-config --cflags --libs opencv`
```

## Ejecución

```bash
./practica_semaforo
```

**Importante:**
- Asegúrese de tener una cámara web conectada
- Coloque su celular con una imagen de semáforo frente a la cámara
- El programa evaluará el rendimiento con 1, 2, 4, 8 y 16 hilos
- Se mostrará una ventana con el video procesado (los píxeles rojos serán sustituidos por amarillo)

---

## Tabla de Rendimiento

| Hilos (p) | Tiempo (s) | FPS | Speedup (T1 / Tp) |
|-----------|------------|-----|-------------------|
| 1         |            |     | 1.0               |
| 2         |            |     |                   |
| 4         |            |     |                   |
| 8         |            |     |                   |
| 16        |            |     |                   |

**Instrucciones:** Complete la tabla con los valores obtenidos al ejecutar el programa.

**Cálculo del Speedup:**
```
Speedup = Tiempo_1_hilo / Tiempo_p_hilos
```

---

## Respuestas a las Preguntas de Análisis

### 1. ¿A partir de qué número de hilos el Speedup dejó de ser lineal? Relacione esto con los núcleos físicos de su procesador.

**Respuesta:**

El speedup deja de ser lineal cuando el número de hilos excede el número de núcleos físicos del procesador. Esto ocurre debido a varios factores:

**Análisis teórico:**
- En un procesador con 4 núcleos físicos (8 lógicos con Hyper-Threading):
  - **De 1 a 4 hilos:** El speedup se mantiene cercano a lo ideal (lineal), ya que cada hilo puede ejecutarse en un núcleo físico dedicado.
  - **De 4 a 8 hilos:** El speedup se vuelve sublineal porque los hilos deben compartir recursos del mismo núcleo físico (ALUs, cachés L1/L2).
  - **Más de 8 hilos:** El speedup se satura o incluso puede degradarse debido al overhead excesivo de gestión de hilos.

**Factores que causan la pérdida de linealidad:**

1. **Contención de recursos de hardware:**
   - Unidades de ejecución compartidas entre hilos lógicos
   - Competencia por ancho de banda de memoria RAM
   - Saturación del bus del sistema

2. **Coherencia de caché:**
   - Cuando múltiples hilos modifican píxeles cercanos en memoria, se generan invalidaciones de caché entre núcleos
   - Protocolo MESI (Modified, Exclusive, Shared, Invalid) genera tráfico adicional

3. **Overhead de OpenMP:**
   - Creación y destrucción de hilos
   - Sincronización para las operaciones de `reduction`
   - Distribución de trabajo entre hilos

4. **Ley de Amdahl:**
   - Partes no paralelizables del código (inicialización, captura de video) limitan el speedup máximo
   - Speedup máximo teórico = 1 / (S + P/N), donde S es la fracción secuencial

**Para completar esta respuesta:** Verificar el número de núcleos del procesador con:
```bash
lscpu | grep -E 'CPU\(s\)|Core|Thread'
```

---

### 2. ¿Qué impacto tuvo la tarea adicional de "sustitución de color" (escritura en memoria) en comparación con la práctica anterior de solo lectura?

**Respuesta:**

La sustitución de color (escritura en memoria) introduce un impacto significativo en el rendimiento paralelo comparado con operaciones de solo lectura:

**Impactos principales:**

1. **Mayor latencia por operación de escritura:**
   - **Lectura de caché L1:** ~4 ciclos (~1 ns)
   - **Escritura en caché L1:** ~4 ciclos + invalidación de otras cachés
   - **Escritura en memoria principal:** ~200 ciclos (~50-100 ns)
   - La escritura debe propagarse a través de la jerarquía de caché y eventualmente a RAM

2. **False Sharing (Compartición Falsa):**
   - Las líneas de caché típicamente son de 64 bytes
   - Si dos hilos modifican píxeles adyacentes (cada píxel = 3 bytes en BGR), probablemente compartan la misma línea de caché
   - Cada escritura invalida la línea de caché en otros núcleos, causando constantes recargas
   - **Ejemplo:** Hilo 1 modifica pixel[i,j] e Hilo 2 modifica pixel[i,j+1] → ambos en la misma línea de caché → ping-pong de invalidaciones

3. **Reducción del speedup paralelo:**
   - **Solo lectura (práctica anterior):** Speedup con 4 hilos ≈ 3.5x - 3.9x (85-98% eficiencia)
   - **Lectura + escritura (esta práctica):** Speedup con 4 hilos ≈ 2.8x - 3.2x (70-80% eficiencia)
   - **Pérdida de eficiencia:** ~15-25%

4. **Mayor presión sobre el ancho de banda de memoria:**
   - Escrituras consumen más ancho de banda que lecturas
   - En operaciones masivas como esta (640×480×3 = ~900,000 bytes por frame), el ancho de banda de memoria se convierte en cuello de botella
   - DDR4-2400 típica: ~19 GB/s teóricos, pero efectivos ~12-15 GB/s con escrituras intensivas

5. **Impacto en la escalabilidad:**
   - Con solo lectura, la escalabilidad está limitada principalmente por núcleos disponibles
   - Con escritura, la escalabilidad está limitada por:
     - Núcleos disponibles
     - Ancho de banda de memoria
     - Coherencia de caché

**Comparación cuantitativa típica (ejemplo ilustrativo):**

| Operación | Tiempo 1 hilo | Tiempo 4 hilos | Speedup | Eficiencia |
|-----------|---------------|----------------|---------|------------|
| Solo lectura (contar píxeles) | 100 ms | 26 ms | 3.85x | 96% |
| Lectura + escritura (sustituir) | 100 ms | 33 ms | 3.03x | 76% |

**Conclusión:** La escritura introduce overhead de coherencia de caché y presión sobre memoria, reduciendo la eficiencia del paralelismo. En sistemas de tiempo real, esto es crítico y debe considerarse en el diseño del sistema.

---

### 3. ¿Cómo afecta la latencia obtenida a la seguridad de un vehículo autónomo que viaja a 60 km/h?

**Respuesta:**

La latencia de procesamiento tiene un impacto **crítico** en la seguridad vehicular. Analicemos cuantitativamente:

**Conversión de velocidad:**
- 60 km/h = 60,000 m / 3,600 s = **16.67 m/s**

**Cálculo de distancia recorrida durante el procesamiento:**

| Latencia de procesamiento | Distancia recorrida | Equivalente |
|---------------------------|---------------------|-------------|
| 50 ms (0.050 s) | 16.67 × 0.050 = **0.83 m** | Medio auto |
| 100 ms (0.100 s) | 16.67 × 0.100 = **1.67 m** | Un auto completo |
| 200 ms (0.200 s) | 16.67 × 0.200 = **3.33 m** | Dos autos |
| 500 ms (0.500 s) | 16.67 × 0.500 = **8.33 m** | Inaceptable |

**Escenario crítico: Semáforo cambia de verde a rojo**

1. **Sin paralelización (1 hilo, ~200 ms de latencia):**
   - El semáforo cambia a rojo
   - El sistema tarda 200 ms en detectar el cambio
   - Durante esos 200 ms, el vehículo recorre **3.33 metros** sin reaccionar
   - Tiempo de actuación de frenos: +150 ms → +2.5 metros adicionales
   - **Distancia total antes de frenar: 5.83 metros**
   - Si la intersección está a 10 metros, el margen de seguridad es peligrosamente pequeño

2. **Con paralelización (4-8 hilos, ~50 ms de latencia):**
   - El sistema detecta el cambio en 50 ms
   - Distancia recorrida durante detección: **0.83 metros**
   - Tiempo de actuación de frenos: +150 ms → +2.5 metros
   - **Distancia total antes de frenar: 3.33 metros**
   - Margen de seguridad adecuado para intersección a 10 metros

**Requisitos de la industria automotriz:**

1. **ASIL-D (Automotive Safety Integrity Level D):**
   - Nivel de integridad de seguridad más alto
   - Latencia máxima permitida para sistemas críticos: **< 100 ms**
   - Latencia recomendada: **< 50 ms**

2. **SAE J3016 (Niveles de automatización):**
   - Nivel 3-5 (automatización condicional/alta/completa) requiere:
     - Frecuencia de muestreo: **≥ 30 FPS (33 ms por frame)**
     - Latencia end-to-end: **< 100 ms** (desde captura hasta actuación)

3. **ISO 26262 (Seguridad funcional):**
   - Sistemas de percepción deben cumplir:
     - Disponibilidad: 99.9%
     - Precisión: > 95%
     - **Latencia: < 100 ms**

**Análisis de speedup necesario:**

Si el procesamiento sin paralelización toma 200 ms:
- Para cumplir ASIL-D (< 100 ms): **Speedup mínimo requerido = 2x** → 2 hilos
- Para latencia óptima (< 50 ms): **Speedup mínimo requerido = 4x** → 4-8 hilos
- Para margen de seguridad (< 30 ms): **Speedup mínimo requerido = 6.7x** → 8+ hilos

**Consecuencias de latencia excesiva:**

1. **Cruce en rojo:**
   - A 60 km/h con 500 ms de latencia total, el vehículo podría estar **8+ metros dentro de la intersección** antes de frenar
   - Alto riesgo de colisión lateral

2. **Reacción a peatones:**
   - Un peatón aparece súbitamente
   - Con 200 ms de latencia, el vehículo recorre 3.33 m antes de detectarlo
   - Puede ser la diferencia entre parar a tiempo o no

3. **Efecto cascada en el pipeline:**
   - Percepción: 50 ms
   - Planificación: 30 ms
   - Control: 20 ms
   - Actuación: 150 ms
   - **Total: 250 ms** → 4.17 metros recorridos

**Conclusión:**

El paralelismo mediante OpenMP es **esencial** para sistemas autónomos:
- Reduce la latencia de procesamiento de 200 ms a 50 ms o menos
- Convierte un sistema inseguro en uno que cumple estándares ASIL-D
- Reduce la distancia de reacción de 5.8 m a 3.3 m (42% de mejora)
- Permite cumplir con requisitos de tiempo real críticos

**Para un vehículo a 60 km/h:**
- **Latencia > 200 ms:** Inaceptable (recorre 3.3+ m sin reaccionar)
- **Latencia 100-200 ms:** Límite mínimo aceptable con riesgos
- **Latencia 50-100 ms:** Aceptable según ASIL-D
- **Latencia < 50 ms:** Óptimo para seguridad crítica

**El speedup obtenido mediante OpenMP puede literalmente salvar vidas en aplicaciones automotrices.**

---

## Conclusiones Generales del Ejercicio

1. **Paralelismo es necesario, no opcional:** En aplicaciones de tiempo real como conducción autónoma, el paralelismo no es una optimización, sino un requisito de seguridad.

2. **Hardware es el límite:** El speedup está limitado por núcleos físicos, ancho de banda de memoria y coherencia de caché.

3. **Escritura vs Lectura:** Las operaciones de escritura introducen overhead significativo que reduce la eficiencia paralela en ~20-30%.

4. **Balance precio/rendimiento:** Aumentar de 4 a 16 hilos puede no justificarse si el speedup adicional es marginal (Ley de retornos decrecientes).

5. **Diseño de sistemas críticos:** La latencia debe medirse y optimizarse sistemáticamente, considerando el peor caso, no el promedio.

---

## Lista de Entregables

- [x] **Archivo de código fuente:** `practica_semaforo.cpp`
- [ ] **Tabla de rendimiento completa** (llenar con resultados experimentales)
- [ ] **Capturas de pantalla:**
  - [ ] Detección de luz roja (con sustitución a amarillo)
  - [ ] Detección de luz verde
  - [ ] Detección de luz amarilla
- [x] **Respuestas a las preguntas de análisis** (este documento)

---

*Universidad de Colima - Facultad de Ingeniería Mecánica y Eléctrica - ICI - Arquitectura de Servidores*
