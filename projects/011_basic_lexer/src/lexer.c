#include "lexer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Lista de palavras-chave (tipo, texto). */
typedef struct {
    const char *word;
    TokenType type;
} Keyword;

static const Keyword keywords[] = {
    { "PRINT",  TOKEN_PRINT  },
    { "INPUT",  TOKEN_INPUT  },
    { "IF",     TOKEN_IF     },
    { "THEN",   TOKEN_THEN   },
    { "ELSE",   TOKEN_ELSE   },
    { "GOTO",   TOKEN_GOTO   },
    { "GOSUB",  TOKEN_GOSUB  },
    { "RETURN", TOKEN_RETURN },
    { "FOR",    TOKEN_FOR    },
    { "TO",     TOKEN_TO     },
    { "STEP",   TOKEN_STEP   },
    { "NEXT",   TOKEN_NEXT   },
    { "END",    TOKEN_END    },
    { "LET",    TOKEN_LET    },
};

#define NUM_KEYWORDS (sizeof keywords / sizeof keywords[0])

void token_list_init(TokenList *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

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

const char *token_type_name(TokenType type)
{
    switch (type) {
    case TOKEN_NUMBER:  return "NUMBER";
    case TOKEN_IDENT:   return "IDENT";
    case TOKEN_STRING:  return "STRING";
    case TOKEN_PRINT:   return "PRINT";
    case TOKEN_INPUT:   return "INPUT";
    case TOKEN_IF:      return "IF";
    case TOKEN_THEN:    return "THEN";
    case TOKEN_ELSE:    return "ELSE";
    case TOKEN_GOTO:    return "GOTO";
    case TOKEN_GOSUB:   return "GOSUB";
    case TOKEN_RETURN:  return "RETURN";
    case TOKEN_FOR:     return "FOR";
    case TOKEN_TO:      return "TO";
    case TOKEN_STEP:    return "STEP";
    case TOKEN_NEXT:    return "NEXT";
    case TOKEN_END:     return "END";
    case TOKEN_LET:     return "LET";
    case TOKEN_PLUS:    return "PLUS";
    case TOKEN_MINUS:   return "MINUS";
    case TOKEN_STAR:    return "STAR";
    case TOKEN_SLASH:   return "SLASH";
    case TOKEN_EQ:      return "EQ";
    case TOKEN_LT:      return "LT";
    case TOKEN_GT:      return "GT";
    case TOKEN_LE:      return "LE";
    case TOKEN_GE:      return "GE";
    case TOKEN_NE:      return "NE";
    case TOKEN_LPAREN:  return "LPAREN";
    case TOKEN_RPAREN:  return "RPAREN";
    case TOKEN_COMMA:   return "COMMA";
    case TOKEN_COLON:   return "COLON";
    case TOKEN_EOL:     return "EOL";
    case TOKEN_EOF:     return "EOF";
    }
    return "?";
}

void token_print(const Token *token)
{
    printf("%-8s", token_type_name(token->type));
    if (token->type == TOKEN_NUMBER)
        printf("  %g", token->number);
    else if (token->lexeme)
        printf("  \"%s\"", token->lexeme);
    printf("  (linha %d)\n", token->line);
}

/* Helper: verifica se `c` é um caractere de identificador
 * (letra, dígito ou underscore). */
static int is_ident_char(int c)
{
    return isalnum(c) || c == '_';
}

/* Helper: verifica se `c` pode iniciar um identificador. */
static int is_ident_start(int c)
{
    return isalpha(c) || c == '_';
}

/* Helper: converte string para maiúsculas (para comparar com
 * palavras-chave). Retorna uma string alocada. */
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

/* Helper: busca uma palavra-chave (case-insensitive).
 * Retorna o tipo, ou -1 se não for palavra-chave. */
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

int tokenize(const char *source, TokenList *out)
{
    size_t i = 0;
    int line = 1;

    while (source[i] != '\0') {
        char c = source[i];

        /* Espaços em branco: pula (mas \n conta como linha). */
        if (c == ' ' || c == '\t' || c == '\r') {
            i++;
            continue;
        }

        /* Fim de linha. */
        if (c == '\n') {
            Token t = { TOKEN_EOL, NULL, 0, line };
            if (token_list_add(out, t) != 0)
                return -1;
            line++;
            i++;
            continue;
        }

        /* Comentário: REM ou ' até o fim da linha. */
        if (c == '\'') {
            while (source[i] != '\0' && source[i] != '\n')
                i++;
            continue;
        }
        if (c == 'R' || c == 'r') {
            /* Verifica se é REM (case-insensitive). */
            if ((source[i+1] == 'E' || source[i+1] == 'e') &&
                (source[i+2] == 'M' || source[i+2] == 'm') &&
                !is_ident_char((unsigned char)source[i+3])) {
                while (source[i] != '\0' && source[i] != '\n')
                    i++;
                continue;
            }
        }

        /* Número. */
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
            size_t len = i - start;
            char *lexeme = malloc(len + 1);
            if (!lexeme)
                return -1;
            memcpy(lexeme, source + start, len);
            lexeme[len] = '\0';

            Token t;
            t.type = TOKEN_NUMBER;
            t.lexeme = lexeme;

            char *end;
            t.number = strtod(lexeme, &end);

            if (*end != '\0') {
                fprintf(stderr, "lexer: numero invalido '%s' (linha %d)\n",
                lexeme, line);
                free(lexeme);
                return -1;
            }

            t.line = line;
            if (token_list_add(out, t) != 0) {
                free(lexeme);
                return -1;
            }
            continue;
        }

        /* Identificador ou palavra-chave. */
        if (is_ident_start((unsigned char)c)) {
            size_t start = i;
            while (is_ident_char((unsigned char)source[i]))
                i++;
            size_t len = i - start;
            char *lexeme = malloc(len + 1);
            if (!lexeme)
                return -1;
            memcpy(lexeme, source + start, len);
            lexeme[len] = '\0';

            int kw = lookup_keyword(lexeme);
            Token t;
            if (kw >= 0) {
                t.type = (TokenType)kw;
                free(lexeme);
                t.lexeme = NULL;
            } else {
                t.type = TOKEN_IDENT;
                t.lexeme = lexeme;
            }
            t.number = 0;
            t.line = line;
            if (token_list_add(out, t) != 0) {
                free(t.lexeme);
                return -1;
            }
            continue;
        }

        /* String (com aspas duplas). */
        if (c == '"') {
            i++;
            size_t start = i;
            while (source[i] != '\0' && source[i] != '"' && source[i] != '\n')
                i++;
            if (source[i] != '"') {
                fprintf(stderr, "lexer: string nao terminada (linha %d)\n", line);
                return -1;
            }
            size_t len = i - start;
            char *lexeme = malloc(len + 1);
            if (!lexeme)
                return -1;
            memcpy(lexeme, source + start, len);
            lexeme[len] = '\0';
            i++;   /* pula a aspa de fechamento */

            Token t = { TOKEN_STRING, lexeme, 0, line };
            if (token_list_add(out, t) != 0) {
                free(lexeme);
                return -1;
            }
            continue;
        }

        /* Operadores e pontuação (um ou dois caracteres). */
        Token t;
        t.lexeme = NULL;
        t.number = 0;
        t.line = line;

        switch (c) {
        case '+': t.type = TOKEN_PLUS;  i++; break;
        case '-': t.type = TOKEN_MINUS; i++; break;
        case '*': t.type = TOKEN_STAR;  i++; break;
        case '/': t.type = TOKEN_SLASH; i++; break;
        case '(': t.type = TOKEN_LPAREN; i++; break;
        case ')': t.type = TOKEN_RPAREN; i++; break;
        case ',': t.type = TOKEN_COMMA;  i++; break;
        case ':': t.type = TOKEN_COLON;  i++; break;
        case '=': t.type = TOKEN_EQ; i++; break;
        case '<':
            if (source[i+1] == '=') { t.type = TOKEN_LE; i += 2; }
            else if (source[i+1] == '>') { t.type = TOKEN_NE; i += 2; }
            else { t.type = TOKEN_LT; i++; }
            break;
        case '>':
            if (source[i+1] == '=') { t.type = TOKEN_GE; i += 2; }
            else { t.type = TOKEN_GT; i++; }
            break;
        default:
            fprintf(stderr, "lexer: caractere invalido '%c' (linha %d)\n",
                    c, line);
            return -1;
        }
        if (token_list_add(out, t) != 0)
            return -1;
    }

    /* Token de EOF. */
    Token eof = { TOKEN_EOF, NULL, 0, line };
    if (token_list_add(out, eof) != 0)
        return -1;

    return 0;
}