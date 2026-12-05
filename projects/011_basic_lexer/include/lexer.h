#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

/* Tipos de token. */
typedef enum {
    TOKEN_NUMBER,
    TOKEN_IDENT,
    TOKEN_STRING,
    /* Palavras-chave */
    TOKEN_PRINT,
    TOKEN_INPUT,
    TOKEN_IF,
    TOKEN_THEN,
    TOKEN_ELSE,
    TOKEN_GOTO,
    TOKEN_GOSUB,
    TOKEN_RETURN,
    TOKEN_FOR,
    TOKEN_TO,
    TOKEN_STEP,
    TOKEN_NEXT,
    TOKEN_END,
    TOKEN_LET,
    /* Operadores */
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_EQ,
    TOKEN_LT,
    TOKEN_GT,
    TOKEN_LE,
    TOKEN_GE,
    TOKEN_NE,
    /* Pontuação */
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_COMMA,
    TOKEN_COLON,
    /* Especiais */
    TOKEN_EOL,
    TOKEN_EOF
} TokenType;

/* Um token. */
typedef struct {
    TokenType type;
    char *lexeme;      /* o texto do token (ex.: "PRINT", "10", "Ola") */
    double number;     /* se type == TOKEN_NUMBER */
    int line;          /* a linha onde o token apareceu (para erros) */
} Token;

/* Lista de tokens. */
typedef struct {
    Token *items;
    size_t count;
    size_t capacity;
} TokenList;

/* Inicializa a lista (vazia). */
void token_list_init(TokenList *list);

/* Libera a lista (e os lexemes). */
void token_list_free(TokenList *list);

/* Adiciona um token à lista (com realloc, se necessário).
 * Retorna 0 em sucesso, -1 em erro. */
int token_list_add(TokenList *list, Token token);

/* Tokeniza o código-fonte `source`, preenchendo `out`.
 * Retorna 0 em sucesso, -1 em erro. */
int tokenize(const char *source, TokenList *out);

/* Retorna o nome do tipo (para debug). */
const char *token_type_name(TokenType type);

/* Imprime um token (para debug). */
void token_print(const Token *token);

#endif /* LEXER_H */