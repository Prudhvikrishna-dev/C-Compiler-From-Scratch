#ifndef LEXER_H
#define LEXER_H
#include <stdio.h>
#include <string.h>
enum Tokentype
{
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_ASSIGNMENT,
    TOKEN_OPERATOR,
    TOKEN_SEMICOLON,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_LBRACKET,
    TOKEN_RBRACKET,
    TOKEN_COMMA,
    TOKEN_STRING,
    TOKEN_CHARACTER,
    TOKEN_INVALID_CHARACTER,
    TOKEN_INVALID_STRING
};
struct token
{
    enum Tokentype type;
    char name[100];
};
struct token lex_number(FILE *fp,char ch);
struct token lex_word(FILE *fp,char ch);
struct token lex_assignment(FILE *fp,char ch);
struct token lex_operator(FILE *fp,char ch);
struct token lex_comparison(FILE *fp,char ch);
struct token lex_string(FILE *fp,char ch);
struct token lex_character(FILE *fp,char ch);
#endif