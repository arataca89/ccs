# Notas de implementação — 011_basic_lexer

Registro do raciocínio por trás do código. Não é tutorial: é o
"porquê" das decisões, incluindo os tropeços.

## Por que um lexer?

O lexer é o **primeiro passo** de todo compilador/interpretador.
Ele transforma o **código-fonte** (texto) em **tokens** (unidades
léxicas), que o **parser** (o próximo passo) consome.

**Por que escolhemos**:

1. **Didático**: ensina análise léxica, máquina de estados,
   `enum`/`struct`, alocação dinâmica.
2. **Categoria vazia**: cobre a categoria "Linguagens e parsers"
   (que estava vazia).
3. **Começo do CCS BASIC**: é o primeiro passo do interpretador
   BASIC.
4. **Mais simples que o parser**: o lexer não precisa de árvore
   sintática, nem de recursão.

## Decisões de arquitetura

### Tipos de token (`enum TokenType`)

**Decisão**: cada tipo de token é um valor **nomeado** (em vez de
números mágicos).

```c
typedef enum {
    TOKEN_NUMBER,
    TOKEN_IDENT,
    TOKEN_STRING,
    TOKEN_PRINT,
    ...
} TokenType;
```

**Por que `enum`**: o código fica **legível** (`TOKEN_PRINT` em
vez de `42`), e o compilador avisa se você usar um valor de outro
tipo.

### Struct do token (`struct Token`)

**Decisão**: o token tem **tipo**, **lexeme** (texto original),
**número** (se for número), e **linha** (para erros).

```c
typedef struct {
    TokenType type;
    char *lexeme;
    double number;
    int line;
} Token;
```

**Por que `lexeme`**: o texto original é útil para mensagens de
erro (ex.: "esperava 'PRINT', veio 'PRIMT'"), e para o parser.

**Por que `number`**: o valor numérico (só se for `TOKEN_NUMBER`).
O parser vai usar o valor, não o texto.

**Por que `line`**: para mensagens de erro (ex.: "erro na linha
3").

### Lista de tokens (`TokenList`)

**Decisão**: o lexer produz uma **lista** de tokens (não um token
só). A `TokenList` agrupa o array, o número de tokens, e a
capacidade (para `realloc`).

```c
typedef struct {
    Token *items;
    size_t count;
    size_t capacity;
} TokenList;
```

**Por que `capacity`**: o `token_list_add` usa o padrão
**doubling** (dobra a capacidade quando enche), para o `realloc`
ser O(1) amortizado.

### A tabela de palavras-chave

**Decisão**: usar um array de pares `(palavra, tipo)`.

```c
static const Keyword keywords[] = {
    { "PRINT",  TOKEN_PRINT  },
    ...
};
```

**Por que `static const`**: o array é **interno** ao `lexer.c`
(não está no `.h`), e é **constante** (não muda).

**Por que `lookup_keyword`**: a busca é **case-insensitive**
(`PRINT`, `print`, `Print` são a mesma palavra-chave). A função
`to_upper` converte para maiúsculas, e compara com a tabela.

### A verificação do `REM` (a terceira condição)

**Decisão**: o `REM` (comentário) só é reconhecido se o próximo
caractere **não** for um caractere de identificador.

```c
if ((source[i+1] == 'E' || source[i+1] == 'e') &&
    (source[i+2] == 'M' || source[i+2] == 'm') &&
    !is_ident_char((unsigned char)source[i+3])) {
    ...
}
```

**Por que a terceira condição**: para distinguir `REM`
(comentário) de `REMARK` (identificador).

**Exemplo**:

- `REM` (seguido de espaço ou fim de linha): o próximo caractere
  **não** é identificador → comentário.
- `REMARK`: o próximo caractere (`A`) **é** identificador →
  identificador.

**Sem a terceira condição**: o lexer trataria `REMARK` como
comentário, e ignoraria o resto da linha. **Isso seria um bug**.

**Nota**: as **outras** palavras-chave (`PRINT`, `IF`, etc.) são
reconhecidas pelo `lookup_keyword`, que **já** verifica a palavra
inteira. O `REM` é especial porque **consome o resto da linha**
(não gera um token `REM`, mas ignora tudo).

### O `read_all` (ler o arquivo inteiro)

**Decisão**: ler **todo** o conteúdo do arquivo, e retornar como
string alocada.

**Por que `fread` e não `fgets`**: o `fgets` lê **linha por
linha**, e o lexer precisa do **arquivo inteiro** (para tokenizar).
O `fread` lê **blocos** de bytes.

**O padrão doubling**: o buffer começa com 4096 bytes, e dobra
quando enche (com `realloc`). É o mesmo padrão do `003_grep`
(`grow_buffer`).

**O `cap - len - 1`**: o `fread` lê `cap - len - 1` bytes (e não
`cap - len`), para deixar espaço para o `'\0'`.

**O `ferror`**: verifica se houve erro de I/O (diferente de EOF).

**O `realloc` com ponteiro temporário**: o mesmo padrão do
`003_grep` (para não perder o ponteiro original se `realloc`
falhar).

### Por que verificar o `endptr` no `strtod`

**Decisão**: verificar o `endptr` do `strtod` (no `tokenize`), em
vez de passar `NULL`.

**O que o `strtod` faz**: converte a string para `double`, e
retorna o valor. O `endptr` (segundo argumento) recebe um ponteiro
para o primeiro caractere **não consumido** pela conversão.

**Por que verificar**: o `strtod` **não** diz se a conversão foi
completa. Se você passa `NULL`, ele **não** te diz onde parou. Se
você passa `&end`, pode verificar:

- `*end == '\0'`: a string inteira foi convertida (válido).
- `*end != '\0'`: sobrou lixo (`"3.14abc"` → inválido).

**No `tokenize`**: o `lexeme` **já** é um número válido (o `while`
só aceita dígitos e um ponto). Mas a verificação é **defensiva**
(se o `tokenize` mudar no futuro, a verificação pega o bug).

**Ver `003_grep`** (que faz o mesmo com `strtol`).

**Lição**: **sempre** verifique o `endptr` ao usar `strtod`
(ou `strtol`, `strtoul`, etc.). Passar `NULL` é uma **armadilha**
(esconde erros).

### O `ferror` no `main` (e no `read_all`)

**Decisão**: o `read_all` verifica `ferror` **após** o `fread`. O
`main` **também** verifica `ferror` (antes do `fclose`), para dar
uma mensagem de erro mais específica.

**Por que no `main` também**: o `read_all` retorna `NULL` em
**dois** casos (erro de I/O e erro de alocação). O `main` pode
distinguir os dois, e dar uma mensagem mais clara.

**Nota**: o `ferror` no `main` precisa ser **antes** do `fclose`
(depois, o `FILE *` é inválido).

### O `echo` do Windows (armadilha)

**Sintoma**: ao rodar `echo '10 PRINT "Ola"' | lexer` no **cmd**,
a saída é `EOL` e `EOF` (em vez dos tokens corretos).

**Causa**: o `echo` do **cmd**:

- **Não** interpreta aspas simples (`'`).
- **Remove** aspas duplas (`"`).
- **Adiciona** `\r\n` no final.

**O que acontece**: o `cmd` remove as aspas duplas, e o lexer
recebe `'10 PRINT Ola'` (com aspas simples). O `'` é interpretado
como **comentário**, e o lexer ignora o resto da linha.

**Solução**: use um **arquivo** (criado no Sublime), ou o
**PowerShell** (que lida melhor com aspas).

**Nota**: **não é bug do lexer** — é uma armadilha do `echo` do
`cmd`. O `tests/README.md` registra.

## Bugs e correções

### Bug 1: O `echo` do Windows (armadilha)

**Sintoma**: `echo '...' | lexer` (no cmd) produz `EOL` e `EOF`.

**Causa**: o `echo` do cmd remove aspas duplas, e não interpreta
aspas simples. O `'` vira comentário.

**Solução**: usar arquivo (Sublime) ou PowerShell. **Não é bug do
lexer**.

**Ver `tests/README.md`**.

## Lições gerais deste projeto

1. **Lexer**: transforma código-fonte em tokens. É o primeiro passo
   de todo compilador/interpretador.
2. **`enum`/`struct`**: `TokenType` (enum) e `Token`/`TokenList`
   (struct) organizam os dados.
3. **Máquina de estados**: o `tokenize` usa `if/else` encadeado
   para reconhecer os tokens.
4. **Tabela de palavras-chave**: um array de pares `(palavra,
   tipo)`, com busca case-insensitive.
5. **A verificação do `REM`**: distinguir `REM` (comentário) de
   `REMARK` (identificador) exige a terceira condição.
6. **`read_all` com doubling**: ler o arquivo inteiro, com
   `realloc` para crescer o buffer.
7. **`ferror`**: distinguir EOF de erro (no `read_all` e no
   `main`).
8. **O `echo` do Windows**: armadilha (não interpreta aspas
   simples, remove aspas duplas). Use arquivo ou PowerShell.
9. **Modularização** (melhoria futura): o `tokenize` é monolítico
   (faz tudo). Uma melhoria seria modularizar (cada tipo de token
   em uma função específica).
10. **`#ifdef _WIN32`**: portabilidade (o `main` usa
    `isatty`/`fileno`, que são POSIX; no Windows, são
    `_isatty`/`_fileno`).

---

arataca89@gmail.com

Aulas de programação
