#include "hash_table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Função de hash djb2 (Dan Bernstein).
 * Simples, rápida, e com boa distribuição.
 * Ver docs/hash-function.md para a explicação. */
static unsigned long hash_djb2(const char *str)
{
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + (unsigned long)c;   /* hash * 33 + c */
    return hash;
}

/* Calcula o índice do bucket para a chave. */
static size_t bucket_index(const HashTable *ht, const char *key)
{
    return (size_t)(hash_djb2(key) % ht->size);
}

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

/* Busca a Entry com `key` no bucket. Retorna a Entry, ou NULL. */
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

int hash_table_put(HashTable *ht, const char *key, const char *value)
{
    if (!ht || !key || !value)
        return -1;

    /* Se a chave já existe, atualiza o valor. */
    Entry *existing = find_entry(ht, key);
    if (existing) {
        char *new_value = strdup(value);
        if (!new_value)
            return -1;
        free(existing->value);
        existing->value = new_value;
        return 0;
    }

    /* Cria uma nova Entry. */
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

    /* Insere no início do bucket (mais simples). */
    size_t idx = bucket_index(ht, key);
    e->next = ht->buckets[idx];
    ht->buckets[idx] = e;
    ht->count++;

    return 0;
}

const char *hash_table_get(const HashTable *ht, const char *key)
{
    if (!ht || !key)
        return NULL;

    Entry *e = find_entry(ht, key);
    return e ? e->value : NULL;
}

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