# Explicação detalhada do hash_table

Explicação **linha por linha** do `hash_table.c` e do `main.c`, para
quem está começando em C e quer entender **o que cada linha faz** e
**por quê**. Não substitui o `notes.md` (que é sobre decisões e
bugs); aqui o foco é **didático**.

## Visão geral

A hash table mapeia chaves a valores. Para isso, usa:

1. **Função de hash**: transforma a chave em um número (índice).
2. **Buckets**: um array de posições. Cada posição é uma lista
   ligada (encadeamento).
3. **Encadeamento**: se duas chaves caem no mesmo bucket (colisão),
   elas ficam na mesma lista.

**Estrutura**:

- `hash_table.c`: a lógica (função de hash, `create`, `free`,
  `put`, `get`, `remove`, `print`).
- `main.c`: a CLI (parsing de comandos, loop).

## `hash_table.c`

### Include

```c
#include "hash_table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
```

**`"hash_table.h"`**: o header do módulo (com as structs e os
protótipos).

**`<stdio.h>`**: para `printf` (no `hash_table_print`).

**`<stdlib.h>`**: para `malloc`, `free`.

**`<string.h>`**: para `strlen`, `strcmp`, `strdup` (ou `memcpy`).

### `hash_djb2`

```c
static unsigned long hash_djb2(const char *str)
{
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + (unsigned long)c;
    return hash;
}
```

**O que faz**: calcula o hash da string (djb2).

**`static`**: helper interno (não está no `.h`).

**`unsigned long`**: o tipo do hash (pode ser grande).

**`5381`**: o valor inicial (escolhido por Dan Bernstein).

**`while ((c = *str++))`**: percorre a string. O `*str++` lê o
caractere e avança o ponteiro. O `while` termina no `'\0'`.

**`((hash << 5) + hash) + (unsigned long)c`**: `hash * 33 + c`.
**Ver `docs/hash-function.md`** para a explicação do shift.

### `bucket_index`

```c
static size_t bucket_index(const HashTable *ht, const char *key)
{
    return (size_t)(hash_djb2(key) % ht->size);
}
```

**O que faz**: calcula o índice do bucket (0 a `size - 1`).

**`% ht->size`**: o módulo garante que o índice está no intervalo.

**`(size_t)`**: o `hash_djb2` retorna `unsigned long`, e o `%`
retorna `unsigned long`. O cast para `size_t` evita warning.

### `hash_table_create`

```c
HashTable *hash_table_create(size_t size)
{
    if (size == 0)
        return NULL;

    HashTable *ht = malloc(sizeof *ht);
    if (!ht)
        return NULL;

    ht->buckets = malloc(size * sizeof(Entry *));
    if (!ht->buckets) {
        free(ht);
        return NULL;
    }

    for (size_t i = 0; i < size; i++)
        ht->buckets[i] = NULL;

    ht->size = size;
    ht->count = 0;

    return ht;
}
```

**O que faz**: cria uma tabela com `size` buckets.

**`if (size == 0) return NULL`**: uma tabela com 0 buckets é
inválida (o `% 0` daria divisão por zero).

**`malloc(sizeof *ht)`**: aloca a struct `HashTable`.

**`malloc(size * sizeof(Entry *))`**: aloca o array de buckets
(array de ponteiros para `Entry`).

**`for (i = 0; i < size; i++) ht->buckets[i] = NULL`**: inicializa
todos os buckets como vazios.

**Tratamento de erro**: se qualquer `malloc` falhar, libera o que
já foi alocado e retorna `NULL`.

### `hash_table_free`

```c
void hash_table_free(HashTable *ht)
{
    if (!ht)
        return;

    for (size_t i = 0; i < ht->size; i++) {
        Entry *e = ht->buckets[i];
        while (e != NULL) {
            Entry *next = e->next;
            free(e->key);
            free(e->value);
            free(e);
            e = next;
        }
    }

    free(ht->buckets);
    free(ht);
}
```

**O que faz**: libera a tabela (e todas as entradas).

**O loop externo** percorre os buckets.

**O loop interno** percorre a lista ligada de cada bucket.

**`Entry *next = e->next`**: salva o próximo **antes** de
`free(e)` (senão, use-after-free). Ver `004_linked_list`.

**`free(e->key)`, `free(e->value)`, `free(e)`**: libera a chave
(strdup), o valor (strdup), e a Entry.

**`free(ht->buckets)`, `free(ht)`**: libera o array de buckets e a
struct.

### `find_entry`

```c
static Entry *find_entry(const HashTable *ht, const char *key)
{
    size_t idx = bucket_index(ht, key);
    Entry *e = ht->buckets[idx];
    while (e != NULL) {
        if (strcmp(e->key, key) == 0)
            return e;
        e = e->next;
    }
    return NULL;
}
```

**O que faz**: busca a `Entry` com a chave no bucket.

**`bucket_index`**: calcula o índice.

**`while (e != NULL)`**: percorre a lista ligada do bucket.

**`strcmp(e->key, key) == 0`**: compara as strings. **Não** use
`==` (compara ponteiros, não conteúdo).

**Retorno**: a `Entry` (se achou), ou `NULL`.

### `hash_table_put`

```c
int hash_table_put(HashTable *ht, const char *key, const char *value)
{
    if (!ht || !key || !value)
        return -1;

    Entry *existing = find_entry(ht, key);
    if (existing) {
        char *new_value = strdup(value);
        if (!new_value)
            return -1;
        free(existing->value);
        existing->value = new_value;
        return 0;
    }

    Entry *e = malloc(sizeof *e);
    if (!e)
        return -1;

    e->key = strdup(key);
    if (!e->key) {
        free(e);
        return -1;
    }

    e->value = strdup(value);
    if (!e->value) {
        free(e->key);
        free(e);
        return -1;
    }

    size_t idx = bucket_index(ht, key);
    e->next = ht->buckets[idx];
    ht->buckets[idx] = e;
    ht->count++;

    return 0;
}
```

**O que faz**: insere (ou atualiza) o par (key, value).

**Se a chave já existe** (`existing`): atualiza o valor (com
`strdup`, e libera o valor antigo).

**Se a chave não existe**: cria uma nova `Entry`, com `strdup` da
chave e do valor.

**`e->next = ht->buckets[idx]; ht->buckets[idx] = e;`**: insere no
**início** da lista (mais simples que inserir no fim).

**Tratamento de erro**: se qualquer `strdup` falhar, libera o que
já foi alocado e retorna `-1`.

### `hash_table_get`

```c
const char *hash_table_get(const HashTable *ht, const char *key)
{
    if (!ht || !key)
        return NULL;

    Entry *e = find_entry(ht, key);
    return e ? e->value : NULL;
}
```

**O que faz**: busca o valor associado à chave.

**`find_entry`**: busca a `Entry`.

**`return e ? e->value : NULL`**: se achou, retorna o valor; senão,
`NULL`.

**Retorno `const char *`**: o chamador **não** deve modificar nem
liberar o valor (a tabela é a dona).

### `hash_table_remove`

```c
int hash_table_remove(HashTable *ht, const char *key)
{
    if (!ht || !key)
        return 0;

    size_t idx = bucket_index(ht, key);
    Entry **pp = &ht->buckets[idx];

    while (*pp != NULL) {
        if (strcmp((*pp)->key, key) == 0) {
            Entry *victim = *pp;
            *pp = victim->next;
            free(victim->key);
            free(victim->value);
            free(victim);
            ht->count--;
            return 1;
        }
        pp = &(*pp)->next;
    }

    return 0;
}
```

**O que faz**: remove a entrada com a chave.

**`Entry **pp`**: ponteiro para o ponteiro do nó atual (o mesmo
padrão do `004_linked_list`). **Por que**: evita o caso especial
"remover a cabeça".

**`*pp = victim->next`**: "pula" o nó removido.

**`free(victim->key)`, `free(victim->value)`, `free(victim)`**:
libera a chave, o valor, e a Entry.

**`ht->count--`**: decrementa o contador.

**Retorno**: 1 (removeu) ou 0 (não encontrou).

### `hash_table_print`

```c
void hash_table_print(const HashTable *ht)
{
    if (!ht)
        return;

    printf("HashTable: %zu buckets, %zu entradas\n", ht->size, ht->count);

    for (size_t i = 0; i < ht->size; i++) {
        Entry *e = ht->buckets[i];
        if (e) {
            printf("  buckets[%zu]:\n", i);
            while (e != NULL) {
                printf("    \"%s\" => \"%s\"\n", e->key, e->value);
                e = e->next;
            }
        }
    }
}
```

**O que faz**: imprime todas as entradas (para debug).

**`%zu`**: o especificador para `size_t`.

**O loop** percorre os buckets, e imprime só os que têm entradas.

## `main.c`

### Includes

```c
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
```

**`<io.h>`/`<unistd.h>`**: para `isatty`/`fileno` (detectar se o
`stdin` é um terminal).

**`#ifdef _WIN32`**: no Windows, `isatty` é `_isatty`, e `fileno`
é `_fileno`.

**`LINE_MAX 1024`**: o tamanho máximo de uma linha de comando.

### `print_help`

```c
static void print_help(const char *prog)
{
    printf(
        "Uso: %s [OPCOES]\n"
        ...
    );
}
```

**O que faz**: imprime o help.

### `strip_newline`

```c
static void strip_newline(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r'))
        s[--len] = '\0';
}
```

**O que faz**: remove o `\n` e o `\r` do final da linha (do
`fgets`).

**O loop**: recua o `len` enquanto o último caractere for `\n` ou
`\r`, e substitui por `'\0'`.

### `main`

```c
int main(int argc, char **argv)
{
    size_t size = 100;

    /* Parsing de flags. */
    for (int i = 1; i < argc; i++) { ... }

    HashTable *ht = hash_table_create(size);
    if (!ht) { ... }

    int interactive = isatty(fileno(stdin));

    char line[LINE_MAX];

    while (1) {
        if (interactive) {
            printf("> ");
            fflush(stdout);
        }

        if (fgets(line, sizeof line, stdin) == NULL)
            break;

        strip_newline(line);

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
        if (strcmp(cmd, "put") == 0) { ... }
        else if (strcmp(cmd, "get") == 0) { ... }
        ...
    }

    hash_table_free(ht);
    return 0;
}
```

**O que faz**: o loop de comandos.

**`int interactive = isatty(fileno(stdin))`**: detecta se o
`stdin` é um terminal.

**`if (interactive) { printf("> "); fflush(stdout); }`**: imprime o
prompt (só no modo interativo).

**`fgets(line, sizeof line, stdin)`**: lê uma linha (até
`LINE_MAX - 1` caracteres).

**`strip_newline(line)`**: remove o `\n`/`\r` do final.

**`if (line[0] == '\0' || line[0] == '#') continue`**: ignora
linha vazia e comentário.

**O parsing**: separa o comando em até três partes (comando, arg1,
arg2), usando `strchr` para achar os espaços.

**O despacho**: `strcmp` para cada comando.

**`hash_table_free(ht)`**: libera a tabela no final.

## Resumo

- **`hash_table.c`**: a lógica (função de hash, encadeamento,
  `malloc`/`free`).
- **`main.c`**: a CLI (parsing de comandos, loop, prompt).
- **`hash_djb2`**: a função de hash.
- **`bucket_index`**: calcula o índice.
- **`find_entry`**: busca a Entry no bucket.
- **`hash_table_put`**: insere (ou atualiza).
- **`hash_table_get`**: busca o valor.
- **`hash_table_remove`**: remove a entrada.
- **`hash_table_print`**: imprime a tabela.
- **Prompt `> `**: só no modo interativo, com `fflush(stdout)`.

---

arataca89@gmail.com

Aulas de programação
