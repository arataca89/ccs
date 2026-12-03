# Tabela hash

> Uma tabela hash (hash table) é uma estrutura de dados que mapeia
> **chaves** a **valores**, com acesso **O(1) amortizado** (tempo
> constante, independente do número de elementos). É uma das
> estruturas mais usadas na prática.

## O problema: buscar em uma lista é lento

Imagine que você tem uma **lista** de 1.000.000 de contatos
(nome → telefone), e quer buscar o telefone de "João". Com uma
lista ligada (ou um array não ordenado), você precisa **percorrer**
a lista até achar "João". No pior caso, 1.000.000 de comparações.
**O(n)**.

Com uma **hash table**, a busca é **O(1)**: você calcula o hash de
"João", vai **direto** à posição, e acha o telefone. **Uma**
operação (ou poucas), independente do número de contatos.

**A diferença é enorme**: 1.000.000 de comparações vs. 1.

## O que é uma tabela hash

Uma **tabela hash** é um **array** de **buckets** (posições). Cada
bucket guarda um ou mais **pares (chave, valor)**.

**A ideia central**:

1. **Função de hash**: transforma a chave em um **número** (o
   índice do bucket).
2. **Bucket**: o número é o índice no array. O par (chave, valor)
   é guardado no bucket.
3. **Busca**: calcula o hash da chave, vai ao bucket, e procura o
   par.

**Visualização** (tabela com 10 buckets):

```
buckets[0] → NULL
buckets[1] → ["nome", "João"]
buckets[2] → NULL
buckets[3] → ["idade", "42"]
buckets[4] → NULL
...
buckets[7] → ["cidade", "Recife"]
...
```

**Para buscar "nome"**:

1. `hash("nome")` → 1.
2. Vai ao `buckets[1]`.
3. Acha `["nome", "João"]` → retorna `"João"`.

## O problema das colisões

A função de hash transforma uma chave (que pode ser **infinita**)
em um número (que é **finito**, o tamanho do array). Então, **duas
chaves diferentes** podem produzir o **mesmo** número. Isso é uma
**colisão**.

**Exemplo**:

```
hash("nome")  → 1
hash("senha") → 1   (colisão!)
```

**Colisão é inevitável** (o array é finito, as chaves são
infinitas). A solução é o **encadeamento**: cada bucket é uma
**lista ligada** de pares, não um par só.

**Visualização** (com encadeamento):

```
buckets[1] → ["nome", "João"] → ["senha", "1234"] → NULL
```

**Para buscar "senha"**:

1. `hash("senha")` → 1.
2. Vai ao `buckets[1]`.
3. Percorre a lista: `["nome", "João"]` (não é) → `["senha",
   "1234"]` (achou!) → retorna `"1234"`.

**O encadeamento resolve a colisão**: os pares **coexistem** na
lista, e a busca percorre a lista até achar a chave certa.

## As operações

### `put(chave, valor)`

1. Calcula `hash(chave) % tamanho` → índice.
2. Vai ao bucket.
3. Se a chave já existe na lista, **atualiza** o valor.
4. Se não existe, **insere** um novo par no início da lista.

**Complexidade**: O(1) amortizado (o cálculo do hash é O(tamanho da
chave), e a inserção é O(1); a busca na lista é O(1) em média, mas
O(n) no pior caso).

### `get(chave)`

1. Calcula `hash(chave) % tamanho` → índice.
2. Vai ao bucket.
3. Percorre a lista, comparando as chaves.
4. Se achar, retorna o valor.
5. Se não achar, retorna `NULL` (ou um valor padrão).

**Complexidade**: O(1) amortizado (em média). No pior caso (todas
as chaves no mesmo bucket), O(n).

### `remove(chave)`

1. Calcula `hash(chave) % tamanho` → índice.
2. Vai ao bucket.
3. Percorre a lista, e remove o par com a chave.

**Complexidade**: O(1) amortizado (em média).

## O fator de carga

**Fator de carga** (load factor) é a razão entre o número de
entradas e o número de buckets:

```
fator = count / size
```

**Exemplo**: 50 entradas em 100 buckets → fator 0.5.

**O que acontece quando o fator cresce**:

- **Fator baixo** (ex.: 0.1): poucas colisões, listas curtas, busca
  rápida.
- **Fator alto** (ex.: 2.0): muitas colisões, listas longas, busca
  lenta (O(n) no pior caso).

**A solução**: **redimensionar** (rehash) quando o fator passa de
um limite (ex.: 0.75). O redimensionamento cria uma tabela **maior**
(ex.: o dobro), e **reinsere** todas as entradas (recalculando os
hashes).

**No `010_hash_table`**: **não** fazemos redimensionamento (fica
para um upgrade). O `notes.md` registra.

## Onde as tabelas hash são usadas na vida real

### Bancos de dados

Os **índices** de bancos de dados usam hash tables (ou B-trees)
para buscar registros rapidamente. Ex.: `SELECT * FROM usuarios
WHERE email = 'joao@example.com'`.

### Compiladores e interpretadores

A **tabela de símbolos** (variáveis, funções, tipos) é uma hash
table. Ex.: o compilador precisa saber que `x` é uma variável
inteira, e `printf` é uma função.

### Caches

**Caches** (ex.: cache de URL → conteúdo, cache de chave → valor)
usam hash tables. Ex.: o navegador guarda páginas visitadas.

### Roteadores

A **tabela de rotas** (IP → interface) é uma hash table (ou
trie). Ex.: o roteador precisa saber para onde mandar o pacote.

### Dicionários

**Dicionários** (palavra → definição) usam hash tables. Ex.: o
`dict` do Python, o `HashMap` do Java.

### Linguagens de programação

- **Python**: `dict` (hash table).
- **Java**: `HashMap` (hash table).
- **C++**: `std::unordered_map` (hash table).
- **Go**: `map` (hash table).
- **JavaScript**: `Object` e `Map` (hash table).

### Sistemas operacionais

- **Tabela de processos**: PID → processo.
- **Tabela de arquivos abertos**: descritor → arquivo.
- **Tabela de páginas**: endereço virtual → endereço físico.

### Redes

- **Tabela de conexões**: (IP, porta) → conexão.
- **Tabela de NAT**: IP interno → IP externo.

### Criptografia

- **Tabela de hashes**: senha → hash (para autenticação).

## Vantagens e desvantagens

### Vantagens

- **Acesso O(1)**: busca, inserção e remoção em tempo constante
  (em média).
- **Flexível**: aceita qualquer tipo de chave (string, número,
  etc.).
- **Simples**: a implementação é relativamente simples (função de
  hash + array + encadeamento).

### Desvantagens

- **Não ordenada**: as chaves não têm ordem (se você precisa de
  ordem, use uma árvore).
- **Colisões**: podem degradar a performance (O(n) no pior caso).
- **Redimensionamento**: se o fator de carga cresce, precisa
  redimensionar (rehash).
- **Função de hash**: uma função ruim distribui mal as chaves, e
  aumenta as colisões.

## No `010_hash_table`

O `010_hash_table` implementa uma hash table com:

- **Função de hash djb2**.
- **Encadeamento** (lista ligada em cada bucket).
- **Tamanho fixo** (definido na criação, sem redimensionamento).
- **Chaves e valores strings** (`char *`).

**Ver** [hash-function.md](hash-function.md) para a explicação da
função de hash.

## Resumo

| Conceito | O que é |
|---|---|
| **Tabela hash** | Array de buckets, que mapeia chaves a valores. |
| **Função de hash** | Transforma a chave em um número (índice). |
| **Bucket** | Uma posição do array. |
| **Colisão** | Duas chaves diferentes caem no mesmo bucket. |
| **Encadeamento** | Cada bucket é uma lista ligada (resolve colisões). |
| **Fator de carga** | `count / size`. Se cresce, redimensiona. |
| **Complexidade** | O(1) amortizado (em média), O(n) no pior caso. |

**Regras**:

1. **Use hash table** quando precisar de acesso rápido por chave
   (busca, inserção, remoção).
2. **Não use** quando precisar de ordem (use árvore).
3. **Escolha uma boa função de hash** (djb2, FNV-1a, etc.).
4. **Resolva colisões** com encadeamento (ou endereçamento aberto).
5. **Redimensione** quando o fator de carga crescer (ex.: > 0.75).

## Onde isso aparece no CCS

- **`010_hash_table`**: a implementação.
- **Futuro**: o parser do CCS BASIC vai usar uma hash table para a
  tabela de símbolos.

## Leitura recomendada

- Hash table (Wikipedia):
  <https://en.wikipedia.org/wiki/Hash_table>
- *Introduction to Algorithms*, Cormen et al. — capítulo 11
  (hash tables).
- *Algorithms in C*, Robert Sedgewick — capítulo 14 (hashing).

---

arataca89@gmail.com

Aulas de programação
