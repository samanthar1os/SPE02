// rr.c - Round Robin con quantum (Sistemas Operativos)
#include <stdio.h>

#define MAXP 10
#define MAXG 256
#define MAXQ 640

int main(void) {
    int n, q;
    char proc[MAXP][16];
    int lleg[MAXP], raf[MAXP], rest[MAXP];
    int fin_t[MAXP], ini_t[MAXP];

    int cola[MAXQ];
    int ini_c = 0, fin_c = 0;

    int g_id[MAXG], g_a[MAXG], g_b[MAXG];
    int cant_g = 0;

    int t = 0, listos_fin = 0, idx = 0;

    printf("Numero de procesos (1-10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXP) {
        printf("Error: n debe estar entre 1 y 10.\n");
        return 1;
    }

    printf("Quantum q (>0): ");
    if (scanf("%d", &q) != 1 || q < 1) {
        printf("Error: q debe ser mayor que 0.\n");
        return 1;
    }

    printf("Ingrese: nombre llegada rafaga (ordenados por llegada)\n");
    for (int i = 0; i < n; i++) {
        printf("Proceso %d: ", i + 1);
        if (scanf("%15s %d %d", proc[i], &lleg[i], &raf[i]) != 3 || lleg[i] < 0 || raf[i] < 1) {
            printf("Error: datos invalidos.\n");
            return 1;
        }
        if (i > 0 && lleg[i] < lleg[i - 1]) {
            printf("Error: los procesos deben ingresarse ordenados por llegada.\n");
            return 1;
        }
        rest[i] = raf[i];
        ini_t[i] = -1;
    }

    // meter los que llegan en t = 0
    while (idx < n && lleg[idx] <= t) {
        cola[fin_c++ % MAXQ] = idx;
        idx++;
    }

    while (listos_fin < n) {
        if (ini_c == fin_c) {
            // no hay nadie en cola, avanza directo a la siguiente llegada
            int prox = lleg[idx];
            if (cant_g < MAXG) {
                g_id[cant_g] = -1;
                g_a[cant_g] = t;
                g_b[cant_g] = prox;
                cant_g++;
            }
            t = prox;
            while (idx < n && lleg[idx] <= t) {
                cola[fin_c++ % MAXQ] = idx;
                idx++;
            }
            continue;
        }

        int p = cola[ini_c++ % MAXQ];
        if (ini_t[p] == -1) {
            ini_t[p] = t;
        }

        int paso = (rest[p] < q) ? rest[p] : q;
        if (cant_g < MAXG) {
            g_id[cant_g] = p;
            g_a[cant_g] = t;
            g_b[cant_g] = t + paso;
            cant_g++;
        }

        t += paso;
        rest[p] -= paso;

        // primero entran los que llegaron hasta t, luego el que estaba corriendo
        while (idx < n && lleg[idx] <= t) {
            cola[fin_c++ % MAXQ] = idx;
            idx++;
        }

        if (rest[p] > 0) {
            cola[fin_c++ % MAXQ] = p;
        } else {
            fin_t[p] = t;
            listos_fin++;
        }
    }

    printf("\nRound Robin (q = %d)\nGantt: ", q);
    for (int i = 0; i < cant_g; i++) {
        if (g_id[i] == -1) {
            printf("OCIOSA[%d-%d] ", g_a[i], g_b[i]);
        } else {
            printf("%s[%d-%d] ", proc[g_id[i]], g_a[i], g_b[i]);
        }
    }

    printf("\n\n%-8s %8s %8s %8s %8s %8s %10s\n",
           "Proceso", "Llegada", "Rafaga", "Fin", "Retorno", "Espera", "Respuesta");

    double sum_ret = 0.0, sum_esp = 0.0, sum_resp = 0.0;
    for (int i = 0; i < n; i++) {
        int ret = fin_t[i] - lleg[i];
        int esp = ret - raf[i];
        int resp = ini_t[i] - lleg[i];

        sum_ret += ret;
        sum_esp += esp;
        sum_resp += resp;

        printf("%-8s %8d %8d %8d %8d %8d %10d\n",
               proc[i], lleg[i], raf[i], fin_t[i], ret, esp, resp);
    }

    printf("\nRetorno promedio:   %.2f\n", sum_ret / n);
    printf("Espera promedio:    %.2f\n", sum_esp / n);
    printf("Respuesta promedio: %.2f\n", sum_resp / n);

    return 0;
}