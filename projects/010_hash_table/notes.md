# Notas de implementação — 010_hash_table

Registro do raciocínio por trás do código. Não é tutorial: é o
"porquê" das decisões, incluindo os tropeços.

## Por que hash table?

A hash table é uma das estruturas de dados mais usadas na prática.
Ela mapeia chaves a valores com acesso **O(1) amortizado** (tempo
constante, independente do número de elementos).

**Por que escolhemos**:

1. **Didático**: ensina função de hash, colisões, encadeamento,
   `malloc`/`free` estruturados.
2. **Útil**: hash tables estão em todo lugar (bancos de dados,
   compiladores, caches).
3. **Composição**: reutiliza o conceito de lista ligada (do
   `004_linked_list`), mostrando que um projeto pode usar o
   conceito de outro.
4. **Prepara o CCS BASIC**: o parser do BASIC vai precisar de uma
   tabela de símbolos (que é uma hash table).

## Decisões de arquitetura

### Encadeamento (lista ligada em cada bucket)

**Decisão**: usar **encadeamento** (cada bucket é uma lista
ligada). É mais simples que **endereçamento aberto** (que precisa
de probing).

**Por que não reutilizar o `004_linked_list`**: o `004_linked_list`
é uma lista de `int`, e a hash table precisa de uma lista de
**pares (chave, valor)**. Implementamos uma **lista ligada
própria** (dentro do `hash_table.c`), com `struct Entry { char
*key; char *value; struct Entry *next; }`.

**Por que não transformar o `004` em biblioteca**: o `004` é um
projeto **independente** (não é uma biblioteca). Transformá-lo em
biblioteca fugiria do escopo. O `notes.md` registra a decisão.

### Função de hash djb2

**Decisão**: usar **djb2** (criada por Dan Bernstein), que é
simples e boa:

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

**Por que djb2**: é **simples** (4 linhas), **rápida**, e
**distribui bem** as chaves. É uma das funções de hash mais usadas.

**Ver `docs/hash-function.md`** para a explicação do shift
(`(hash << 5) + hash`).

### Tamanho fixo (sem redimensionamento)

**Decisão**: o tamanho da tabela é **fixo** (definido na criação,
com `-s N`, padrão 100). **Sem redimensionamento** (rehash).

**Por que fixo**: mais simples. O redimensionamento (rehash) é uma
otimização que fica para depois.

**Limitação**: se o número de entradas for muito maior que o
tamanho da tabela, as listas ficam longas, e o acesso deixa de ser
O(1) (vira O(n) no pior caso). O `notes.md` registra.

### Chaves e valores como `char *` (com `strdup`)

**Decisão**: chaves e valores são **strings** (`char *`). O `put`
faz `strdup` (copia) da chave e do valor. O `free` libera as
cópias.

**Por que `strdup`**: para a tabela ser **independente** das
strings originais (o chamador pode liberar as strings depois do
`put`).

### `LINE_MAX` = 1024

**Decisão**: o tamanho máximo de uma linha de comando é **1024**
(1 KB).

**Por que 1024**: é uma **potência de 2** (`2^10`), "grande o
suficiente" (comandos são curtos), "pequeno o suficiente" (1 KB é
desprezível), e é uma **convenção** (muitos programas usam 1024
ou 4096).

**Limitação**: se a linha for maior que 1023 caracteres, o `fgets`
trunca, e o resto fica no buffer. O `notes.md` registra.

### Prompt `> ` (só no modo interativo)

**Decisão**: o prompt `> ` aparece **só no modo interativo**
(quando o `stdin` é um terminal). No modo batch (`< arquivo`), o
prompt **não** aparece.

**Por que**: no modo interativo, o usuário precisa saber que o
programa está esperando. No modo batch, o prompt poluiria a saída
(os testes quebrariam).

**Como funciona**: o `main` usa `isatty(fileno(stdin))` para
detectar se o `stdin` é um terminal.

**Ver `docs/non-blocking-input.md`** (para a explicação do
`isatty`) e `004_linked_list` (que usa o mesmo padrão).

### Parsing de comandos (sem aspas)

**Decisão**: o parsing **não** lida com **aspas** (se o valor tem
espaços, ex.: `put nome "João Silva"`, o `arg2` será `"João`, e o
`Silva"` será perdido).

**Por que**: é uma **simplificação** (o parsing com aspas é mais
complexo). Para o escopo do `010_hash_table`, é suficiente.

**Limitação**: o usuário não pode usar valores com espaços. O
`notes.md` registra.

## Lições gerais deste projeto

1. **Hash table**: mapeia chaves a valores com acesso O(1)
   amortizado. Usa função de hash, buckets, e encadeamento.
2. **Função de hash djb2**: simples, rápida, boa distribuição. O
   shift `(hash << 5) + hash` é `hash * 33`.
3. **Colisões**: duas chaves diferentes podem cair no mesmo
   bucket. O encadeamento (lista ligada) resolve.
4. **`strdup`**: copia as strings, para a tabela ser independente.
5. **`malloc`/`free`**: alocar e liberar os buckets e as entradas.
6. **`LINE_MAX` = 1024**: tamanho máximo de uma linha de comando
   (escolha pragmática).
7. **Prompt `> `**: só no modo interativo, com `fflush(stdout)`.
8. **`isatty`/`fileno`**: detectar modo interativo vs. batch.
9. **Parsing sem aspas**: simplificação (valores não podem ter
   espaços).
10. **`const`**: em parâmetros que a função não modifica (ex.:
    `hash_table_get` retorna `const char *`).

---

arataca89@gmail.com

Aulas de programação
