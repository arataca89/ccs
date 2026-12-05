#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"

#define LINE_MAX 1024

static void print_help(const char *prog)
{
    printf(
        "Uso: %s ARQUIVO\n"
        "     %s -h\n"
        "\n"
        "Le ARQUIVO (codigo BASIC) e imprime os tokens.\n"
        "Sem ARQUIVO, le de stdin.\n"
        "\n"
        "Opcoes:\n"
        "  -h    mostra esta ajuda e sai\n"
        "\n"
        "Exemplos:\n"
        "  %s programa.bas\n"
        "  type programa.bas | %s\n",
        prog, prog, prog, prog
    );
}

/* Le todo o conteudo de `f` e retorna como string alocada.
 * Retorna NULL em erro. */
static char *read_all(FILE *f)
{
    size_t cap = 4096;
    size_t len = 0;
    char *buf = malloc(cap);
    if (!buf)
        return NULL;

    size_t n;
    while ((n = fread(buf + len, 1, cap - len - 1, f)) > 0) {
        len += n;
        if (len + 1 >= cap) {
            size_t new_cap = cap * 2;
            char *tmp = realloc(buf, new_cap);
            if (!tmp) {
                free(buf);
                return NULL;
            }
            buf = tmp;
            cap = new_cap;
        }
    }

    if (ferror(f)) {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    return buf;
}

int main(int argc, char **argv)
{
    const char *path = NULL;

    /* Parsing de flags. */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_help(argv[0]);
            return 0;
        }
        else if (argv[i][0] != '-') {
            path = argv[i];
        }
        else {
            fprintf(stderr, "%s: argumento invalido: '%s'\n",
                    argv[0], argv[i]);
            fprintf(stderr, "Tente '%s -h' para ajuda.\n", argv[0]);
            return 1;
        }
    }

    /* Abre o arquivo (ou usa stdin). */
    FILE *in;
    int is_stdin = (path == NULL);

    if (is_stdin) {
        in = stdin;
    } else {
        in = fopen(path, "rb");
        if (!in) {
            fprintf(stderr, "%s: %s: nao foi possivel abrir\n",
                    argv[0], path);
            return 1;
        }
    }

    /* Le o conteudo. */
    char *source = read_all(in);
    int had_io_error = ferror(in);   
    if (!is_stdin)
        fclose(in);

    if (!source) {
         if (had_io_error)
            fprintf(stderr, "%s: erro de I/O ao ler o arquivo\n", argv[0]);
        else
            fprintf(stderr, "%s: erro ao ler o arquivo (fora de memoria?)\n", argv[0]);
        return 1;
    }

    /* Tokeniza. */
    TokenList tokens;
    token_list_init(&tokens);

    if (tokenize(source, &tokens) != 0) {
        fprintf(stderr, "%s: erro de tokenizacao\n", argv[0]);
        free(source);
        token_list_free(&tokens);
        return 1;
    }

    /* Imprime os tokens. */
    for (size_t i = 0; i < tokens.count; i++)
        token_print(&tokens.items[i]);

    /* Libera. */
    token_list_free(&tokens);
    free(source);

    return 0;
}