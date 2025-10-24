/* 
 * ejercicio2.c

 * Ejercicio 2: Reemplazo de palabras leyendo palabra por palabra, 
 * usando signos de puntuación/espacios como separadores.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define WORD_BUF 1024

/* Devuelve 1 si el carácter pertenece a una "palabra" (letra o dígito). */
static int is_word_char(int ch) {
    return isalnum((unsigned char)ch);
}

/* Construye el nombre de salida con sufijo "_mod.txt".
   input_path: "ruta/entrada.txt" -> out_path: "ruta/entrada_mod.txt" */
static void build_output_path(const char *input_path, char out_path[], size_t out_sz) {
    /* Extrae base sin la extensión final (si la hay) */
    const char *slash = strrchr(input_path, '/');
    const char *base = slash ? slash + 1 : input_path;

    /* Copia el directorio (si existía) en out_path */
    size_t dir_len = base - input_path; /* 0 si no había '/' */
    if (dir_len >= out_sz) dir_len = out_sz - 1;
    memcpy(out_path, input_path, dir_len);
    out_path[dir_len] = '\0';

    /* Separa base y extensión */
    char name[PATH_MAX];
    strncpy(name, base, sizeof(name) - 1);
    name[sizeof(name) - 1] = '\0';

    char *dot = strrchr(name, '.');
    if (dot && dot != name) {
        *dot = '\0'; /* corta la extensión */
    }

    /* Ensambla: <dir><name>_mod.txt */
    char tail[PATH_MAX];
    snprintf(tail, sizeof(tail), "%s_mod.txt", name);

    /* Concatena al directorio */
    strncat(out_path, tail, out_sz - strlen(out_path) - 1);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr,
            "Uso: %s <input.txt> <palabra_a_buscar> <reemplazo>\n", argv[0]);
        return 1;
    }

    const char *in_path = argv[1];
    const char *target  = argv[2];
    const char *repl    = argv[3];

    if (target[0] == '\0') {
        fprintf(stderr, "Error: la palabra a buscar no puede ser vacía.\n");
        return 1;
    }

    FILE *in = fopen(in_path, "r");
    if (!in) {
        perror("No se pudo abrir archivo de entrada");
        return 1;
    }

    char out_path[PATH_MAX];
    build_output_path(in_path, out_path, sizeof(out_path));

    FILE *out = fopen(out_path, "w");
    if (!out) {
        perror("No se pudo crear archivo de salida");
        fclose(in);
        return 1;
    }

    char word[WORD_BUF];
    size_t wlen = 0;

    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (is_word_char(ch)) {
            /* Acumula caracteres de la palabra */
            if (wlen + 1 < sizeof(word)) {
                word[wlen++] = (char)ch;
            } else {
               
                word[wlen] = '\0';
                /* Comparación case-sensitive */
                if (strcmp(word, target) == 0) {
                    fputs(repl, out);
                } else {
                    fputs(word, out);
                }
                wlen = 0;
                
                fputc(ch, out);
            }
        } else {
            /* Terminó una palabra (si había) y luego escribimos el separador  */
            if (wlen > 0) {
                word[wlen] = '\0';
                if (strcmp(word, target) == 0) {
                    fputs(repl, out);
                } else {
                    fputs(word, out);
                }
                wlen = 0;
            }
            /* Escribe el separador/puntuación/espacio exactamente como estaba */
            fputc(ch, out);
        }
    }

    /* Si el archivo termina justo después de una palabra, vacíala */
    if (wlen > 0) {
        word[wlen] = '\0';
        if (strcmp(word, target) == 0) {
            fputs(repl, out);
        } else {
            fputs(word, out);
        }
    }

    fclose(in);
    fclose(out);

    printf("Procesado OK. Salida: %s\n", out_path);
    return 0;
}
