# Testes do hash_table

O `010_hash_table` não tem fixtures de arquivo tradicionais. Os
testes são **comandos de linha** (um por linha), e a saída esperada
é o que o `ht` produz. Os gabaritos abaixo foram **medidos**
rodando `ht` (GCC 16.x / Windows 11, em 03/12/2026). Nenhum valor foi
calculado à mão.

## Fixtures

| Arquivo | Descrição |
|---|---|
| `tests/comands.txt` | Uma sessão de comandos (put, get, print, count, free, count, quit). Serve para o modo batch (sem prompt). |

## Gabaritos: modo interativo (com prompt)

Comando:

```cmd
build\ht.exe
```

E digite os comandos:

```
put nome Joao
put idade 42
put cidade Recife
get nome
get idade
get cidade
put nome Maria
get nome
print
count
remove cidade
print
count
put cidade Brasilia
print
free
print
quit
```

Saída esperada (medida):

```
> put nome Joao
> put idade 42
> put cidade Recife
> get nome
Joao
> get idade
42
> get cidade
Recife
> put nome Maria
> get nome
Maria
> print
HashTable: 100 buckets, 3 entradas
  buckets[7]:
    "cidade" => "Recife"
  buckets[52]:
    "nome" => "Maria"
  buckets[68]:
    "idade" => "42"
> count
3
> remove cidade
removido: cidade
> print
HashTable: 100 buckets, 2 entradas
  buckets[52]:
    "nome" => "Maria"
  buckets[68]:
    "idade" => "42"
> count
2
> put cidade Brasilia
> print
HashTable: 100 buckets, 3 entradas
  buckets[7]:
    "cidade" => "Brasilia"
  buckets[52]:
    "nome" => "Maria"
  buckets[68]:
    "idade" => "42"
> free
tabela liberada
> print
HashTable: 100 buckets, 0 entradas
> quit
```

**Explicação**:

- **`put`**: insere (ou atualiza) o par.
- **`get`**: busca o valor.
- **`print`**: mostra a tabela (buckets e entradas).
- **`count`**: mostra o número de entradas.
- **`remove`**: remove a entrada.
- **`free`**: libera a tabela (e recria uma vazia).
- **`quit`**: sai.

**Nota**: o prompt `> ` aparece no modo interativo (o `stdin` é
um terminal).

## Gabaritos: `-s 5` (tabela pequena, com colisões)

Comando:

```cmd
build\ht.exe -s 5
```

E digite:

```
put nome Ze
put idade 45
put cidade Manaus
print
quit
```

Saída esperada (medida):

```
> put nome Ze
> put idade 45
> put cidade Manaus
> print
HashTable: 5 buckets, 3 entradas
  buckets[2]:
    "cidade" => "Manaus"
    "nome" => "Ze"
  buckets[3]:
    "idade" => "45"
> quit
```

**Explicação**: com 5 buckets, `"cidade"` e `"nome"` caíram no
**mesmo** bucket (2). O `print` mostra as duas entradas na lista
(encadeamento). **Isso confirma que o encadeamento funciona.**

## Gabaritos: modo batch (sem prompt)

Comando:

```cmd
build\ht.exe < tests\comands.txt
```

Saída esperada (medida):

```
Joao
42
Recife
HashTable: 100 buckets, 3 entradas
  buckets[7]:
    "cidade" => "Recife"
  buckets[52]:
    "nome" => "Joao"
  buckets[68]:
    "idade" => "42"
3
tabela liberada
0
```

**Explicação**: no modo batch, o prompt `> ` **não** aparece (o
`isatty` detectou que o `stdin` é um arquivo). Os comandos são
processados, e as saídas são as mesmas do modo interativo (sem o
prompt).

**Nota**: o `tests/comands.txt` tem os comandos:

```
put nome Joao
put idade 42
put cidade Recife
get nome
get idade
get cidade
print
count
free
count
quit
```

## Gabaritos: `-h` (help)

```cmd
build\ht.exe -h
```

Saída: o texto do help (ver `print_help` no `main.c`). Mostra as
opções, os comandos, e exemplos.

## Gabaritos: flag inválida

```cmd
build\ht.exe -x
```

Saída (stderr):

```
build\ht.exe: argumento invalido: '-x'
Tente 'build\ht.exe -h' para ajuda.
```

**Exit code**: 1 (erro).

## Gabaritos: `-s` inválido

```cmd
build\ht.exe -s abc
```

Saída (stderr):

```
build\ht.exe: -s: numero invalido
```

**Exit code**: 1 (erro).

## Nota sobre o `LINE_MAX`

O `LINE_MAX` é 1024. Se a linha for maior que 1023 caracteres, o
`fgets` trunca, e o resto fica no buffer. **Isso é aceitável** para
o escopo do `010_hash_table` (comandos são curtos). O `notes.md`
registra.

## Nota sobre o prompt

O prompt `> ` aparece **só no modo interativo** (quando o `stdin` é
um terminal). No modo batch (`< arquivo`), o prompt **não** aparece
(para não poluir a saída).

**Como funciona**: o `main` usa `isatty(fileno(stdin))` para
detectar se o `stdin` é um terminal. Se for, imprime o prompt. Se
não, não imprime.

## Como rodar

**Da raiz do projeto** (`010_hash_table/`):

    build\ht.exe                    (Windows)
    ./build/ht                      (Linux/macOS)

---

arataca89@gmail.com

Aulas de programação
