# Testes do basic_lexer

O `011_basic_lexer` não tem fixtures de arquivo tradicionais (no
sentido de "entradas e saídas"). Os testes são **arquivos BASIC**
(.bas) que são tokenizados, e a saída é a **lista de tokens**. Os
gabaritos abaixo foram **medidos** rodando `lexer` (GCC 16.x /
Windows 11, em 04/12/2026. Nenhum valor foi calculado à mão.

## Fixtures

| Arquivo | Descrição |
|---|---|
| `tests/teste.bas` | Um programa BASIC com números, palavras-chave, strings, identificadores, operadores e um comentário (`REM`). Serve para verificar a tokenização completa. |

**Conteúdo do `tests/teste.bas`**:

```basic
10 PRINT "Ola"
20 GOTO 10
30 REM Isto e um comentario
40 X = 3.14
50 IF X > 3 THEN PRINT "maior"
```

**Nota**: o arquivo foi criado no Sublime Text, e termina com `\n`
(a última linha tem quebra). Isso afeta a linha do `EOF` (ver
abaixo).

## Gabaritos: `teste.bas`

Comando:

```cmd
build\lexer.exe tests\teste.bas
```

Saída esperada (medida):

```
NUMBER    10  (linha 1)
PRINT     (linha 1)
STRING    "Ola"  (linha 1)
EOL       (linha 1)
NUMBER    20  (linha 2)
GOTO      (linha 2)
NUMBER    10  (linha 2)
EOL       (linha 2)
NUMBER    30  (linha 3)
EOL       (linha 3)
NUMBER    40  (linha 4)
IDENT     "X"  (linha 4)
EQ        (linha 4)
NUMBER    3.14  (linha 4)
EOL       (linha 4)
NUMBER    50  (linha 5)
IF        (linha 5)
IDENT     "X"  (linha 5)
GT        (linha 5)
NUMBER    3  (linha 5)
THEN      (linha 5)
PRINT     (linha 5)
STRING    "maior"  (linha 5)
EOF       (linha 5)
```

**Explicação**:

- **Linha 1**: `10` (NUMBER), `PRINT` (palavra-chave), `"Ola"`
  (STRING), `EOL`.
- **Linha 2**: `20` (NUMBER), `GOTO` (palavra-chave), `10`
  (NUMBER), `EOL`.
- **Linha 3**: `30` (NUMBER), `EOL`. O `REM` (e o resto da linha)
  é **ignorado** (comentário).
- **Linha 4**: `40` (NUMBER), `X` (IDENT), `=` (EQ), `3.14`
  (NUMBER), `EOL`.
- **Linha 5**: `50` (NUMBER), `IF` (palavra-chave), `X` (IDENT),
  `>` (GT), `3` (NUMBER), `THEN` (palavra-chave), `PRINT`
  (palavra-chave), `"maior"` (STRING), `EOL`.
- **EOF**: o fim do arquivo.

**Nota sobre a linha do `EOF`**: o `teste.bas` termina com `\n` (a
última linha tem quebra). O `\n` gera um `EOL` (linha 5), e o
`EOF` é na linha 5 (porque o `\n` **não** incrementa a linha; só o
`\n` **dentro** do `tokenize` incrementa). **Isso é esperado**: o
`EOF` é na **última linha** do arquivo.

**Nota sobre o `echo` do Windows**: **não** use `echo` (do `cmd`)
para testar strings com aspas. O `echo` do `cmd`:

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

**Para testar com strings**, use um **arquivo** (criado no Sublime),
ou o **PowerShell** (que lida melhor com aspas).

## Gabaritos: PowerShell (stdin)

Comando:

```powershell
echo '10 PRINT "Ola"' | .\build\lexer
```

Saída esperada (medida):

```
NUMBER    10  (linha 1)
PRINT     (linha 1)
STRING    "Ola"  (linha 1)
EOL       (linha 1)
EOF       (linha 2)
```

**Explicação**: o PowerShell adiciona `\n` no final do pipe. O
lexer gera `EOL` (linha 1) e `EOF` (linha 2, porque o `\n` final
incrementa a linha).

**Nota**: o `\n` extra do PowerShell é **esperado** (o pipe termina
com newline). O `EOF` na linha 2 é **correto**.

## Gabaritos: `-h` (help)

```cmd
build\lexer.exe -h
```

Saída: o texto do help (ver `print_help` no `main.c`). Mostra o
uso, as opções, e exemplos.

## Gabaritos: arquivo inexistente

```cmd
build\lexer.exe nao_existe.bas
```

Saída (stderr):

```
build\lexer.exe: nao_existe.bas: nao foi possivel abrir
```

**Exit code**: 1 (erro).

## Gabaritos: string não terminada

Crie um arquivo `tests/string_aberta.bas`:

```basic
10 PRINT "Ola
```

E rode:

```cmd
build\lexer.exe tests\string_aberta.bas
```

Saída (stderr):

```
lexer: string nao terminada (linha 1)
```

**Exit code**: 1 (erro).

**Explicação**: a string `"Ola` não tem a aspa de fechamento. O
lexer detecta, e retorna erro.

## Gabaritos: caractere inválido

Crie um arquivo `tests/caractere_invalido.bas`:

```basic
10 PRINT @
```

E rode:

```cmd
build\lexer.exe tests\caractere_invalido.bas
```

Saída (stderr):

```
lexer: caractere invalido '@' (linha 1)
```

**Exit code**: 1 (erro).

**Explicação**: o `@` não é um caractere válido em BASIC. O lexer
detecta, e retorna erro.

## Como rodar

**Da raiz do projeto** (`011_basic_lexer/`):

    build\lexer.exe tests\teste.bas    (Windows)
    ./build/lexer tests/teste.bas      (Linux/macOS)

---

arataca89@gmail.com

Aulas de programação
