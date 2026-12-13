#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX 100

char stack[MAX];
int top=-1;

void push(char item)
{
    if(top==MAX-1)
    {
        printf("Stack Overflow\n");
    }
    else
    {
        top=top+1;
        stack[top]=item;
    }
}

char pop()
{
    char item;
    if(top==-1)
    {
        printf("Stack Underflow\n");
        return '\0';
    }
    else
    {
        item=stack[top];
        top=top-1;
        return item;
    }
}

int precedence(char symbol)
{
    if(symbol=='^')
        return 3;
    else if(symbol=='*'||symbol=='/')
        return 2;
    else if(symbol=='+'||symbol=='-')
        return 1;
    else
        return 0;
}

void infixToPostfix(char infix[],char postfix[])
{
    int i=0;
    int j=0;
    size_t len=strlen(infix);

    push('(');
    infix[len]=')';
    infix[len+1]='\0';

    while(infix[i]!='\0')
    {
        char symbol=infix[i];

        if(symbol==' ')
        {
            i=i+1;
            continue;
        }
        else if(symbol=='(')
        {
            push(symbol);
        }
        else if(isalnum((unsigned char)symbol))
        {
            postfix[j]=symbol;
            j=j+1;
        }
        else if(symbol==')')
        {
            while(top!=-1&&stack[top]!='(')
            {
                postfix[j]=pop();
                j=j+1;
            }
            pop();
        }
        else
        {
            while(top!=-1&&precedence(stack[top])>=precedence(symbol))
            {
                postfix[j]=pop();
                j=j+1;
            }
            push(symbol);
        }

        i=i+1;
    }

    postfix[j]='\0';
}

int main()
{
    char infix[MAX],postfix[MAX];

    printf("Enter infix expression: ");
    scanf(" %[^\n]",infix);

    printf("Infix Expression: %s\n",infix);
    infixToPostfix(infix,postfix);
    printf("Postfix Expression: %s\n",postfix);

    return 0;
}
