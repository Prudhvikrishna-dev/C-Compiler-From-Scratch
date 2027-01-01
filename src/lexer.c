#include "../include/lexer.h"
#include<stdio.h>
#include<string.h>
struct token lex_number(FILE *fp,char ch)
{
    struct token token;
    int i=0;
    token.name[i++]=ch;
    int c;
    while((c=fgetc(fp))!=EOF)
    {
        if(c>='0' && c<='9')
        {
            token.name[i++]=c;
        }
        else
        {
            token.name[i]='\0';
            token.type=TOKEN_NUMBER;
            fseek(fp,-1,SEEK_CUR);
            return token;
        }
    }
    token.name[i]='\0';
    token.type=TOKEN_NUMBER;
    return token;
}

struct token lex_word(FILE *fp,char ch)
{
    struct token token;
    int i=0;
    token.name[i++]=ch;
    int c;
    while((c=fgetc(fp))!=EOF)
    {
        if(!((c>='a' && c<='z') || (c>='A' && c<='Z') || (c>='0' && c<='9') || (c=='_')))
        {
            token.name[i]='\0';
            if(strcmp(token.name,"int")==0 ||
               strcmp(token.name,"float")==0 ||
               strcmp(token.name,"char")==0 ||
               strcmp(token.name,"return")==0 ||
               strcmp(token.name,"if")==0 ||
               strcmp(token.name,"else")==0 || strcmp(token.name,"while")==0)
            {
                token.type=TOKEN_KEYWORD;
            }
            else
            {
                token.type=TOKEN_IDENTIFIER;
            }
            fseek(fp,-1,SEEK_CUR);
            return token;
        }
        else
        {
            token.name[i++]=c;
        }
    }
    token.name[i]='\0';
    if(strcmp(token.name,"int")==0 ||
       strcmp(token.name,"float")==0 ||
       strcmp(token.name,"char")==0 ||
       strcmp(token.name,"return")==0 ||
       strcmp(token.name,"if")==0 ||
       strcmp(token.name,"else")==0 || strcmp(token.name,"while")==0)
    {
        token.type=TOKEN_KEYWORD;
    }
    else
    {
        token.type=TOKEN_IDENTIFIER;
    }
    return token;
}

struct token lex_assignment(FILE *fp,char ch)
{
    struct token token;
    int c=fgetc(fp);
    if(c=='=')
    {
        token.type=TOKEN_OPERATOR;
        token.name[0]=ch;
        token.name[1]=ch;
        token.name[2]='\0';
        return token;
    }
    else
    {
        token.name[0]=ch;
        token.name[1]='\0';
        token.type=TOKEN_ASSIGNMENT;
        fseek(fp,-1,SEEK_CUR);
        return token;
    }
}

struct token lex_operator(FILE *fp,char ch)
{
    struct token token;
    int c=fgetc(fp);
    if(c=='=')
    {
        token.name[0]=ch;
        token.name[1]=c;
        token.name[2]='\0';
        token.type=TOKEN_ASSIGNMENT;
        return token;
    }
    else if((ch== '+' && c=='+') || (ch== '-' && c=='-') )
    {
        token.name[0]=ch;
        token.name[1]=c;
        token.name[2]='\0';
        token.type=TOKEN_OPERATOR;
        return token;
    }
    else
    {
        token.name[0]=ch;
        token.name[1]='\0';
        token.type=TOKEN_OPERATOR;
        fseek(fp,-1,SEEK_CUR);
        return token;
    }
}

struct token lex_comparison(FILE *fp,char ch)
{
    struct token token;
    int c=fgetc(fp);
    if(c=='=')
    {
        token.name[0]=ch;
        token.name[1]=c;
        token.name[2]='\0';
        token.type=TOKEN_OPERATOR;
        return token;
    }
    else
    {
        token.name[0]=ch;
        token.name[1]='\0';
        token.type=TOKEN_OPERATOR;
        fseek(fp,-1,SEEK_CUR);
        return token;
    }
}

struct token lex_string(FILE *fp,char ch)
{
    struct token token;
    int c;
    int i=0;
    while((c=fgetc(fp))!=EOF)
    {
        if(c=='"')
        {
           token.name[i]='\0';
           token.type=TOKEN_STRING;
           return token;
        }
        else if(c=='\n')
        {
            token.name[i]='\0';
            token.type=TOKEN_INVALID_STRING;
            return token;
        }
        else
        {
            token.name[i++]=c;
        }
    }
    token.name[i]='\0';
    token.type=TOKEN_INVALID_STRING;
    return token;
}

struct token lex_character(FILE *fp,char ch)
{
    struct token token;
    int c;
    int i=0;
    while((c=fgetc(fp))!=EOF)
    {
        if(c=='\'')
        {
            token.name[i]='\0';
            if(i>1 || i==0)
            {
                token.type=TOKEN_INVALID_CHARACTER;
                return token;
            }
            else
            {
                token.type=TOKEN_CHARACTER;
                return token;
            }
        }
        else if(c=='\n')
        {
            token.name[i]='\0';
            token.type=TOKEN_INVALID_CHARACTER;
            return token;
        }
        else
        {
            token.name[i++]=c;
        }
    }
    token.name[i]='\0';
    token.type=TOKEN_INVALID_CHARACTER;
    return token;
}
