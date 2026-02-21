	#include <stdio.h>
#include <conio.h>  

#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    if (top < MAX - 1)
    {
	stack[++top] = c;
    }
}

char pop()
{
    if (top != -1)
    {
	return stack[top--];
    }
    return '\0';
}

int priority(char op)
{
    if (op == '^')
	return 3;
    else if (op == '*' || op == '/')
	return 2;
    else if (op == '+' || op == '-')
	return 1;
    else
	return 0;
}

void reverse(char* str)
{
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--)
    {
	temp = str[i];
	str[i] = str[j];
	str[j] = temp;
    }
}

void infix_to_prefix(char* infix)
{
    char revInfix[MAX], postfix[MAX], prefix[MAX];
    int i, j = 0;
    char ch;

    strcpy(revInfix, infix);
    reverse(revInfix);

     for (i = 0; revInfix[i]; i++)
     {
	if (revInfix[i] == '(')
	    revInfix[i] = ')';
	else if (revInfix[i] == ')')
	    revInfix[i] = '(';
    }


    for (i = 0; revInfix[i]; i++)
    {
	ch = revInfix[i];
	if (isalnum(ch))
	{
	    postfix[j++] = ch;
	}
	else if (ch == '(')
	{
	    push(ch);
	}
	else if (ch == ')')
	{
	    while (top != -1 && stack[top] != '(')
	    {
		postfix[j++] = pop();
	    }
	    pop();
	}
	else
	{
	    while (top != -1 && priority(stack[top]) >= priority(ch))
	    {
		postfix[j++] = pop();
	    }
	    push(ch);
	}
    }

    while (top != -1)
    {
	postfix[j++] = pop();
    }
    postfix[j] = '\0';

    strcpy(prefix, postfix);
    reverse(prefix);

    printf("Prefix expression: %s\n", prefix);
}

int main()
{
	int len;
    char infix[MAX];
    clrscr();
    printf("Enter infix expression (no spaces, end with #): ");
    scanf("%s", infix);

    len = strlen(infix);
    if (infix[len - 1] == '#')
    {
	infix[len - 1] = '\0';
    }

    infix_to_prefix(infix);
    getch();
    return 0;
}
