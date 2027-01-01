
#include "../include/parser.h"
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

static void append_ast(struct ast **head, struct ast *node)
{
    struct ast *temp;

    node->next=NULL;

    if(*head==NULL)
    {
        *head=node;
        return;
    }

    temp=*head;
    while(temp->next!=NULL)
        temp=temp->next;

    temp->next=node;
}
int parse_expression(struct token *tokens,int *index,int tokenCount)
{
    if(*index>=tokenCount)
    {
        printf("Expected value\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_IDENTIFIER ||
       tokens[*index].type==TOKEN_NUMBER ||
       tokens[*index].type==TOKEN_CHARACTER  )
    {
        printf("Valid value\n");
        (*index)++;
    }
    else
    {
        printf("Expected value\n");
        return 0;
    }

    while(1)
    {
        if(*index>=tokenCount)
        {
            printf("Valid expression\n");
            return 1;
        }

        if(tokens[*index].type==TOKEN_SEMICOLON ||
           tokens[*index].type==TOKEN_RPAREN)
        {
            printf("Valid expression\n");
            return 1;
        }
        if((tokens[*index-1].type==TOKEN_IDENTIFIER) && (strcmp(tokens[*index].name,"++")==0 || strcmp(tokens[*index].name,"--")==0))
        {
             printf("Valid expression\n");
             (*index)++;
             return 1;
        }
        if(tokens[*index].type==TOKEN_OPERATOR)
        {
            printf("Valid operator\n");
            (*index)++;
        }
        else
        {
            printf("Expected operator or end of expression\n");
            return 0;
        }

        if(*index>=tokenCount)
        {
            printf("Expected value\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_IDENTIFIER ||
           tokens[*index].type==TOKEN_NUMBER ||
           tokens[*index].type==TOKEN_CHARACTER)
        {
            printf("Valid value\n");
            (*index)++;
        }
        else
        {
            printf("Expected value\n");
            return 0;
        }
    }
}

int parse_for(struct token *tokens,int *index,int tokenCount,struct ast **head)
{
    if(*index>=tokenCount)
    {
        printf("Expected for\n");
        return 0;
    }

    if(strcmp(tokens[*index].name,"for")==0)
    {
        printf("Valid for\n");
        (*index)++;
    }
    else
    {
        printf("Expected for\n");
        return 0;
    }

    if(*index>=tokenCount)
    {
        printf("Expected (\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_LPAREN)
    {
        printf("Valid (\n");
        (*index)++;
    }
    else
    {
        printf("Expected (\n");
        return 0;
    }

    if(*index>=tokenCount)
    {
        printf("Expected initialization\n");
        return 0;
    }

    if(strcmp(tokens[*index].name,"int")==0 ||
       strcmp(tokens[*index].name,"float")==0 ||
       strcmp(tokens[*index].name,"char")==0)
    {
        struct ast *node=malloc(sizeof(struct ast));
        if(node==NULL)
            return 0;

        node->type=AST_DECLARATION;
        node->next=NULL;

        if(parse_declaration(tokens,index,tokenCount,1,node)==0)
        {
            free(node);
            return 0;
        }

        append_ast(head,node);
    }
    else if(tokens[*index].type==TOKEN_IDENTIFIER)
    {
        if(parse_expression(tokens,index,tokenCount)==0)
        {
            return 0;
        }

        if(*index>=tokenCount || tokens[*index].type!=TOKEN_SEMICOLON)
        {
            printf("Expected ;\n");
            return 0;
        }

        printf("Valid ;\n");
        (*index)++;
    }
    else if(tokens[*index].type==TOKEN_SEMICOLON)
    {
        printf("Valid empty initialization\n");
        (*index)++;
    }
    else
    {
        printf("Expected initialization\n");
        return 0;
    }

    if(*index>=tokenCount)
    {
        printf("Expected condition or ;\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_SEMICOLON)
    {
        printf("Valid empty condition\n");
        (*index)++;
    }
    else
    {
        if(parse_expression(tokens,index,tokenCount)==0)
        {
            return 0;
        }

        if(*index>=tokenCount || tokens[*index].type!=TOKEN_SEMICOLON)
        {
            printf("Expected ;\n");
            return 0;
        }

        printf("Valid ;\n");
        (*index)++;
    }

    if(*index>=tokenCount)
    {
        printf("Expected increment or )\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_RPAREN)
    {
        printf("Valid empty increment\n");
        (*index)++;
    }
    else
    {
        if(parse_expression(tokens,index,tokenCount)==0)
        {
            return 0;
        }

        if(*index>=tokenCount || tokens[*index].type!=TOKEN_RPAREN)
        {
            printf("Expected )\n");
            return 0;
        }

        printf("Valid )\n");
        (*index)++;
    }

    if(*index>=tokenCount)
    {
        printf("Expected {\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_LBRACE)
    {
        printf("Valid {\n");
        (*index)++;
    }
    else
    {
        printf("Expected {\n");
        return 0;
    }

    while(1)
    {
        if(*index>=tokenCount)
        {
            printf("Expected }\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_RBRACE)
        {
            printf("Valid }\n");
            (*index)++;
            return 1;
        }

        if(parse_statement(tokens,index,tokenCount,head)==0)
        {
            return 0;
        }
    }
}

int parse_while(struct token *tokens,int *index,int tokenCount,struct ast **head)
{
    if(strcmp(tokens[*index].name,"while")==0)
    {
        printf("Valid while\n");
    }
    else
    {
        printf("Expected while\n");
        return 0;
    }

    (*index)++;

    if(*index>=tokenCount)
    {
        printf("Expected (\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_LPAREN)
    {
        printf("Valid (\n");
    }
    else
    {
        printf("Expected (\n");
        return 0;
    }

    (*index)++;

    if(*index>=tokenCount)
    {
        printf("Expected value\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_IDENTIFIER ||
       tokens[*index].type==TOKEN_NUMBER ||
       tokens[*index].type==TOKEN_CHARACTER)
    {
        printf("Valid value\n");
    }
    else
    {
        printf("Expected value\n");
        return 0;
    }

    (*index)++;

    while(1)
    {
        if(*index>=tokenCount)
        {
            printf("Expected )\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_RPAREN)
        {
            printf("Valid while condition\n");
            (*index)++;
            break;
        }

        if(tokens[*index].type==TOKEN_OPERATOR)
        {
            printf("Valid operator\n");
            (*index)++;
        }
        else
        {
            printf("Expected operator or )\n");
            return 0;
        }

        if(*index>=tokenCount)
        {
            printf("Expected value\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_IDENTIFIER ||
           tokens[*index].type==TOKEN_NUMBER ||
           tokens[*index].type==TOKEN_CHARACTER)
        {
            printf("Valid value\n");
            (*index)++;
        }
        else
        {
            printf("Expected value\n");
            return 0;
        }
    }

    if(*index>=tokenCount)
    {
        printf("Expected {\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_LBRACE)
    {
        printf("Valid {\n");
        (*index)++;
    }
    else
    {
        printf("Expected {\n");
        return 0;
    }

    while(1)
    {
        if(*index>=tokenCount)
        {
            printf("Expected }\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_RBRACE)
        {
            printf("Valid }\n");
            (*index)++;
            return 1;
        }

        if(parse_statement(tokens,index,tokenCount,head)==0)
        {
            return 0;
        }
    }
}

int parse_if(struct token *tokens,int *index,int tokenCount,struct ast **head)
{
    if(strcmp(tokens[*index].name,"if")==0)
    {
        printf("Valid if\n");
    }
    else
    {
        printf("Expected if\n");
        return 0;
    }

    (*index)++;

    if(*index>=tokenCount)
    {
        printf("Expected (\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_LPAREN)
    {
        printf("Valid (\n");
    }
    else
    {
        printf("Expected (\n");
        return 0;
    }

    (*index)++;

    if(*index>=tokenCount)
    {
        printf("Expected value\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_IDENTIFIER ||
       tokens[*index].type==TOKEN_NUMBER ||
       tokens[*index].type==TOKEN_CHARACTER)
    {
        printf("Valid value\n");
    }
    else
    {
        printf("Expected value\n");
        return 0;
    }

    (*index)++;

    while(1)
    {
        if(*index>=tokenCount)
        {
            printf("Expected )\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_RPAREN)
        {
            printf("Valid if condition\n");
            (*index)++;
            break;
        }

        if(tokens[*index].type==TOKEN_OPERATOR)
        {
            printf("Valid operator\n");
            (*index)++;
        }
        else
        {
            printf("Expected operator or )\n");
            return 0;
        }

        if(*index>=tokenCount)
        {
            printf("Expected value\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_IDENTIFIER ||
           tokens[*index].type==TOKEN_NUMBER ||
           tokens[*index].type==TOKEN_CHARACTER)
        {
            printf("Valid value\n");
            (*index)++;
        }
        else
        {
            printf("Expected value\n");
            return 0;
        }
    }

    if(*index>=tokenCount)
    {
        printf("Expected {\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_LBRACE)
    {
        printf("Valid {\n");
        (*index)++;
    }
    else
    {
        printf("Expected {\n");
        return 0;
    }

    while(1)
    {
        if(*index>=tokenCount)
        {
            printf("Expected }\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_RBRACE)
        {
            printf("Valid }\n");
            (*index)++;
            break;
        }

        if(parse_statement(tokens,index,tokenCount,head)==0)
        {
            return 0;
        }
    }

    if(*index<tokenCount && strcmp(tokens[*index].name,"else")==0)
    {
        printf("valid start for else\n");
        (*index)++;

        if(*index>=tokenCount)
        {
            printf("Expected {\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_LBRACE)
        {
            printf("valid {\n");
            (*index)++;
        }
        else
        {
            printf("Expected {\n");
            return 0;
        }

        while(1)
        {
            if(*index>=tokenCount)
            {
                printf("Expected }\n");
                return 0;
            }

            if(tokens[*index].type==TOKEN_RBRACE)
            {
                printf("Valid }\n");
                (*index)++;
                return 1;
            }

            if(parse_statement(tokens,index,tokenCount,head)==0)
            {
                return 0;
            }
        }
    }

    return 1;
}

int parse_declaration(struct token *tokens,int *index,int tokenCount,int flag,struct ast *node)
{
    if(flag)
    {
    if(strcmp(tokens[*index].name,"int")==0 ||
       strcmp(tokens[*index].name,"float")==0 ||
       strcmp(tokens[*index].name,"char")==0 )
    {
        strcpy(node->datatype,tokens[*index].name);
        printf("Valid datatype\n");
    }
    else
    {
        printf("Not a datatype\n");
        return 0;
    }
       (*index)++;
    }
    if(*index>=tokenCount)
    {
        printf("Expected identifier\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_IDENTIFIER)
    {
        strcpy(node->name,tokens[*index].name);
        printf("Valid identifier\n");
    }
    else
    {
        printf("Expected identifier\n");
        return 0;
    }

    (*index)++;

    if(*index>=tokenCount)
    {
        printf("Expected assignment or semicolon\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_SEMICOLON)
    {
        printf("Valid statement\n");
        (*index)++;
        return 1;
    }

    if(tokens[*index].type==TOKEN_ASSIGNMENT)
    {
        printf("Valid assignment\n");
    }
   else if(strcmp(tokens[*index].name,"++")==0 || strcmp(tokens[*index].name,"--")==0)
    {
        printf("Valid  operator\n");
        (*index)++;
        if(*index>=tokenCount)
        {
            printf("Expected semicolon or operator\n");
            return 0;
        }
        else if(tokens[*index].type==TOKEN_SEMICOLON)
        {
            printf("Valid statement\n");
            (*index)++;
            return 1;
        }
        else
        {
            printf("Expected semicolon\n");
            return 0;
        }
    }
    else
    {
        printf("Expected assignment or semicolon\n");
        return 0;
    }

    (*index)++;

    if(*index>=tokenCount)
    {
        printf("Expected value\n");
        return 0;
    }

    if(tokens[*index].type==TOKEN_NUMBER ||
       tokens[*index].type==TOKEN_CHARACTER ||
       tokens[*index].type==TOKEN_IDENTIFIER)
    {
        printf("Valid value\n");
    }
    else
    {
        printf("Expected value\n");
        return 0;
    }

    (*index)++;

    do
    {
        if(*index>=tokenCount)
        {
            printf("Expected operator or semicolon\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_SEMICOLON)
        {
            printf("Valid statement\n");
            (*index)++;
            return 1;
        }

        if(tokens[*index].type==TOKEN_OPERATOR)
        {
            printf("Valid operator\n");
            (*index)++;
        }
        else
        {
            printf("Expected operator or semicolon\n");
            return 0;
        }

        if(*index>=tokenCount)
        {
            printf("Expected value\n");
            return 0;
        }

        if(tokens[*index].type==TOKEN_NUMBER ||
           tokens[*index].type==TOKEN_CHARACTER ||
           tokens[*index].type==TOKEN_IDENTIFIER)
        {
            printf("Valid value\n");
            (*index)++;
        }
        else
        {
            printf("Expected value\n");
            return 0;
        }

    }while(1);
}

int parse_statement(struct token *tokens,int *index,int tokenCount,struct ast **head)
{
    struct ast *node;
    int flag;

    if(*index>=tokenCount)
        return 0;

    if(strcmp(tokens[*index].name,"if")==0)
        return parse_if(tokens,index,tokenCount,head);

    if(strcmp(tokens[*index].name,"while")==0)
        return parse_while(tokens,index,tokenCount,head);

    if(strcmp(tokens[*index].name,"for")==0)
        return parse_for(tokens,index,tokenCount,head);

    if(strcmp(tokens[*index].name,"int")==0 ||
       strcmp(tokens[*index].name,"float")==0 ||
       strcmp(tokens[*index].name,"char")==0 ||
       tokens[*index].type==TOKEN_IDENTIFIER)
    {
        node=malloc(sizeof(struct ast));
        if(node==NULL)
            return 0;

        node->type=AST_DECLARATION;
        node->next=NULL;

        flag=(tokens[*index].type==TOKEN_KEYWORD)?1:0;

        if(parse_declaration(tokens,index,tokenCount,flag,node)==0)
        {
            free(node);
            return 0;
        }

        append_ast(head,node);
        return 1;
    }

    printf("Invalid statement\n");
    return 0;
}
