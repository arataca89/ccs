# CCS — C Collection Software

> C não é apenas uma linguagem: é a ferramenta com que se constroem
> ferramentas. Este repositório reúne softwares escritos em C para
> mostrar, com código real, o que a linguagem ainda faz — e continuará
> fazendo.

## O que é isto

O CCS é uma coleção de projetos em C, cada um autocontido, portável
e documentado. O objetivo é didático: mostrar a estudantes e
programadores que C, nascida em 1972, continua sendo a base dos
sistemas que usamos todos os dias — sistemas operacionais, bancos
de dados, servidores web, compiladores, ferramentas de linha de
comando.

Cada projeto traz:

- Código-fonte comentado e modularizado.
- Um `README.md` explicando o que o software faz e onde ele é usado
  na vida real.
- Um `notes.md` com as decisões de implementação, os bugs
  encontrados e os aprendizados.
- Testes em `tests/`, com gabaritos **medidos** (não calculados à
  mão) e um `tests/README.md` explicando cada fixture.

## Índice de projetos

| # | Projeto | Categoria | O que demonstra |
|---|---|---|---|
| 001 | [wc](projects/001_wc/) | Utilitário de linha de comando | Contador de linhas, palavras e bytes. Streams, `EOF`, máquina de estados, portabilidade Windows/Linux. |
| 002 | [cat](projects/002_cat/) | Utilitário de linha de comando | Concatenação e transformação de texto. Parsing manual de flags, máquina de estados, lookahead de 1 caractere, composição de transformações. |
| 003 | [grep](projects/003_grep/) | Utilitário de linha de comando | Busca de padrão em linhas. Alocação dinâmica (`malloc`/`realloc`), `size_t`, busca literal, código de retorno POSIX. |
| 004 | [list](projects/004_linked_list/) | Estrutura de dados | Lista ligada simples. Ponteiros intensivos, `malloc`/`free` estruturados, `struct Node **`, CLI interativa com `isatty` e `fflush`. |
| 005 | [getopt](projects/005_getopt/) | Utilitário de linha de comando | Parsing de flags POSIX. Variáveis globais, `static` local, `--`, flags agrupadas, argumentos colados/separados. |
| 006 | [hexdump](projects/006_hexdump/) | Ferramenta de sistema | Visualizador hexadecimal. Leitura binária (`fread`), formatação hex, ASCII imprimível, `fseek`, `ferror`. |
| 007 | [string_utils](projects/007_string_utils/) | Utilitário de linha de comando | Funções de string (`strdup`, `strtrim`, `strsplit`, etc.). `malloc`/`free`, `memcpy`, aritmética de ponteiros, `ptrdiff_t`. |
| 008 | [rle](projects/008_rle/) | Ferramenta de sistema | Compressão RLE (Run-Length Encoding). Leitura/escrita binária, `_setmode`, `ferror`, detecção de corrupção. |
| 009 | [snake](projects/009_snake/) | Jogos e gráficos em terminal | Jogo da cobrinha em ASCII. Terminal (ANSI, `conio.h`/`termios`), input não-bloqueante, fila circular, `malloc`/`free`, `enum`/`struct`. |
| 010 | [hash_table](projects/010_hash_table/) | Estrutura de dados | Tabela hash com encadeamento. Função de hash (djb2), colisões, `malloc`/`free`, `strdup`, prompt. |
| 011 | [basic_lexer](projects/011_basic_lexer/) | Linguagens e parsers | Lexer para o CCS BASIC. Análise léxica, máquina de estados, `enum`/`struct`, `malloc`/`realloc`, `read_all` com doubling. |

*(novos projetos serão adicionados ao longo do tempo — ver
[sumário detalhado](projects/README.md))*

## Como compilar qualquer projeto

Todos usam CMake. Requer CMake ≥ 3.16 e um compilador C11 (GCC,
Clang ou MSVC).

```bash
cd projects/001_wc      # ou qualquer outro projeto
cmake -S . -B build
cmake --build build
```

No Windows com TDM-GCC, use o gerador MinGW:

```cmd
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

O executável fica em `build/<nome>` (Linux/macOS) ou
`build/<nome>.exe` (Windows). Cada projeto tem seu próprio
`README.md` com instruções específicas.

## Filosofia do repositório

- **Portabilidade de verdade**: o código compila e se comporta de
  forma coerente em Windows, Linux e macOS. Nada de `#ifdef` gratuito.
- **C padrão**: C11, sem extensões de compilador. Se compila limpo
  com `-Wall -Wextra -Wpedantic` (GCC/Clang) e `/W4` (MSVC), é C
  padrão de verdade.
- **Gabaritos medidos**: os resultados esperados dos testes são
  medidos rodando o próprio programa no arquivo commitado, nunca
  calculados à mão.
- **Registro do aprendizado**: cada projeto tem um `notes.md` com
  as dúvidas, os tropeços, os bugs e as descobertas. Aprender C é
  também aprender *como* se aprende C.
- **Decisões documentadas**: quando há trade-off (ex.: converter
  CRLF automaticamente ou só com flag), a escolha é registrada no
  `notes.md` com as alternativas consideradas e o porquê.

## Documentos

Textos transversais, que valem por si (podem ser lidos fora do
contexto de um projeto específico):

- [Por que C ainda importa](docs/why-c.md) — resposta às objeções
  comuns ("C é antiga", "C é difícil", "C é insegura").
- [Linha do tempo de C](docs/history.md) — de ALGOL a C23.
- [Máquina de estados](docs/state-machine.md) — o conceito, com
  exemplos no `wc`, no `cat` e em lexers.
- [Lookahead](docs/lookahead.md) — o conceito, com exemplos no
  `cat -U` e em lexers.
- [Listas ligadas](docs/linked-list.md) — o conceito, com exemplos
  em C e os erros mais comuns.
- [Complexidade](docs/complexity.md) — o que significa O(n), como
  identificar e comparar, sem a teoria chata.
- [Padrões de C](docs/patterns.md) — padrões que programadores
  experientes usam, mas os livros não citam.
- [Especificadores de formato do `printf`](docs/format-specifiers.md)
  — `%d`, `%zu`, `%02x`, `%08lx`, e os outros.
- [Tabela ASCII](docs/ascii-table.md) — os caracteres imprimíveis
  (32–126), os de controle, e a faixa estendida.
- [`ferror`](docs/ferror.md) — para que serve, quando usar, onde
  colocar.
- [Por que usar funções `static`](docs/static.md) — os três
  significados de `static`, e por que usar em helpers internos.
- [Design de CLI](docs/cli-design.md) — flags, comandos e modo
  interativo; exit codes, help, prompt e `isatty`.
- [`const` com ponteiros](docs/const-pointers.md) — onde o
  `const` afeta: o dado ou o ponteiro.
- [`argc` e `argv`](docs/argc-argv.md) — os argumentos do `main`,
  como o shell os passa, e como percorrê-los.
- [`extern`](docs/extern.md) — declarar sem definir, e por que o
  linker reclama.
- [Aritmética de ponteiros](docs/pointer-arithmetic.md) — somar,
  subtrair e comparar endereços; o tipo `ptrdiff_t`.
- [Compressão de dados](docs/compression.md) — o que é, como
  funciona, RLE, LZ77, Huffman, DEFLATE, e compressão com perda.
- [Fila circular](docs/circular-queue.md) — o conceito, com
  exemplos e a ligação com o `snake.c`.
- [Input não-bloqueante](docs/non-blocking-input.md) — o que é, por
  que o Snake precisa, `_kbhit`/`_getch` no Windows, `VMIN =
  0`/`read` no Linux/macOS.
- [Cores ANSI](docs/ansi-colors.md) — os códigos de escape das
  cores.
- [`#define`, `enum` e `struct`](docs/define-enum-struct.md) — como
  o Snake usa cada um.
- [`malloc`](docs/malloc-when.md) — quando usar `malloc`.
- [Funções de terminal](docs/terminal-functions.md) — as funções
  dependentes de plataforma.
- [Tabela hash](docs/hash-table.md) — o que é, para que serve,
  onde é usada, como funciona (função de hash, buckets, colisões,
  encadeamento).
- [Função de hash](docs/hash-function.md) — o que é, as
  propriedades, djb2, o shift `(hash << 5) + hash`, colisões.
- [Lexer](docs/lexer.md) — o que é, o que faz, onde é usado na vida real.
- [BASIC](docs/basic.md) — a linguagem BASIC (história, sintaxe, dialetos).
- [Guia de estilo do CCS](docs/style-guide.md) — convenções de
  código para todos os projetos.
- [Compilando um projeto do CCS](docs/compilando.md) — template
  de `CMakeLists.txt` e comandos para TDM-GCC, GCC/Clang e MSVC.
- [Referência C](docs/reference/README.md) — funções, macros e
  tipos da libc usados no CCS, em português.

## Licença

MIT. Ver [LICENSE](LICENSE).

---

arataca89@gmail.com

Aulas de programação
