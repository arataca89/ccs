#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hash_table.h"

#ifdef _WIN32
#include <io.h>
#define isatty _isatty
#define fileno _fileno
#else
#include <unistd.h>
#endif

#define LINE_MAX 1024

static void print_help(const char *prog)
{
    printf(
        "Uso: %s [OPCOES]\n"
        "     %s -h\n"
        "\n"
        "Tabela hash com chaves e valores string. Le comandos de\n"
        "stdin, um por linha. A tabela persiste durante a sessao.\n"
        "\n"
        "Opcoes:\n"
        "  -s N  tamanho inicial da tabela (padrao: 100)\n"
        "  -h    mostra esta ajuda e sai\n"
        "\n"
        "Comandos (um por linha):\n"
        "  put CHAVE VALOR   insere (ou atualiza) o par\n"
        "  get CHAVE         busca o valor\n"
        "  remove CHAVE      remove a entrada\n"
        "  print             imprime a tabela (para debug)\n"
        "  count             imprime o numero de entradas\n"
        "  free              libera a tabela (e recria uma vazia)\n"
        "  help              mostra esta ajuda\n"
        "  quit              sai do programa\n"
        "\n"
        "Linhas em branco e linhas comecando com '#' sao ignoradas.\n"
        "\n"
        "Exemplos:\n"
        "  %s\n"
        "  > put nome Joao\n"
        "  > put idade 42\n"
        "  > get nome\n"
        "  Joao\n"
        "  > print\n"
        "  > quit\n",
        prog, prog, prog
    );
}

/* Remove o '\n' e o '\r' do final da linha. */
static void strip_newline(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r'))
        s[--len] = '\0';
}

int main(int argc, char **argv)
{
    size_t size = 100;

    /* Parsing de flags. */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_help(argv[0]);
            return 0;
        }
        else if (strcmp(argv[i], "-s") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "%s: -s requer um numero\n", argv[0]);
                return 1;
            }
            char *end;
            long v = strtol(argv[i], &end, 10);
            if (*end != '\0' || end == argv[i] || v <= 0) {
                fprintf(stderr, "%s: -s: numero invalido\n", argv[0]);
                return 1;
            }
            size = (size_t)v;
        }
        else {
            fprintf(stderr, "%s: argumento invalido: '%s'\n", argv[0], argv[i]);
            fprintf(stderr, "Tente '%s -h' para ajuda.\n", argv[0]);
            return 1;
        }
    }

    /* Cria a tabela. */
    HashTable *ht = hash_table_create(size);
    if (!ht) {
        fprintf(stderr, "%s: erro de alocacao\n", argv[0]);
        return 1;
    }

    int interactive = isatty(fileno(stdin));

    char line[LINE_MAX];

    /* Loop de comandos. */
    while (1) {
        if (interactive) {
            printf("> ");
            fflush(stdout);
        }

        if (fgets(line, sizeof line, stdin) == NULL)
            break;

        strip_newline(line);

        /* Ignora linha vazia e comentário. */
        if (line[0] == '\0' || line[0] == '#')
            continue;

        /* Separa o comando. */
        char *cmd = line;
        char *arg1 = NULL;
        char *arg2 = NULL;

        char *space = strchr(line, ' ');
        if (space) {
            *space = '\0';
            arg1 = space + 1;
            while (*arg1 == ' ')
                arg1++;

            char *space2 = strchr(arg1, ' ');
            if (space2) {
                *space2 = '\0';
                arg2 = space2 + 1;
                while (*arg2 == ' ')
                    arg2++;
            }
        }

        /* Despacha o comando. */
        if (strcmp(cmd, "put") == 0) {
            if (!arg1 || !arg2) {
                fprintf(stderr, "hash_table: put requer chave e valor\n");
                continue;
            }
            if (hash_table_put(ht, arg1, arg2) != 0)
                fprintf(stderr, "hash_table: erro ao inserir\n");
        }
        else if (strcmp(cmd, "get") == 0) {
            if (!arg1) {
                fprintf(stderr, "hash_table: get requer chave\n");
                continue;
            }
            const char *value = hash_table_get(ht, arg1);
            if (value)
                printf("%s\n", value);
            else
                printf("(nao encontrado)\n");
        }
        else if (strcmp(cmd, "remove") == 0) {
            if (!arg1) {
                fprintf(stderr, "hash_table: remove requer chave\n");
                continue;
            }
            if (hash_table_remove(ht, arg1))
                printf("removido: %s\n", arg1);
            else
                printf("nao encontrado: %s\n", arg1);
        }
        else if (strcmp(cmd, "print") == 0) {
            hash_table_print(ht);
        }
        else if (strcmp(cmd, "count") == 0) {
            printf("%zu\n", ht->count);
        }
        else if (strcmp(cmd, "free") == 0) {
            hash_table_free(ht);
            ht = hash_table_create(size);
            if (!ht) {
                fprintf(stderr, "%s: erro ao recriar a tabela\n", argv[0]);
                return 1;
            }
            printf("tabela liberada\n");
        }
        else if (strcmp(cmd, "help") == 0) {
            print_help(argv[0]);
        }
        else if (strcmp(cmd, "quit") == 0) {
            break;
        }
        else {
            fprintf(stderr, "hash_table: comando desconhecido: '%s'\n", cmd);
            fprintf(stderr, "Tente 'help' para ajuda.\n");
        }
    }

    hash_table_free(ht);
    return 0;
}
