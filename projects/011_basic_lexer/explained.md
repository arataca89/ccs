# Explicação detalhada do basic_lexer

Explicação **linha por linha** do `lexer.c` e do `main.c`, para quem
está começando em C e quer entender **o que cada linha faz** e
**por quê**. Não substitui o `notes.md` (que é sobre decisões e
bugs); aqui o foco é **didático**.

## Visão geral

O lexer transforma o **código-fonte** (texto) em **tokens**
(unidades léxicas). Ele lê o código caractere por caractere, e
reconhece:

- **Números** (`10`, `3.14`).
- **Identificadores** (`X`, `CONTADOR`).
- **Palavras-chave** (`PRINT`, `IF`, `GOTO`, etc.).
- **Strings** (`"Ola"`).
- **Operadores** (`+`, `-`, `*`, `/`, `=`, `<`, `>`, `<=`, `>=`,
  `<>`).
- **Pontuação** (`(`, `)`, `,`, `:`).
- **Fim de linha** (`EOL`) e **fim de arquivo** (`EOF`).

**Estrutura**:

- `lexer.c`: a lógica (o `tokenize`, os helpers).
- `main.c`: a CLI (lê o arquivo, chama o `tokenize`, imprime os
  tokens).

## `lexer.c`

### Include

```c
#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
```

**`"lexer.h"`**: o header do módulo (com o `enum`, as structs, e
os protótipos).

**`<ctype.h>`**: para `isdigit`, `isalpha`, `isalnum`, `toupper`.

**`<stdio.h>`**: para `printf` (no `token_print`) e `fprintf`
(erros).

**`<stdlib.h>`**: para `malloc`, `realloc`, `free`, `strtod`.

**`<string.h>`**: para `strlen`, `strcmp`, `memcpy`.

### A tabela de palavras-chave

```c
typedef struct {
    const char *word;
    TokenType type;
} Keyword;

static const Keyword keywords[] = {
    { "PRINT",  TOKEN_PRINT  },
    { "INPUT",  TOKEN_INPUT  },
    ...
};

#define NUM_KEYWORDS (sizeof keywords / sizeof keywords[0])
```

**O que é**: um array de pares `(palavra, tipo)`. Cada
palavra-chave tem um tipo de token.

**`static const`**: o array é **interno** ao `lexer.c` (não está
no `.h`), e é **constante** (não muda).

**`NUM_KEYWORDS`**: o número de palavras-chave, calculado pelo
compilador (`sizeof` do array dividido pelo `sizeof` de um
elemento).

### `token_list_init`

```c
void token_list_init(TokenList *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}
```

**O que faz**: inicializa a lista (vazia).

**Por que `NULL`/`0`**: a lista começa vazia (sem itens, sem
capacidade). O `token_list_add` vai alocar o array quando o
primeiro token for adicionado.

### `token_list_free`

```c
void token_list_free(TokenList *list)
{
    if (!list)
        return;
    for (size_t i = 0; i < list->count; i++)
        free(list->items[i].lexeme);
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}
```

**O que faz**: libera a lista (e os lexemes).

**O loop** percorre os tokens, e libera o `lexeme` de cada um.

**`free(list->items)`**: libera o array de tokens.

**`list->items = NULL`, `count = 0`, `capacity = 0`**: volta a
lista ao estado inicial (para evitar use-after-free se a lista for
usada de novo).

### `token_list_add`

```c
int token_list_add(TokenList *list, Token token)
{
    if (list->count == list->capacity) {
        size_t new_cap = list->capacity ? list->capacity * 2 : 16;
        Token *tmp = realloc(list->items, new_cap * sizeof(Token));
        if (!tmp)
            return -1;
        list->items = tmp;
        list->capacity = new_cap;
    }
    list->items[list->count++] = token;
    return 0;
}
```

**O que faz**: adiciona um token à lista (com `realloc` se
necessário).

**O padrão doubling**: se a lista está cheia (`count ==
capacity`), dobra a capacidade (começa com 16, depois 32, 64,
etc.).

**`realloc` com ponteiro temporário**: se `realloc` falhar,
retorna `NULL`, e o `list->items` original é **preservado** (não
é perdido).

**`list->items[list->count++] = token`**: adiciona o token, e
incrementa o contador (pós-incremento).

### `token_type_name`

```c
const char *token_type_name(TokenType type)
{
    switch (type) {
    case TOKEN_NUMBER:  return "NUMBER";
    ...
    }
    return "?";
}
```

**O que faz**: retorna o nome do tipo (para debug).

**O `switch`**: cada tipo tem um nome. O `default` retorna `"?"`
(não deveria acontecer, mas é uma salvaguarda).

### `token_print`

```c
void token_print(const Token *token)
{
    printf("%-8s", token_type_name(token->type));
    if (token->type == TOKEN_NUMBER)
        printf("  %g", token->number);
    else if (token->lexeme)
        printf("  \"%s\"", token->lexeme);
    printf("  (linha %d)\n", token->line);
}
```

**O que faz**: imprime um token (tipo, valor, linha).

**`%-8s`**: o nome do tipo, alinhado à esquerda em 8 caracteres.

**Se for número**: imprime o valor (`%g`).

**Se tiver lexeme**: imprime o texto (entre aspas).

**Sempre**: imprime a linha.

### `is_ident_char` e `is_ident_start`

```c
static int is_ident_char(int c)
{
    return isalnum(c) || c == '_';
}

static int is_ident_start(int c)
{
    return isalpha(c) || c == '_';
}
```

**O que fazem**: verificam se um caractere pode ser parte de um
identificador.

**`is_ident_start`**: letra ou `_` (o primeiro caractere de um
identificador não pode ser dígito).

**`is_ident_char`**: letra, dígito ou `_` (os caracteres seguintes
podem ser dígitos).

**Por que `int c` e não `char c`**: `isalnum`/`isalpha` esperam
`int` (ou `unsigned char`). O `int` evita comportamento
indefinido.

### `to_upper`

```c
static char *to_upper(const char *s)
{
    size_t len = strlen(s);
    char *up = malloc(len + 1);
    if (!up)
        return NULL;
    for (size_t i = 0; i < len; i++)
        up[i] = (char)toupper((unsigned char)s[i]);
    up[len] = '\0';
    return up;
}
```

**O que faz**: converte uma string para maiúsculas (para comparar
com as palavras-chave).

**Por que `malloc`**: a string original não pode ser modificada (é
`const`), então criamos uma cópia.

**`toupper((unsigned char)s[i])`**: `toupper` espera `unsigned
char` (evita comportamento indefinido com valores > 127).

**`up[len] = '\0'`**: termina a string.

### `lookup_keyword`

```c
static int lookup_keyword(const char *word)
{
    char *up = to_upper(word);
    if (!up)
        return -1;
    for (size_t i = 0; i < NUM_KEYWORDS; i++) {
        if (strcmp(up, keywords[i].word) == 0) {
            free(up);
            return keywords[i].type;
        }
    }
    free(up);
    return -1;
}
```

**O que faz**: busca a palavra na tabela de palavras-chave
(case-insensitive).

**Retorno**: o tipo do token (se for palavra-chave), ou `-1` (se
não for).

**`to_upper`**: converte a palavra para maiúsculas (a tabela está
em maiúsculas).

**`strcmp`**: compara as strings (não use `==`, que compara
ponteiros).

### `tokenize`: o loop principal

```c
int tokenize(const char *source, TokenList *out)
{
    size_t i = 0;
    int line = 1;

    while (source[i] != '\0') {
        char c = source[i];
        ...
    }
    ...
}
```

**O que faz**: percorre o código-fonte, caractere por caractere.

**`i`**: o índice do caractere atual.

**`line`**: a linha atual (para mensagens de erro).

**`while (source[i] != '\0')`**: continua enquanto não chegou ao
fim da string.

### `tokenize`: espaços em branco

```c
if (c == ' ' || c == '\t' || c == '\r') {
    i++;
    continue;
}
```

**O que faz**: pula espaços, tabs e `\r` (não geram tokens).

**`\n`** (fim de linha) **não** é pulado — gera um `TOKEN_EOL`.

### `tokenize`: fim de linha

```c
if (c == '\n') {
    Token t = { TOKEN_EOL, NULL, 0, line };
    if (token_list_add(out, t) != 0)
        return -1;
    line++;
    i++;
    continue;
}
```

**O que faz**: gera um `TOKEN_EOL`, e incrementa a linha.

### `tokenize`: comentários

```c
if (c == '\'') {
    while (source[i] != '\0' && source[i] != '\n')
        i++;
    continue;
}
if (c == 'R' || c == 'r') {
    if ((source[i+1] == 'E' || source[i+1] == 'e') &&
        (source[i+2] == 'M' || source[i+2] == 'm') &&
        !is_ident_char((unsigned char)source[i+3])) {
        while (source[i] != '\0' && source[i] != '\n')
            i++;
        continue;
    }
}
```

**O que faz**: ignora comentários (`'` ou `REM`) até o fim da
linha.

**A verificação do `REM`**: o `!is_ident_char(source[i+3])` garante
que `REM` não é o começo de um identificador (ex.: `REMARK`). **Ver
`notes.md`** para a explicação.

### `tokenize`: números

```c
if (isdigit((unsigned char)c)) {
    size_t start = i;
    int has_dot = 0;
    while (isdigit((unsigned char)source[i]) || source[i] == '.') {
        if (source[i] == '.') {
            if (has_dot)
                break;
            has_dot = 1;
        }
        i++;
    }
    ...
}
```

**O que faz**: reconhece números (inteiros e floats).

**`has_dot`**: garante que só há **um** ponto decimal (ex.: `3.14`
é válido, `3.14.15` não).

**O `while`**: avança enquanto for dígito ou ponto. Quando encontra
um segundo ponto, para.

**O resto**: aloca o lexeme, converte para `double` (com
`strtod`), e adiciona à lista.

**A verificação do `endptr`**:

```c
char *end;
t.number = strtod(lexeme, &end);
if (*end != '\0') {
    fprintf(stderr, "lexer: numero invalido '%s' (linha %d)\n",
            lexeme, line);
    free(lexeme);
    return -1;
}
```
**O que faz**: verifica se o `strtod` consumiu **toda** a string.
Se sobrou algo (`*end != '\0'`), é erro (número inválido).

**Por que verificar**: o `strtod` retorna o valor convertido, mas
**não** diz se a conversão foi completa. O `endptr` aponta para o
primeiro caractere **não consumido**. Se for `'\0'`, a string
inteira foi convertida (válido). Se não, sobrou lixo (`"3.14abc"`).

**No `tokenize`**: o `lexeme` **já** é um número válido (o `while`
só aceita dígitos e um ponto). Mas a verificação é **defensiva**
(se o `tokenize` mudar no futuro, a verificação pega o bug). Ver
[`notes.md`](notes.md#por-que-verificar-o-endptr-no-strtod).

### `tokenize`: identificadores e palavras-chave

```c
if (is_ident_start((unsigned char)c)) {
    size_t start = i;
    while (is_ident_char((unsigned char)source[i]))
        i++;
    ...
    int kw = lookup_keyword(lexeme);
    ...
}
```

**O que faz**: reconhece identificadores e palavras-chave.

**`lookup_keyword`**: se a palavra for palavra-chave, o tipo é o
tipo da palavra-chave (e o `lexeme` é liberado, porque não é mais
necessário). Se não for, é `TOKEN_IDENT` (e o `lexeme` é
guardado).

### `tokenize`: strings

```c
if (c == '"') {
    i++;
    size_t start = i;
    while (source[i] != '\0' && source[i] != '"' && source[i] != '\n')
        i++;
    if (source[i] != '"') {
        fprintf(stderr, "lexer: string nao terminada (linha %d)\n", line);
        return -1;
    }
    ...
}
```

**O que faz**: reconhece strings (com aspas duplas).

**`if (source[i] != '"')`**: se chegou ao fim da linha (ou do
arquivo) sem a aspa de fechamento, é **erro** (string não
terminada).

### `tokenize`: operadores e pontuação

```c
switch (c) {
case '+': t.type = TOKEN_PLUS;  i++; break;
...
case '<':
    if (source[i+1] == '=') { t.type = TOKEN_LE; i += 2; }
    else if (source[i+1] == '>') { t.type = TOKEN_NE; i += 2; }
    else { t.type = TOKEN_LT; i++; }
    break;
...
default:
    fprintf(stderr, "lexer: caractere invalido '%c' (linha %d)\n",
            c, line);
    return -1;
}
```

**O que faz**: reconhece operadores e pontuação.

**Operadores de dois caracteres** (`<=`, `>=`, `<>`): verifica o
próximo caractere, e avança **dois** (`i += 2`).

**Caractere inválido**: se não for nenhum dos reconhecidos, é
**erro**.

### `tokenize`: EOF

```c
Token eof = { TOKEN_EOF, NULL, 0, line };
if (token_list_add(out, eof) != 0)
    return -1;

return 0;
```

**O que faz**: adiciona um `TOKEN_EOF` no final (para o parser
saber que acabou).

## `main.c`

### Includes

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"

#define LINE_MAX 1024
```

**`"lexer.h"`**: o header do módulo.

**`LINE_MAX`**: o tamanho máximo de uma linha (não usado no `main`
atual, mas pode ser útil no futuro).

### `print_help`

**O que faz**: imprime o help.

### `read_all` (a função mais complexa)

```c
static char *read_all(FILE *f)
{
    size_t cap = 4096;
    size_t len = 0;
    char *buf = malloc(cap);
    if (!buf)
        return NULL;

    size_t n;
    while ((n = fread(buf + len, 1, cap - len - 1, f)) > 0) {
        len += n;
        if (len + 1 >= cap) {
            size_t new_cap = cap * 2;
            char *tmp = realloc(buf, new_cap);
            if (!tmp) {
                free(buf);
                return NULL;
            }
            buf = tmp;
            cap = new_cap;
        }
    }

    if (ferror(f)) {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    return buf;
}
```

**O que faz**: lê **todo** o conteúdo do arquivo, e retorna como
string alocada.

**Por que `fread` e não `fgets`**: o `fgets` lê **linha por
linha**, e o lexer precisa do **arquivo inteiro** (para tokenizar).
O `fread` lê **blocos** de bytes.

**O padrão doubling**:

- `cap = 4096`: o buffer começa com 4096 bytes.
- Se o buffer enche (`len + 1 >= cap`), dobra (`cap * 2`), e
  realoca (`realloc`).

**O `cap - len - 1`**: o `fread` lê `cap - len - 1` bytes (e não
`cap - len`), para deixar **1 byte livre** para o `'\0'`.

**Por que `- 1`**: sem ele, o buffer ficaria **cheio**, e o
`buf[len] = '\0'` (no final) escreveria **fora do buffer**
(buffer overflow).

**Exemplo** (cap = 10, len = 4):

```
buf:  [A][B][C][D][?][?][?][?][?][?]
      0  1  2  3  4  5  6  7  8  9
                  ^           ^
                  buf+len     último byte (índice 9)
```

- `cap - len = 6` (bytes livres: índices 4 a 9).
- `cap - len - 1 = 5` (lê no máximo 5 bytes: índices 4 a 8).
- **O índice 9 fica livre** para o `'\0'`.

**`fread(buf + len, 1, cap - len - 1, f)`**:

- **`buf + len`**: onde guardar (depois dos bytes já lidos).
- **`1`**: o tamanho de cada elemento (ler bytes, não `int`).
- **`cap - len - 1`**: quantos bytes ler (deixar 1 byte para o
  `'\0'`).
- **`f`**: o arquivo.

**`ferror`**: verifica se houve **erro de I/O** (diferente de
EOF). Se houve, libera o buffer e retorna `NULL`.

**`buf[len] = '\0'`**: termina a string (o lexer espera uma string
terminada em `'\0'`).

### `main`

```c
int main(int argc, char **argv)
{
    const char *path = NULL;

    /* Parsing de flags. */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) { ... }
        else if (argv[i][0] != '-') { path = argv[i]; }
        else { ... }
    }

    FILE *in;
    int is_stdin = (path == NULL);

    if (is_stdin) {
        in = stdin;
    } else {
        in = fopen(path, "rb");
        if (!in) { ... }
    }

    char *source = read_all(in);
    if (!is_stdin)
        fclose(in);

    if (!source) { ... }

    TokenList tokens;
    token_list_init(&tokens);

    if (tokenize(source, &tokens) != 0) { ... }

    for (size_t i = 0; i < tokens.count; i++)
        token_print(&tokens.items[i]);

    token_list_free(&tokens);
    free(source);

    return 0;
}
```

**O que faz**: a CLI.

**Parsing de flags**: o único argumento é o nome do arquivo (ou
`-h`).

**`fopen(path, "rb")`**: abre o arquivo em **modo binário** (para
não traduzir `\r\n` no Windows).

**`read_all`**: lê o arquivo inteiro.

**`tokenize`**: tokeniza o código.

**`token_print`**: imprime cada token.

**`token_list_free`** e **`free(source)`**: libera.

## Resumo

- **`lexer.c`**: a lógica (o `tokenize`, os helpers).
- **`main.c`**: a CLI.
- **A tabela de palavras-chave**: um array de pares `(palavra,
  tipo)`.
- **`lookup_keyword`**: busca case-insensitive.
- **A verificação do `REM`**: distinguir `REM` de `REMARK`.
- **`read_all`**: ler o arquivo inteiro, com doubling.
- **O `fread` com `cap - len - 1`**: deixar 1 byte para o `'\0'`.
- **`ferror`**: distinguir EOF de erro.

---

arataca89@gmail.com

Aulas de programação
