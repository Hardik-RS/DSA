#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 5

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
	return 0	;
}

void infi_post()
{
    char ch;
    printf("Enter infix expression (end with #): ");

    while ((ch = getchar()) != '#') 
	{
        if (isalnum(ch)) 
		{
            printf("%c", ch);  
        }
		else if (ch == '(') 
		{
            push(ch);
        }
		else if (ch == ')') 
		{
            while (top != -1 && stack[top] != '(') 
			{
                printf("%c", pop());
            }
            pop();
        } 
		else 
		{ 
            while (top != -1 && priority(stack[top]) >= priority(ch)) 
			{
                printf("%c", pop());
            }
            push(ch);
        }
    }

    
    while (top != -1) 
	{
        printf("%c", pop());
    }

    printf("\n");
}

int main() 
{
    infi_post();
    clrscr();
    return 0;
    getch();
}
