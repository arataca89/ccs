# 010_hash_table: tabela hash

> Implementação didática de uma tabela hash (hash table), com
> encadeamento de colisões e chaves/valores strings.

## O que faz

Mapeia **chaves** a **valores** (ambos strings), com inserção,
busca e remoção em **O(1) amortizado** (tempo constante).

```
> put nome Joao
> put idade 42
> get nome
Joao
> get idade
42
> print
HashTable: 100 buckets, 2 entradas
  buckets[52]:
    "nome" => "Joao"
  buckets[68]:
    "idade" => "42"
```

**Comandos**:
- `put CHAVE VALOR`: insere (ou atualiza) o par.
- `get CHAVE`: busca o valor.
- `remove CHAVE`: remove a entrada.
- `print`: mostra a tabela (para debug).
- `count`: mostra o número de entradas.
- `free`: libera a tabela (e recria uma vazia).
- `help`: mostra a ajuda.
- `quit`: sai.

## Onde isso é usado na vida real

- **Bancos de dados**: índices (a tabela hash mapeia chave → registro).
- **Compiladores**: tabela de símbolos (variáveis, funções).
- **Interpretadores**: tabela de símbolos (variáveis, funções).
- **Caches**: mapear URL → conteúdo, chave → valor.
- **Roteadores**: tabela de rotas (IP → interface).
- **Dicionários**: mapear palavra → definição.
- **Sistemas operacionais**: tabela de processos, tabela de arquivos abertos.
- **Linguagens de programação**: `dict` (Python), `HashMap` (Java), `std::unordered_map` (C++), `map` (Go).

**A hash table é uma das estruturas de dados mais usadas na
prática**, porque o acesso é O(1) (tempo constante,
independente do número de elementos).

## Conceitos de C abordados

- **Alocação dinâmica** (`malloc`/`free`) para os buckets e as
  entradas.
- **`strdup`** (ou implementação própria) para copiar as strings.
- **Lista ligada** (encadeamento) para resolver colisões.
- **Função de hash** (djb2) para transformar a chave em índice.
- **`strcmp`** para comparar chaves.
- **`const`** em parâmetros que a função não modifica.
- **`size_t`** para tamanhos e índices.
- **`static`** em helpers internos.
- **`#define`** para constantes (`LINE_MAX`).
- **`isatty`/`fileno`** para detectar modo interativo vs. batch.
- **`fflush(stdout)`** para o prompt aparecer antes do `fgets`.

## Como compilar

Requer CMake ≥ 3.16 e um compilador C11.

**Linux/macOS**:

    cmake -S . -B build
    cmake --build build

**Windows com MSYS2 UCRT64 + Ninja**:

    cmake -G Ninja -S . -B build
    cmake --build build

## Como executar

**Da raiz do projeto** (`010_hash_table/`):

    build\ht.exe                    (Windows)
    ./build/ht                      (Linux/macOS)

**Com `-s` (tamanho da tabela)**:

    build\ht.exe -s 5               (tabela com 5 buckets)
    build\ht.exe -s 1000            (tabela com 1000 buckets)

**Com `-h` (help)**:

    build\ht.exe -h

**Modo batch (lê de um arquivo)**:

    build\ht.exe < tests\comands.txt

## Opções

| Opção | O que faz |
|---|---|
| `-s N` | Tamanho inicial da tabela (número de buckets). Padrão: 100. |
| `-h` | Mostra a ajuda e sai. |

## Comandos

| Comando | O que faz |
|---|---|
| `put CHAVE VALOR` | Insere (ou atualiza) o par. |
| `get CHAVE` | Busca o valor. |
| `remove CHAVE` | Remove a entrada. |
| `print` | Mostra a tabela (para debug). |
| `count` | Mostra o número de entradas. |
| `free` | Libera a tabela (e recria uma vazia). |
| `help` | Mostra a ajuda. |
| `quit` | Sai do programa. |

Linhas em branco e linhas começando com `#` são ignoradas.

## Código de retorno

| Código | Significado |
|---|---|
| 0 | Sucesso |
| 1 | Erro (argumento inválido, erro de alocação) |

## Como funciona (resumo)

1. **Função de hash** (djb2): transforma a chave em um número.
2. **Bucket**: o número é o índice no array de buckets
   (`hash % size`).
3. **Encadeamento**: cada bucket é uma **lista ligada**. Se duas
   chaves caem no mesmo bucket (colisão), elas ficam na mesma
   lista.
4. **Busca**: calcula o hash, vai ao bucket, e percorre a lista.

**Ver** [docs/hash-table.md](../../docs/hash-table.md) e
[docs/hash-function.md](../../docs/hash-function.md) para a
explicação completa.

## Nota sobre o prompt

O prompt `> ` aparece **só no modo interativo** (quando o `stdin` é
um terminal). No modo batch (`< arquivo`), o prompt **não** aparece
(para não poluir a saída).

**Como funciona**: o `main` usa `isatty(fileno(stdin))` para
detectar se o `stdin` é um terminal.

## Nota sobre o `LINE_MAX`

O `LINE_MAX` é 1024 (1 KB). É o tamanho máximo de uma linha de
comando. Se a linha for maior, o `fgets` trunca, e o resto fica no
buffer. **Isso é aceitável** para o escopo do `010_hash_table`
(comandos são curtos). O `notes.md` registra.

## Nota sobre o parsing de comandos

O parsing **não** lida com **aspas** (se o valor tem espaços, ex.:
`put nome "João Silva"`, o `arg2` será `"João`, e o `Silva"` será
perdido). **Isso é uma simplificação** (o `notes.md` registra). Para
o escopo do `010_hash_table`, é suficiente.

## Testes

Ver [tests/README.md](tests/README.md). Os testes são **comandos de
linha** (não há fixtures de arquivo tradicionais), com gabaritos
medidos.

## Notas de implementação

Ver [notes.md](notes.md). Cobre as decisões (encadeamento, djb2,
tamanho fixo, `strdup`, `LINE_MAX`, prompt, etc.) e as lições.

## Explicação detalhada

Ver [explained.md](explained.md). Explicação **linha por linha** do
`hash_table.c` e do `main.c`, com o **porquê** de cada decisão.

## Conceitos relacionados

- [Tabela hash](../../docs/hash-table.md) — o que é, para que
  serve, onde é usada, como funciona.
- [Função de hash](../../docs/hash-function.md) — o que é, as
  propriedades, djb2, o shift `(hash << 5) + hash`, colisões.
- [Listas ligadas](../../docs/linked-list.md) — o conceito, com
  exemplos em C e os erros mais comuns (o encadeamento é uma lista
  ligada).
- [Complexidade](../../docs/complexity.md) — por que a hash table é
  O(1) amortizado.
- [Design de CLI](../../docs/cli-design.md) — flags, exit codes,
  stdin, prompt.

## Referências

- Hash table (Wikipedia):
  <https://en.wikipedia.org/wiki/Hash_table>
- djb2 (Wikipedia):
  <https://en.wikipedia.org/wiki/Daniel_J._Bernstein>
- *Introduction to Algorithms*, Cormen et al. — capítulo 11
  (hash tables).

---

arataca89@gmail.com

Aulas de programação
