# A linguagem BASIC

> **BASIC** (Beginner's All-purpose Symbolic Instruction Code) é
> uma linguagem de programação criada em 1964 para **ensinar
> programação** a alunos não-técnicos. Foi a primeira linguagem de
> muitos programadores(inclusive deste que vos escreve), e influenciou gerações de linguagens.

## O que é BASIC

**BASIC** é uma linguagem de programação de **alto nível**,
criada por **John Kemeny** e **Thomas Kurtz** no **Dartmouth
College** (EUA), em **1964**.

**O nome**: *Beginner's All-purpose Symbolic Instruction Code*
(Código de Instruções Simbólicas de Uso Geral para Iniciantes).

**O objetivo**: ensinar programação a alunos **não-técnicos**
(artes, humanas, etc.), que não tinham experiência com
computadores. A linguagem precisava ser **simples** e
**acessível**.

## A história

### 1964: O nascimento

Kemeny e Kurtz criaram o BASIC no Dartmouth College, com o
objetivo de ensinar programação a todos os alunos (não só aos de
computação). O primeiro programa rodou em um **GE-225**, com um
**teletype** (um terminal de papel).

**A inovação**: o BASIC era **interpretado** (não compilado), e
**interativo** (o usuário digitava um comando, e via o resultado
imediatamente). Isso era **revolucionário** na época, quando a
maioria das linguagens era compilada em lote (batch).

### 1970s: A popularização

O BASIC se espalhou pelos **microcomputadores** dos anos 1970
(Altair 8800, Apple II, TRS-80, Commodore 64). A maioria dos
micros vinha com um **interpretador BASIC** na ROM.

**O Microsoft BASIC** (1975) foi o primeiro produto da Microsoft,
escrito por **Bill Gates** e **Paul Allen** para o Altair 8800.
Foi um sucesso enorme, e a Microsoft licenciou o BASIC para
vários fabricantes.

### 1980s: O auge

O BASIC estava em **quase todo** microcomputador dos anos 1980:

- **GW-BASIC** (MS-DOS): o BASIC do IBM PC.
- **QBasic** (MS-DOS): o BASIC do MS-DOS 5.0+.
- **Commodore BASIC** (Commodore 64): o BASIC do C64.
- **AppleSoft BASIC** (Apple II): o BASIC do Apple II.
- **BBC BASIC** (BBC Micro): o BASIC do BBC Micro.

**Milhões de pessoas** aprenderam a programar em BASIC nos anos
1980, e muitas se tornaram programadores profissionais.

### 1990s: O declínio

Com o avanço das **linguagens modernas** (C, C++, Java, Python),
o BASIC perdeu espaço. O **Visual Basic** (1991) da Microsoft
tentou modernizar a linguagem, mas era **muito diferente** do
BASIC clássico.

### Hoje

O BASIC **não é mais usado** em produção (exceto em **sistemas
legados** e em **educação**). Mas a **influência** do BASIC é
enorme:

- **Visual Basic** (e o **VBA** do Excel) ainda é usado.
- **Linguagens educacionais** (Scratch, etc.) devem algo ao
  BASIC.
- **A ideia de "linguagem para iniciantes"** é uma herança do
  BASIC.

## As características do BASIC clássico

### Linhas numeradas

Cada linha do programa tem um **número** (10, 20, 30, ...):

```basic
10 PRINT "Ola"
20 GOTO 10
```

**Por que**: o número da linha era usado para **editar** (substituir
uma linha), **navegar** (GOTO), e **organizar** o programa. O
interpretador guardava as linhas em **ordem numérica**.

**Hoje**: as linhas numeradas são consideradas **obsoletas** (as
linguagens modernas não usam), mas eram uma **conveniência** na
época (sem editor de texto, o número da linha era a forma de
editar).

### Comandos simples

O BASIC tem **poucos comandos**, e cada um faz **uma coisa**:

| Comando | O que faz |
|---|---|
| `PRINT` | Imprime na tela |
| `INPUT` | Lê do teclado |
| `LET` | Atribui um valor |
| `IF ... THEN ... ELSE` | Condicional |
| `GOTO` | Salta para uma linha |
| `GOSUB` / `RETURN` | Chama/retorna de uma sub-rotina |
| `FOR ... TO ... STEP ... NEXT` | Loop |
| `END` | Termina o programa |
| `REM` | Comentário |

**Exemplo**:

```basic
10 PRINT "Qual e o seu nome?"
20 INPUT NOME$
30 PRINT "Ola, "; NOME$
40 END
```

### Tipos de variáveis

O BASIC clássico tem **poucos tipos**:

- **Números** (ponto flutuante, sem distinção entre inteiro e
  float).
- **Strings** (terminadas em `$`, ex.: `NOME$`).

**A distinção**: o `$` no final do nome indica que a variável é
uma **string**. Sem `$`, é um **número**.

**Hoje**: as linguagens modernas têm **muitos tipos** (`int`,
`float`, `double`, `char`, `bool`, etc.). O BASIC simplificou (só
número e string).

### Interpretado (não compilado)

O BASIC clássico era **interpretado** (o programa era lido e
executado linha por linha, sem gerar um executável).

**Vantagem**: mais **interativo** (o usuário via o resultado
imediatamente, e podia testar comandos um por um).

**Desvantagem**: mais **lento** (a interpretação é mais lenta que
a execução de código compilado).

**Hoje**: a maioria das linguagens é **compilada** (ou **JIT
compiled**). Mas o BASIC foi **pioneiro** na ideia de linguagem
**interativa**.

## A sintaxe básica

### `PRINT`

Imprime na tela:

```basic
10 PRINT "Ola, mundo!"
20 PRINT 42
30 PRINT X + Y
```

### `INPUT`

Lê do teclado:

```basic
10 INPUT NOME$
20 INPUT IDADE
```

### `LET` (ou atribuição direta)

Atribui um valor:

```basic
10 LET X = 42
20 LET NOME$ = "Joao"
```

**Nota**: o `LET` é **opcional** na maioria dos BASICs. `X = 42`
funciona.

### `IF ... THEN ... ELSE`

Condicional:

```basic
10 IF X > 0 THEN PRINT "positivo" ELSE PRINT "negativo"
```

### `GOTO`

Salta para uma linha:

```basic
10 PRINT "Ola"
20 GOTO 10
```

**Cuidado**: o `GOTO` pode criar **loops infinitos** (e o código
fica **difícil de ler**). As linguagens modernas **evitam** o
`GOTO` (a programação estruturada o substituiu por `if`, `while`,
`for`, etc.).

### `FOR ... NEXT`

Loop:

```basic
10 FOR I = 1 TO 10
20 PRINT I
30 NEXT I
```

### `GOSUB` / `RETURN`

Chama uma sub-rotina:

```basic
10 GOSUB 100
20 END
100 PRINT "Sub-rotina"
110 RETURN
```

### `REM` (comentário)

Comentário (ignorado pelo interpretador):

```basic
10 REM Isto e um comentario
20 PRINT "Ola"
```

**Alternativa**: `'` (aspa simples) também inicia um comentário:

```basic
10 ' Isto e um comentario
20 PRINT "Ola"
```

## Os dialetos do BASIC

O BASIC **nunca** foi padronizado (há **muitos** dialetos). Os
mais conhecidos:

- **Microsoft BASIC** (1975): o primeiro produto da Microsoft.
- **GW-BASIC** (1983): o BASIC do IBM PC (MS-DOS).
- **QBasic** (1991): o BASIC do MS-DOS 5.0+.
- **QuickBASIC** (1985): o BASIC compilado da Microsoft.
- **Visual Basic** (1991): o BASIC moderno da Microsoft (com
  orientação a objetos).
- **VBA** (1993): o Visual Basic for Applications (usado no
  Excel, Word, etc.).
- **Commodore BASIC** (1980): o BASIC do Commodore 64.
- **AppleSoft BASIC** (1977): o BASIC do Apple II.
- **BBC BASIC** (1981): o BASIC do BBC Micro.

**Cada dialeto** tem **diferenças** (comandos, funções,
sintaxe). Isso tornou o BASIC **difícil de portar** entre
máquinas.

## Onde o BASIC é usado hoje

- **Educação**: algumas escolas ainda usam BASIC (ou variantes)
  para ensinar programação.
- **Sistemas legados**: alguns sistemas antigos (bancos,
  indústrias) ainda rodam BASIC.
- **VBA** (Excel, Word): o VBA é uma variante do Visual Basic,
  usada para automação em escritórios.
- **Visual Basic .NET**: a versão moderna do Visual Basic (parte
  do .NET).
- **Hobby**: alguns programadores ainda escrevem BASIC por
  diversão.

## O CCS BASIC

O **CCS BASIC** é o interpretador BASIC do CCS. Ele **não** é um
BASIC completo (como o QBasic ou o Visual Basic). É um **BASIC
mínimo**, para ser **didático**.

**O que o CCS BASIC vai ter**:

- **Números** (inteiros e floats).
- **Strings**.
- **Variáveis** (número e string).
- **Comandos**: `PRINT`, `INPUT`, `LET`, `IF ... THEN ...
  ELSE`, `GOTO`, `GOSUB ... RETURN`, `FOR ... NEXT`, `END`,
  `REM`.
- **Operadores**: `+`, `-`, `*`, `/`, `=`, `<`, `>`, `<=`, `>=`,
  `<>`.
- **Linhas numeradas** (como o BASIC clássico).

**O que o CCS BASIC NÃO vai ter** (por enquanto):

- **Funções built-in** (`SIN`, `COS`, `ABS`, etc.).
- **Arrays**.
- **Strings com escapes** (`\"`, `\n`, etc.).
- **Orientação a objetos**.
- **Gráficos** (só texto).

**Os projetos do CCS BASIC**:

- **`011_basic_lexer`**: análise léxica (tokens).
- **`012_basic_parser`**: análise sintática (AST).
- **`013_basic_executer`**: execução.
- **`014_basic_repl`**: o REPL que integra tudo.

**O `011_basic_lexer`** é o **primeiro passo**: transforma o
código BASIC em tokens. Os próximos passos (parser e executer)
usam os tokens.

**Ver** [lexer.md](lexer.md) para a explicação do lexer.

## A influência do BASIC

O BASIC influenciou **gerações** de linguagens e programadores:

- **Linguagens educacionais** (Scratch, etc.) devem algo ao
  BASIC.
- **A ideia de "linguagem para iniciantes"** é uma herança do
  BASIC.
- **O Visual Basic** (e o VBA) ainda é usado em automação de
  escritórios.
- **Muitos programadores** (incluindo o autor deste texto)
  começaram com BASIC.

**Curiosidade**: o **primeiro produto da Microsoft** foi um
interpretador BASIC (para o Altair 8800, em 1975). Bill Gates e
Paul Allen escreveram o código.

## Resumo

| Conceito | O que é |
|---|---|
| **BASIC** | Linguagem criada em 1964, para ensinar programação. |
| **Linhas numeradas** | Cada linha tem um número (10, 20, 30). |
| **Interpretado** | Executado linha por linha, sem gerar executável. |
| **Tipos** | Número e string (esta com `$`). |
| **Comandos** | `PRINT`, `INPUT`, `LET`, `IF`, `GOTO`, `GOSUB`, `FOR`, `END`, `REM`. |
| **Dialetos** | Microsoft BASIC, GW-BASIC, QBasic, Visual Basic, etc. |
| **CCS BASIC** | O interpretador BASIC do CCS (didático). |

**Regras**:

1. **O BASIC foi criado para ensinar** (linguagem simples e
   acessível).
2. **As linhas numeradas** eram uma conveniência da época (hoje,
   obsoletas).
3. **O BASIC é interpretado** (interativo, mas mais lento).
4. **Há muitos dialetos** (o BASIC nunca foi padronizado).
5. **O CCS BASIC é um BASIC mínimo**, para ser didático.

## Onde isso aparece no CCS

- **`011_basic_lexer`**: o lexer do CCS BASIC.
- **Futuro**: `basic_parser`, `basic_executer`,
  `basic_repl`.

## Leitura recomendada

- BASIC (Wikipedia):
  <https://en.wikipedia.org/wiki/BASIC>
- *Back to BASIC*, John Kemeny e Thomas Kurtz — o livro original.
- *BASIC Computer Games*, David Ahl — uma coletânea clássica de
  jogos em BASIC (1973).
- *The BASIC Handbook*, David Lien — uma referência completa.

---

arataca89@gmail.com

Aulas de programação
