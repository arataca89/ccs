# Lexer (analisador léxico)

> Um **lexer** (ou **tokenizer**) é o primeiro passo de todo
> compilador e interpretador. Ele transforma o **código-fonte**
> (texto) em **tokens** (unidades léxicas). É a ponte entre o
> texto e a estrutura do programa.

## O que é um lexer

Um **lexer** (abreviação de "lexical analyzer", analisador léxico)
lê o código-fonte caractere por caractere, e agrupa os caracteres
em **tokens** — as menores unidades com significado.

**Exemplo** (código C):

```c
int x = 42;
```

**Tokens**:

```
[KEYWORD, "int"]
[IDENT, "x"]
[ASSIGN, "="]
[NUMBER, "42"]
[SEMICOLON, ";"]
```

**O lexer ignora**:

- **Espaços em branco** (exceto quando separam tokens).
- **Comentários** (que não têm significado para o programa).
- **Quebras de linha** (em algumas linguagens; em outras, geram
  tokens de `EOL`).

**O lexer reconhece**:

- **Números** (`42`, `3.14`, `0xFF`).
- **Identificadores** (`x`, `contador`, `_temp`).
- **Palavras-chave** (`int`, `if`, `while`, `return`).
- **Strings** (`"Ola"`, `"mundo"`).
- **Operadores** (`+`, `-`, `*`, `/`, `=`, `<`, `>`).
- **Pontuação** (`(`, `)`, `{`, `}`, `;`, `,`).

## O que o lexer faz

1. **Lê** o código-fonte (caractere por caractere).
2. **Agrupa** os caracteres em tokens.
3. **Classifica** cada token (número, identificador,
   palavra-chave, etc.).
4. **Guarda** o texto original (o "lexeme") e o valor (se for
   número).
5. **Reporta** erros léxicos (ex.: string não terminada,
   caractere inválido).

**O que o lexer NÃO faz**:

- **Não** verifica a **gramática** (isso é o parser).
- **Não** verifica a **semântica** (tipos, escopo).
- **Não** gera código.
- **Não** executa o programa.

**O lexer é só o primeiro passo**: ele transforma o texto em
tokens, e o **parser** (o próximo passo) usa os tokens para
construir a **árvore sintática** (AST).

## Onde os lexers são usados na vida real

### Compiladores

**Todo** compilador tem um lexer:

- **GCC** (C/C++): o lexer tokeniza o código C.
- **Clang** (C/C++): o lexer tokeniza o código C.
- **Rustc** (Rust): o lexer tokeniza o código Rust.
- **Go** (Go): o lexer tokeniza o código Go.

### Interpretadores

**Todo** interpretador tem um lexer:

- **CPython** (Python): o lexer tokeniza o código Python.
- **MRI** (Ruby): o lexer tokeniza o código Ruby.
- **V8** (JavaScript): o lexer tokeniza o código JavaScript.

### Ferramentas de análise de código

- **Linters** (ESLint, Pylint, etc.): tokenizam o código para
  encontrar problemas.
- **Formatadores** (Prettier, Black, etc.): tokenizam o código
  para reformatá-lo.
- **Syntax highlighters** (editores de texto): tokenizam o código
  para colorir.
- **Ferramentas de refatoração** (IDE): tokenizam o código para
  entender a estrutura.

### Linguagens de domínio específico (DSLs)

**Todo** DSL tem um lexer:

- **SQL**: o lexer tokeniza as queries.
- **HTML/CSS**: o lexer tokeniza as tags e propriedades.
- **JSON**: o lexer tokeniza os objetos e arrays.
- **Regex**: o lexer tokeniza as expressões regulares.

### Ferramentas de busca

- **grep**, **ripgrep**: tokenizam o padrão de busca (para
  regex).
- **Ferramentas de processamento de texto**: tokenizam o texto
  (para análise).

### Protocolos de rede

- **HTTP**: o lexer tokeniza a requisição (método, URL,
  cabeçalhos, corpo).
- **Protocolos binários**: o lexer tokeniza os bytes (para
  interpretar a mensagem).

## Como um lexer funciona

### Máquina de estados

A implementação mais comum é uma **máquina de estados**: o lexer
tem um **estado** (o que está reconhecendo agora), e **transições**
(baseadas no caractere atual).

**Exemplo** (reconhecer números):

```
Estado INICIAL:
    se o caractere é dígito → vai para o estado EM_NUMERO, e
    começa a acumular o número.
    se o caractere é letra → vai para o estado EM_IDENT, e
    começa a acumular o identificador.
    se o caractere é espaço → ignora, e fica no INICIAL.
    ...

Estado EM_NUMERO:
    se o caractere é dígito → acumula, e fica no EM_NUMERO.
    se o caractere é ponto → vai para o estado EM_FLOAT.
    se o caractere é outro → emite o token NUMBER, e volta para
    o INICIAL.
    ...
```

**O `011_basic_lexer`** usa `if/else` encadeado (uma forma simples
de máquina de estados), em vez de um `switch` explícito.

### Expressões regulares

Outra forma de implementar um lexer é usar **expressões
regulares**: cada tipo de token é descrito por uma regex, e o
lexer tenta casar cada regex com o texto.

**Vantagem**: mais **declarativo** (você descreve o que é um
número, um identificador, etc.).

**Desvantagem**: mais **lento** (a maioria das implementações de
regex é mais lenta que uma máquina de estados manual).

**Ferramentas**: **lex** (e **flex**) geram lexers a partir de
regras (regex → código C).

### Lexer manual vs. lexer gerado

**Lexer manual** (como o `011_basic_lexer`):

- **Vantagem**: controle total, sem dependências.
- **Desvantagem**: mais código, mais chance de erro.

**Lexer gerado** (com **flex**):

- **Vantagem**: menos código, mais declarativo.
- **Desvantagem**: dependência do flex, menos controle.

**No `011_basic_lexer`**: usamos **lexer manual** (para ser
didático). O aluno vê **como** o lexer funciona por dentro.

## A relação com o parser

O **lexer** e o **parser** são os dois primeiros passos de um
compilador/interpretador:

```
Código-fonte → [lexer] → tokens → [parser] → AST → [executer] → resultado
```

- **Lexer**: texto → tokens.
- **Parser**: tokens → AST (árvore sintática).
- **Executer** (ou compilador): AST → resultado (ou código).

**O parser consome os tokens** produzidos pelo lexer. O lexer
**não sabe** da gramática (o parser é que sabe).

**Exemplo**: o lexer tokeniza `int x = 42;` em
`[KEYWORD, "int"] [IDENT, "x"] [ASSIGN, "="] [NUMBER, "42"]
[SEMICOLON, ";"]`. O parser usa esses tokens para construir a AST
(uma "declaração de variável").

## A história do lex/flex

**lex** (1975) foi uma das primeiras ferramentas a gerar lexers
automaticamente. Ela recebe regras (regex → ação), e gera código
C.

**flex** (1987) é uma reimplementação do lex (com melhor
performance, e licença mais permissiva). É a ferramenta mais usada
hoje em dia.

**No CCS**: o `011_basic_lexer` é **manual** (não usa flex), para
ser didático. O aluno vê **como** o lexer funciona por dentro. 

## No `011_basic_lexer`

O `011_basic_lexer` implementa um lexer para o **CCS BASIC** (o
interpretador BASIC do CCS). Ele reconhece:

- **Números** (`10`, `3.14`).
- **Identificadores** (`X`, `CONTADOR`).
- **Strings** (`"Ola"`).
- **Palavras-chave** (`PRINT`, `INPUT`, `IF`, `THEN`, `ELSE`,
  `GOTO`, `GOSUB`, `RETURN`, `FOR`, `TO`, `STEP`, `NEXT`, `END`,
  `LET`).
- **Operadores** (`+`, `-`, `*`, `/`, `=`, `<`, `>`, `<=`, `>=`,
  `<>`).
- **Pontuação** (`(`, `)`, `,`, `:`).
- **Fim de linha** (`EOL`) e **fim de arquivo** (`EOF`).

**Comentários**: `REM` ou `'` (até o fim da linha) são
ignorados.

**O `011_basic_lexer` é o primeiro passo do CCS BASIC**. Os
próximos passos são:

- **`012_basic_parser`**: tokens → AST (árvore sintática).
- **`013_basic_executer`**: AST → execução.
- **`014_basic_repl`**: o REPL que integra tudo.

**Ver** [basic.md](basic.md) para a explicação da linguagem BASIC.

## Resumo

| Conceito | O que é |
|---|---|
| **Lexer** | Transforma o código-fonte em tokens. |
| **Token** | A menor unidade com significado (número, identificador, palavra-chave, etc.). |
| **Lexeme** | O texto original do token (ex.: `"42"`). |
| **Máquina de estados** | A forma mais comum de implementar um lexer. |
| **Expressões regulares** | Outra forma (mais declarativa, mas mais lenta). |
| **lex/flex** | Ferramentas que geram lexers a partir de regras. |
| **Parser** | O próximo passo (tokens → AST). |

**Regras**:

1. **O lexer é o primeiro passo** de todo compilador/interpretador.
2. **O lexer transforma texto em tokens**, e ignora espaços e
   comentários.
3. **O parser consome os tokens** (o lexer não sabe da gramática).
4. **O lexer manual** é mais didático; o **lexer gerado** (flex) é
   mais declarativo.
5. **Reporte erros léxicos** (string não terminada, caractere
   inválido).

## Onde isso aparece no CCS

- **`011_basic_lexer`**: o lexer do CCS BASIC.
- **Futuro**: o `012_basic_parser` (tokens → AST), e o
  `013_basic_executer` (AST → execução).

## Leitura recomendada

- Lexical analysis (Wikipedia):
  <https://en.wikipedia.org/wiki/Lexical_analysis>
- *Compilers: Principles, Techniques, and Tools* (o "Dragão"),
  Aho et al. — capítulo 3 (análise léxica).
- *flex* (ferramenta de lexer):
  <https://github.com/westes/flex>
- *lex & yacc*, John Levine et al. — o livro clássico sobre
  lex/flex.

---

arataca89@gmail.com

Aulas de programação
