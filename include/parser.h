#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"
enum node_type
{
    AST_DECLARATION
};

struct ast
{
    enum node_type type;
    char datatype[20];
    char name[100];
    struct ast *next;
};
int parse_declaration(struct token *tokens,int *index,int tokenCount,int flag,struct ast *node);
int parse_if(struct token *tokens,int *index,int tokenCount,struct ast **head);
int parse_statement(struct token *tokens,int *index,int tokenCount,struct ast **head);
int parser_while(struct token *tokens,int *index,int tokenCount,struct ast **head);
int parse_expression(struct token *tokens,int *index,int tokenCount);
int parse_for(struct token *tokens,int *index,int tokenCount,struct ast **head);
#endif