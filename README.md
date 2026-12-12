# SPE03 – Planificación de CPU: Round Robin (RR)

**Asignatura:** ITID452 Sistemas Operativos · **Docente:** José Naranjo · **Estudiante:** _Apellido Nombre_

Programa en C que simula el algoritmo de planificación **Round Robin** (apropiativo por quantum) e imprime el diagrama de Gantt, las métricas por proceso (Fin, Retorno, Espera, Respuesta) y sus promedios con dos decimales.

## Convenciones aplicadas (sección 4.2 de la guía)
1. **Desempate:** menor llegada; si persiste, el que aparece primero en la tabla.
2. **Cambio de contexto:** 0.
3. **CPU ociosa:** si la cola está vacía, la CPU espera hasta la siguiente llegada (se muestra como `OCIOSA[a-b]`).
4. **Llegada al vencer el quantum:** el proceso nuevo entra a la cola **antes** que el proceso interrumpido.
5. Tiempos enteros no negativos; la entrada debe estar **ordenada por llegada**.

## Compilación y ejecución
```bash
gcc -Wall -Wextra -o rr rr.c     # compila sin advertencias
./rr                             # modo interactivo
./rr < pruebas/entrada_comun.txt # con archivo de prueba
```
Entrada: `n` (1–10), `q` (> 0) y luego una línea por proceso: `nombre llegada rafaga`.

## Funcionamiento
- Cola FIFO circular con arreglos simples.
- Cada proceso recibe `min(q, restante)` unidades de CPU.
- Tras cada tramo se encolan primero los procesos que llegaron hasta ese instante y luego, si le falta ráfaga, el proceso interrumpido.
- Métricas: `TR = TF − TL`, `TE = TR − R`, `TResp = primera ejecución − TL`.

## Validación con los tres conjuntos

### 1. Ejemplo modelo de la guía (q = 3) — coincide con la sección 5.1

Entrada (`pruebas/entrada_modelo.txt`):
```
4
3
P1 0 7
P2 2 4
P3 4 1
P4 5 4
```
Salida:
```
Round Robin (q = 3)
Gantt: P1[0-3] P2[3-6] P1[6-9] P3[9-10] P4[10-13] P2[13-14] P1[14-15] P4[15-16] 

Proceso   Llegada   Rafaga      Fin  Retorno   Espera  Respuesta
P1              0        7       15       15        8          0
P2              2        4       14       12        8          1
P3              4        1       10        6        5          5
P4              5        4       16       11        7          5

Retorno promedio:   11.00
Espera promedio:    7.00
Respuesta promedio: 2.75
```

### 2. Ejemplo propio (q = 2) — incluye convención 4 y CPU ociosa

Entrada (`pruebas/entrada_propio.txt`):
```
5
2
P1 0 5
P2 1 3
P3 2 1
P4 4 4
P5 14 2
```
Salida:
```
Round Robin (q = 2)
Gantt: P1[0-2] P2[2-4] P3[4-5] P1[5-7] P4[7-9] P2[9-10] P1[10-11] P4[11-13] OCIOSA[13-14] P5[14-16] 

Proceso   Llegada   Rafaga      Fin  Retorno   Espera  Respuesta
P1              0        5       11       11        6          0
P2              1        3       10        9        6          1
P3              2        1        5        3        2          2
P4              4        4       13        9        5          3
P5             14        2       16        2        0          0

Retorno promedio:   6.80
Espera promedio:    3.80
Respuesta promedio: 1.20
```

### 3. Ejemplo comparativo común (q = 3) — sección 5.2

Entrada (`pruebas/entrada_comun.txt`):
```
5
3
P1 0 6
P2 2 2
P3 3 8
P4 5 3
P5 7 4
```
Salida:
```
Round Robin (q = 3)
Gantt: P1[0-3] P2[3-5] P3[5-8] P1[8-11] P4[11-14] P5[14-17] P3[17-20] P5[20-21] P3[21-23] 

Proceso   Llegada   Rafaga      Fin  Retorno   Espera  Respuesta
P1              0        6       11       11        5          0
P2              2        2        5        3        1          1
P3              3        8       23       20       12          2
P4              5        3       14        9        6          6
P5              7        4       21       14       10          7

Retorno promedio:   11.40
Espera promedio:    6.80
Respuesta promedio: 3.20
```

## Estructura del repositorio
```
SPE03_Apellido_Nombre/
├── rr.c          # código fuente
├── pruebas/      # archivos de entrada de los tres conjuntos
├── .gitignore    # excluye binarios
└── README.md
```

## Referencias
[1] A. Silberschatz, P. B. Galvin y G. Gagne, *Operating System Concepts*, 10th ed. Wiley, 2018.
[2] A. S. Tanenbaum y H. Bos, *Modern Operating Systems*, 4th ed. Pearson, 2015.
