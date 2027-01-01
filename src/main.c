
#include "../include/lexer.h"
#include "../include/parser.h"
#include<stdio.h>
void print_type(int type,char *name)
{
    if(type==0)
    {
        printf("Type: KEYWORD, Name: %s\n",name);
    }
    else if(type==1)
    {
        printf("Type: IDENTIFIER, Name: %s\n",name);
    }
    else if(type==2)
    {
        printf("Type: NUMBER, Name: %s\n",name);
    }
    else if(type==3)
    {
        printf("Type: ASSIGNMENT, Name: %s\n",name);
    }
    else if(type==4)
    {
        printf("Type: OPERATOR, Name: %s\n",name);
    }
    else if(type==5)
    {
        printf("Type: SEMICOLON, Name: %s\n",name);
    }
    else if(type==6)
    {
        printf("Type: LEFTPARENTHESIS, Name: %s\n",name);
    }
    else if(type==7)
    {
        printf("Type: RIGHTPARENTHESIS, Name: %s\n",name);
    }
    else if(type==8)
    {
        printf("Type: LEFTBRACE, Name: %s\n",name);
    }
    else if(type==9)
    {
        printf("Type: RIGHTBRACE, Name: %s\n",name);
    }
    else if(type==10)
    {
        printf("Type: LEFTBRACKET, Name: %s\n",name);
    }
    else if(type==11)
    {
        printf("Type: RIGHTBRACKET, Name: %s\n",name);
    }
    else if(type==12)
    {
        printf("Type: COMMA, Name: %s\n",name);
    }
    else if(type==13)
    {
        printf("Type: STRING, Name: %s\n",name);
    }
    else if(type==14)
    {
        printf("Type: CHARACTER, Name: %s\n",name);
    }
    else if(type==15)
    {
        printf("Type: INVALID CHARACTER, Name: %s\n",name);
    }
    else if(type==16)
    {
        printf("Type: INVALID STRING, Name: %s\n",name);
    }
}

int main()
{
    struct token token;
    struct token tokens[100];
    int tokenCount=0;

    FILE *fp=fopen("../tests/testcase1.c","r");
    if(fp==NULL)
    {
        printf("Error opening the file");
        return 1;
    }

    int c;
    while((c=fgetc(fp))!=EOF)
    {
        if(c>='0' && c<='9')
        {
            token=lex_number(fp,c);
            tokens[tokenCount++]=token;
        }
        else if((c>='a' && c<='z') || (c>='A' && c<='Z') || c=='_')
        {
            token=lex_word(fp,c);
            tokens[tokenCount++]=token;
        }
        else if(c=='=')
        {
            token=lex_assignment(fp,c);
            tokens[tokenCount++]=token;
        }
        else if(c==';')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_SEMICOLON;
            tokens[tokenCount++]=token;
        }
        else if((c=='+') || (c=='-' )|| (c=='*') || (c=='/') || (c=='%'))
        {
            token=lex_operator(fp,c);
            tokens[tokenCount++]=token;
        }
        else if(c=='>' || c=='<' || c=='!')
        {
            token=lex_comparison(fp,c);
            tokens[tokenCount++]=token;
        }
        else if(c=='(')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_LPAREN;
            tokens[tokenCount++]=token;
        }
        else if(c==')')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_RPAREN;
            tokens[tokenCount++]=token;
        }
        else if(c=='{')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_LBRACE;
            tokens[tokenCount++]=token;
        }
        else if(c=='}')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_RBRACE;
            tokens[tokenCount++]=token;
        }
        else if(c=='[')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_LBRACKET;
            tokens[tokenCount++]=token;
        }
        else if(c==']')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_RBRACKET;
            tokens[tokenCount++]=token;
        }
        else if(c==',')
        {
            token.name[0]=c;
            token.name[1]='\0';
            token.type=TOKEN_COMMA;
            tokens[tokenCount++]=token;
        }
        else if(c=='"')
        {
            token=lex_string(fp,c);
            tokens[tokenCount++]=token;
        }
        else if(c=='\'')
        {
            token=lex_character(fp,c);
            tokens[tokenCount++]=token;
        }
    }

    fclose(fp);
   int index=0;
   struct ast *head=NULL;
 while(index<tokenCount)
{
    int result=parse_statement(tokens,&index,tokenCount,&head);
    if(result==0)
    {
        break;
    }
}
}
