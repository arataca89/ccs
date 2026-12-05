# 011_basic_lexer: analisador léxico para o CCS BASIC

> Implementação didática de um **lexer** (tokenizer) para a
> linguagem BASIC. É o primeiro passo do **CCS BASIC** (o
> interpretador BASIC do CCS).

## O que faz

Lê um arquivo BASIC (ou stdin) e transforma o **código-fonte** em
uma **lista de tokens** (números, palavras-chave, strings,
identificadores, operadores, etc.).

**Exemplo** (código BASIC):

```basic
10 PRINT "Ola"
20 GOTO 10
```

**Tokens**:

```
NUMBER    10  (linha 1)
PRINT     (linha 1)
STRING    "Ola"  (linha 1)
EOL       (linha 1)
NUMBER    20  (linha 2)
GOTO      (linha 2)
NUMBER    10  (linha 2)
EOL       (linha 2)
EOF       (linha 3)
```

## Onde isso é usado na vida real

Um **lexer** é o **primeiro passo** de todo compilador e
interpretador. Ele transforma o código-fonte (texto) em tokens
(unidades léxicas), que o **parser** (o próximo passo) consome.

**Onde lexers são usados**:

- **Compiladores** (GCC, Clang, etc.): o lexer do GCC tokeniza o
  código C.
- **Interpretadores** (Python, Ruby, etc.): o lexer do CPython
  tokeniza o código Python.
- **Ferramentas de análise de código** (linters, formatadores,
  syntax highlighters): tokenizam o código para entender a
  estrutura.
- **Linguagens de domínio específico** (DSLs): todo DSL tem um
  lexer.
- **Editores de texto** (realce de sintaxe): tokenizam o código
  para colorir.
- **Ferramentas de busca** (grep, ripgrep): tokenizam o padrão de
  busca.

**O `011_basic_lexer` é o lexer do CCS BASIC** (o interpretador
BASIC que estamos construindo). Os próximos passos são o **parser**
(e o **executer**).

## Conceitos de C abordados

- **Análise léxica**: transformar texto em tokens.
- **Máquina de estados**: o `tokenize` usa `if/else` encadeado
  para reconhecer os tokens.
- **`enum`**: `TokenType` (os tipos de token).
- **`struct`**: `Token` (tipo, lexeme, número, linha) e
  `TokenList` (array dinâmico de tokens).
- **Alocação dinâmica** (`malloc`/`realloc`/`free`) para o array
  de tokens e os lexemes.
- **`ctype.h`**: `isdigit`, `isalpha`, `isalnum`, `toupper`.
- **`strtod`**: converter string para `double` (números).
- **`strcmp`**: comparar strings (palavras-chave).
- **`fread`** (no `read_all`): ler o arquivo inteiro.
- **O padrão doubling**: o `read_all` dobra o buffer quando enche.
- **`ferror`**: distinguir EOF de erro.
- **`#ifdef _WIN32`**: portabilidade.

## Como compilar

Requer CMake ≥ 3.16 e um compilador C11.

**Linux/macOS**:

    cmake -S . -B build
    cmake --build build

**Windows com MSYS2 UCRT64 + Ninja**:

    cmake -G Ninja -S . -B build
    cmake --build build

## Como executar

**Da raiz do projeto** (`011_basic_lexer/`):

    build\lexer.exe tests\teste.bas    (Windows)
    ./build/lexer tests/teste.bas      (Linux/macOS)

**Com stdin**:

    type tests\teste.bas | build\lexer.exe    (Windows)
    cat tests/teste.bas | ./build/lexer        (Linux/macOS)

**Com `-h` (help)**:

    build\lexer.exe -h

## Opções

| Opção | O que faz |
|---|---|
| `-h` | Mostra a ajuda e sai. |

**Sem opções**: lê o arquivo (ou stdin) e imprime os tokens.

## O que o lexer reconhece

| Tipo | Exemplos |
|---|---|
| **NUMBER** | `10`, `3.14` |
| **IDENT** | `X`, `Y`, `CONTADOR` |
| **STRING** | `"Ola"`, `"mundo"` |
| **Palavras-chave** | `PRINT`, `INPUT`, `IF`, `THEN`, `ELSE`, `GOTO`, `GOSUB`, `RETURN`, `FOR`, `TO`, `STEP`, `NEXT`, `END`, `LET` |
| **Operadores** | `+`, `-`, `*`, `/`, `=`, `<`, `>`, `<=`, `>=`, `<>` |
| **Pontuação** | `(`, `)`, `,`, `:` |
| **Especiais** | `EOL` (fim de linha), `EOF` (fim de arquivo) |

**Comentários**: `REM` ou `'` (até o fim da linha) são **ignorados**.

## Código de retorno

| Código | Significado |
|---|---|
| 0 | Sucesso |
| 1 | Erro (arquivo não encontrado, string não terminada, caractere inválido) |

## Nota sobre o `echo` do Windows

**Não** use `echo` (do `cmd`) para testar strings com aspas. O
`echo` do `cmd`:

- **Não** interpreta aspas simples (`'`).
- **Remove** aspas duplas (`"`).
- **Adiciona** `\r\n` no final.

**Exemplo de armadilha**:

```cmd
echo '10 PRINT "Ola"' | build\lexer
```

O `cmd` remove as aspas duplas, e o lexer recebe `'10 PRINT Ola'`
(com aspas simples). O `'` é interpretado como **comentário**, e o
lexer ignora o resto da linha. A saída é:

```
EOL       (linha 1)
EOF       (linha 2)
```

**Para testar com strings**, use um **arquivo** (criado em qualquer editor de textos; aqui usamos o Sublime),
ou o **PowerShell** (que lida melhor com aspas).

## Nota sobre o `EOF` e a linha

O `EOF` é na **última linha** do arquivo. Se o arquivo termina com
`\n`, o `\n` gera um `EOL`, e o `EOF` é na **mesma linha** (o `\n`
não incrementa a linha; só o `\n` **dentro** do `tokenize`
incrementa).

**Exemplo**: `teste.bas` com 5 linhas, terminando com `\n`:

- `EOF` é na **linha 5** (não na 6).

**No PowerShell** (stdin), o pipe adiciona `\n` no final, então o
`EOF` é na **linha 2** (o `\n` final incrementa a linha).

## Nota sobre a modularização

O `tokenize` é **monolítico** (faz tudo: números, identificadores,
strings, operadores, comentários). Uma **melhoria** seria
modularizar: cada tipo de token em uma **função específica**
(`scan_number`, `scan_ident`, `scan_string`, etc.). O `notes.md`
registra.

## Testes

Ver [tests/README.md](tests/README.md). Os testes são **arquivos
BASIC** (`.bas`) tokenizados, com gabaritos medidos.

## Notas de implementação

Ver [notes.md](notes.md). Cobre as decisões (a tabela de
palavras-chave, a verificação do `REM`, o `read_all` com
doubling, a modularização, etc.) e as lições.

## Explicação detalhada

Ver [explained.md](explained.md). Explicação **linha por linha** do
`lexer.c` e do `main.c`, com o **porquê** de cada decisão
(incluindo o `read_all` bem didático).

## Conceitos relacionados

- [Lexer](../../docs/lexer.md) — o que é, o que faz, onde é usado
  na vida real.
- [BASIC](../../docs/basic.md) — a linguagem BASIC (história,
  sintaxe, dialetos).
- [Máquina de estados](../../docs/state-machine.md) — o conceito,
  usado no `tokenize`.
- [Tabela ASCII](../../docs/ascii-table.md) — os caracteres
  usados na tokenização.
- [Especificadores de formato do `printf`](../../docs/format-specifiers.md)
  — usados no `token_print`.
- [Design de CLI](../../docs/cli-design.md) — flags, exit codes,
  stdin.

## Referências

- Lexer (Wikipedia):
  <https://en.wikipedia.org/wiki/Lexical_analysis>
- BASIC (Wikipedia):
  <https://en.wikipedia.org/wiki/BASIC>
- *Compilers: Principles, Techniques, and Tools* (o "Dragão"),
  Aho et al. — capítulo 3 (análise léxica).
- *flex* (ferramenta de lexer):
  <https://github.com/westes/flex>

---

arataca89@gmail.com

Aulas de programação
