# Função de hash

> Uma função de hash transforma um dado (geralmente uma string) em
> um **número**. Esse número é usado como **índice** em um array (a
> tabela hash). Uma boa função de hash é **determinística**,
> **rápida**, e **distribui bem** as chaves.

## O que é uma função de hash

Uma **função de hash** recebe um dado (ex.: uma string) e devolve
um **número** (o hash).

**Exemplo**:

```
hash("nome")   → 42
hash("idade")  → 17
hash("cidade") → 89
```

**A propriedade fundamental**: a **mesma** chave sempre produz o
**mesmo** número.

```
hash("nome") → 42
hash("nome") → 42   (sempre)
hash("nome") → 42   (sempre)
```

**Por que isso é útil**: para buscar uma chave, você **calcula** o
hash (O(1), não precisa percorrer o array), e vai **direto** à
posição. É isso que dá o **O(1) amortizado** da hash table.

## As propriedades de uma boa função de hash

### 1. Determinística

A **mesma** chave sempre produz o **mesmo** número. Se a função
retornar números diferentes para a mesma chave, a hash table
**não funciona** (você não acha o que inseriu).

### 2. Rápida

O cálculo do hash **não pode ser caro**. Se a função for lenta, a
busca deixa de ser O(1) (o cálculo do hash domina o tempo).

### 3. Distribuída

Chaves diferentes devem produzir números **diferentes** (na
maioria das vezes). Se a função concentra as chaves em poucos
números, as colisões aumentam, e a busca fica lenta (O(n) no pior
caso).

### 4. Uniforme

As chaves devem se espalhar **uniformemente** pelo array. Se a
função "favorece" alguns buckets, esses buckets ficam com listas
longas, e a busca fica lenta.

## Exemplo: uma função de hash simples (e ruim)

```c
unsigned long hash_simples(const char *str)
{
    return (unsigned long)str[0];   /* o primeiro caractere */
}
```

**O que faz**: retorna o primeiro caractere da string.

**Problemas**:

- **Não é distribuída**: todas as strings que começam com 'a' caem
  no mesmo bucket (97). Todas as que começam com 'b' caem no 98.
- **Não é uniforme**: a maioria das strings em português começa com
  letras comuns (a, e, o, s), e essas letras concentram as chaves.
- **Ignora o resto da string**: "abc" e "abd" caem no mesmo bucket
  (mesmo primeiro caractere), mas são chaves diferentes.

**Conclusão**: uma função de hash **ruim** aumenta as colisões, e
degrada a performance.

## A função djb2

A **djb2** (criada por Dan Bernstein) é uma das funções de hash mais
usadas. É simples, rápida, e distribui bem.

```c
unsigned long hash_djb2(const char *str)
{
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + (unsigned long)c;
    return hash;
}
```

### O que faz

1. **`hash = 5381`**: o valor inicial (escolhido por Bernstein,
   porque é um número primo com boa distribuição).
2. **`while ((c = *str++))`**: percorre a string, caractere por
   caractere.
3. **`hash = ((hash << 5) + hash) + c`**: para cada caractere,
   multiplica o hash por 33 e soma o caractere.

### Por que 33

**33** é um número **primo** (relativamente), e a multiplicação por
33 é **rápida** (shift + soma). É a "mágica" do djb2.

### O shift `(hash << 5) + hash`

A expressão `(hash << 5) + hash` é o mesmo que `hash * 33`. Mas
**sem usar a multiplicação** — só shift e soma.

**O que é `hash << 5`**: o operador `<<` é o **shift left**
(deslocamento para a esquerda). Ele move os bits do número para a
esquerda, preenchendo com zeros à direita.

**Exemplo**:

```
1 << 5  = 32   (0001 → 100000)
```

**Regra**: `x << n` é o mesmo que `x * (2^n)`. Então:

- `x << 1` = `x * 2`
- `x << 2` = `x * 4`
- `x << 5` = `x * 32`

**A expressão**:

```c
(hash << 5) + hash
```

**Passo a passo**:

1. **`hash << 5`**: `hash * 32`.
2. **`(hash << 5) + hash`**: `hash * 32 + hash` = `hash * 33`.

**Então, `(hash << 5) + hash` é o mesmo que `hash * 33`.** Mas
**sem usar a multiplicação** — só shift e soma.

### Por que o shift é "rápido"

**`hash * 33`**: o processador precisa fazer uma **multiplicação**.
Em processadores modernos, leva ~3 ciclos de clock.

**`(hash << 5) + hash`**:

- **Shift**: 1 ciclo.
- **Soma**: 1 ciclo.
- **Total**: 2 ciclos.

**Por que o djb2 escreve o shift e não `hash * 33`**:

1. **Histórico**: o djb2 foi criado nos anos 1990, quando os
   compiladores **não** otimizavam `hash * 33` para shift.
   Escrever o shift **garantia** que o código fosse rápido,
   **independente** do compilador.
2. **Portabilidade**: em processadores **antigos** (ou
   **embarcados**), a multiplicação pode ser **muito** mais lenta
   que o shift. Escrever o shift garante performance em **qualquer**
   processador.
3. **Clareza**: `(hash << 5) + hash` deixa **explícito** que é
   `hash * 33` (para quem sabe que `<< 5` é `* 32`).

**Hoje em dia**: com `-O2`, o compilador **já** transforma `hash *
33` em shift. Então, **tanto faz** escrever `hash * 33` ou `(hash
<< 5) + hash`. Mas o djb2 mantém o shift por **tradição** e
**portabilidade**.

### Exemplo concreto: `hash("nome")`

```c
hash = 5381
```

**`c = 'n'`** (110 em ASCII):

```c
hash = ((5381 << 5) + 5381) + 110
     = (172192 + 5381) + 110
     = 177573 + 110
     = 177683
```

**Verificação**: `5381 * 33 = 177573`. ✅

**`c = 'o'`** (111):

```c
hash = ((177683 << 5) + 177683) + 111
     = (5685856 + 177683) + 111
     = 5863539 + 111
     = 5863650
```

**Verificação**: `177683 * 33 = 5863539`. ✅

**E assim por diante**, até o fim da string.

**Resultado**: `hash("nome") = 6385518548`.

**Para usar como índice** (array de 100 buckets):

```c
size_t index = hash_djb2("nome") % 100;   // 6385518548 % 100 = 48
```

A chave `"nome"` vai para o bucket **48**.

## Outras funções de hash

### FNV-1a

**FNV-1a** (Fowler-Noll-Vo) é outra função popular. É similar ao
djb2, mas usa um **primo** diferente (e XOR em vez de soma).

```c
unsigned long hash_fnv1a(const char *str)
{
    unsigned long hash = 2166136261u;
    while (*str) {
        hash ^= (unsigned long)*str++;
        hash *= 16777619u;
    }
    return hash;
}
```

**Vantagem**: distribui **muito** bem.
**Desvantagem**: ligeiramente mais lenta que o djb2.

### SDBM

**SDBM** é usada no banco de dados SDBM (e no Perl).

```c
unsigned long hash_sdbm(const char *str)
{
    unsigned long hash = 0;
    while (*str)
        hash = *str++ + (hash << 6) + (hash << 16) - hash;
    return hash;
}
```

**Vantagem**: boa distribuição.
**Desvantagem**: mais complexa.

### Java `String.hashCode()`

**Java** usa uma função similar ao djb2:

```c
unsigned long hash_java(const char *str)
{
    unsigned long hash = 0;
    while (*str)
        hash = 31 * hash + (unsigned long)*str++;
    return hash;
}
```

**Nota**: usa **31** em vez de 33.

## Como escolher

| Função | Vantagem | Desvantagem |
|---|---|---|
| **djb2** | Simples, rápida, boa distribuição | Nenhuma significativa |
| **FNV-1a** | Distribuição excelente | Ligeiramente mais lenta |
| **SDBM** | Boa distribuição | Mais complexa |
| **Java** | Boa distribuição | Usa 31 (não 33) |

**No `010_hash_table`**: usamos **djb2**, porque é simples, rápida, e
boa o suficiente.

## O problema das colisões

Mesmo com uma boa função de hash, **colisões** acontecem (duas
chaves diferentes caem no mesmo bucket). **Isso é inevitável** (o
array é finito, as chaves são infinitas).

**A solução**: **encadeamento** (cada bucket é uma lista ligada) ou
**endereçamento aberto** (procurar o próximo bucket livre).

**No `010_hash_table`**: usamos **encadeamento**. Ver
[hash-table.md](hash-table.md) para a explicação.

## Resumo

| Conceito | O que é |
|---|---|
| **Função de hash** | Transforma uma chave em um número (índice). |
| **Determinística** | Mesma chave → mesmo número. |
| **Distribuída** | Chaves diferentes → números diferentes (na maioria). |
| **djb2** | A função que usamos (simples, rápida, boa). |
| **`(hash << 5) + hash`** | `hash * 33` (shift + soma, mais rápido). |
| **Colisão** | Duas chaves diferentes caem no mesmo bucket. |

**Regras**:

1. **Escolha uma boa função de hash** (djb2, FNV-1a, etc.).
2. **A função deve ser determinística** (mesma chave → mesmo
   número).
3. **A função deve ser rápida** (não pode dominar o tempo).
4. **A função deve distribuir bem** (evitar colisões).
5. **Resolva colisões** com encadeamento (ou endereçamento aberto).

## Onde isso aparece no CCS

- **`010_hash_table`**: a função djb2.
- **Futuro**: o parser do CCS BASIC vai usar uma hash table (com
  djb2 ou FNV-1a) para a tabela de símbolos.

## Leitura recomendada

- djb2 (Wikipedia):
  <https://en.wikipedia.org/wiki/Daniel_J._Bernstein>
- FNV-1a (Wikipedia):
  <https://en.wikipedia.org/wiki/Fowler%E2%80%93Noll%E2%80%93Vo_hash_function>
- Hash function (Wikipedia):
  <https://en.wikipedia.org/wiki/Hash_function>
- *Introduction to Algorithms*, Cormen et al. — capítulo 11
  (hash tables).

---

arataca89@gmail.com

Aulas de programação
