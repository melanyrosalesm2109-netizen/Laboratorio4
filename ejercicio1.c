/* 
 * ejercicio1.c
 *
 * IE-0117 Programación Bajo Plataformas Abiertas — Laboratorio #4
    No solicita datos al usuario y muestra la matriz original y la reconstruida ordenada.
 */

#include <stdio.h>
#include <stdlib.h>

/* Imprime la matriz usando únicamente aritmética de punteros */
static void print_matrix(const int *m, size_t rows, size_t cols) {
    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            /* *(m + r*cols + c) es equivalente a m[r][c] sin usar indexado bidimensional */
            printf("%4d", *(m + r * cols + c));
        }
        putchar('\n');
    }
}

/* Copia matriz -> arreglo (unidimensional) usando punteros */
static void matrix_to_array(const int *m, size_t rows, size_t cols, int *out) {
    size_t n = rows * cols;
    for (size_t k = 0; k < n; ++k) {
        /* Recorremos linealmente: k = r*cols + c */
        *(out + k) = *(m + k);
    }
}

/* Bubble Sort in-place sobre el arreglo (sin usar arreglos auxiliares) */
static void bubble_sort_inplace(int *arr, size_t n) {
    if (n < 2) return;
    int swapped = 1;
    /* Bubble clásico con bandera de corte temprano */
    for (size_t i = 0; i < n - 1 && swapped; ++i) {
        swapped = 0;
        for (size_t j = 0; j < n - 1 - i; ++j) {
            int *a = arr + j;
            int *b = arr + j + 1;
            if (*a > *b) {
                int temp = *a;   /* variable temporal permitida; no es arreglo auxiliar */
                *a = *b;
                *b = temp;
                swapped = 1;
            }
        }
    }
}

/* Copia arreglo -> matriz usando punteros */
static void array_to_matrix(const int *arr, size_t rows, size_t cols, int *m) {
    size_t n = rows * cols;
    for (size_t k = 0; k < n; ++k) {
        *(m + k) = *(arr + k);
    }
}

/* Ejecuta el flujo completo para una matriz dada y la muestra antes/después */
static void process_case(const int *matrix_in, size_t rows, size_t cols, const char *title) {
    size_t n = rows * cols;

    /* Buffers de trabajo */
    int *flat = (int *)malloc(n * sizeof(int));   /* arreglo unidimensional */
    int *matrix_out = (int *)malloc(n * sizeof(int)); /* matriz reconstruida (lineal) */

    if (!flat || !matrix_out) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        free(flat);
        free(matrix_out);
        return;
    }

    printf("==== %s ====\n", title);
    printf("Matriz original (%zux%zu):\n", rows, cols);
    print_matrix(matrix_in, rows, cols);

    /* 1) Matriz -> arreglo (punteros) */
    matrix_to_array(matrix_in, rows, cols, flat);

    /* 2) Ordenar arreglo (Bubble Sort in-place, sin arreglo auxiliar) */
    bubble_sort_inplace(flat, n);

    /* 3) Arreglo -> matriz (mismas dimensiones) */
    array_to_matrix(flat, rows, cols, matrix_out);

    printf("Matriz reconstruida y ordenada de menor a mayor:\n");
    print_matrix(matrix_out, rows, cols);
    putchar('\n');

    free(flat);
    free(matrix_out);
}

int main(void) {
    /* Caso 1: 2x5 */
    const int case1[] = {
        9, 3, 7, 1, 4,
        8, 5, 2, 6, 0
    };
    process_case(case1, 2, 5, "Caso 1: 2x5");

    /* Caso 2: 3x3 */
    const int case2[] = {
        -1, 12, 5,
        7,  0,  3,
        2, -4, 10
    };
    process_case(case2, 3, 3, "Caso 2: 3x3");

    /* Caso 3: 4x2 */
    const int case3[] = {
        15,  9,
        -2,  8,
        11,  4,
        20, -7
    };
    process_case(case3, 4, 2, "Caso 3: 4x2");

    return 0;
}
