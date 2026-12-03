#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

/* Entrada da tabela (par chave-valor). */
typedef struct Entry {
    char *key;
    char *value;
    struct Entry *next;
} Entry;

/* Tabela hash. */
typedef struct {
    Entry **buckets;   /* array de ponteiros para Entry */
    size_t size;       /* número de buckets */
    size_t count;      /* número de entradas */
} HashTable;

/* Cria uma tabela hash com `size` buckets.
 * Retorna a tabela, ou NULL em erro de alocação. */
HashTable *hash_table_create(size_t size);

/* Libera a tabela (e todas as entradas). */
void hash_table_free(HashTable *ht);

/* Insere (ou atualiza) o par (key, value).
 * Retorna 0 em sucesso, -1 em erro. */
int hash_table_put(HashTable *ht, const char *key, const char *value);

/* Busca o valor associado a `key`.
 * Retorna o valor, ou NULL se não encontrado. */
const char *hash_table_get(const HashTable *ht, const char *key);

/* Remove a entrada com `key`.
 * Retorna 1 se removeu, 0 se não encontrou. */
int hash_table_remove(HashTable *ht, const char *key);

/* Imprime todas as entradas (para debug). */
void hash_table_print(const HashTable *ht);

#endif /* HASH_TABLE_H */