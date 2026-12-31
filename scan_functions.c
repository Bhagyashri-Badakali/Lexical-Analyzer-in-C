
#include "header.h"
// List of operators
char operators[] =
{
    '+', '-', '*', '/', '%', '=','<', '>', '&', '|', '!', '^','~', '?', '.'
};
// List of symbols
char symbols[] =
{
    '(', ')', '{', '}', '[', ']', ':', ','
};

// Check whether character is an operator
status is_operator(char ch)
{
    for(int i = 0; i < sizeof(operators); i++)
    {
        if(ch == operators[i])
            return SUCCESS;
    }
    return FAILURE;
}

// Check whether character is a symbol
status is_symbol(char ch)
{
    for(int i = 0; i < sizeof(symbols); i++)
    {
        if(ch == symbols[i])
            return SUCCESS;
    }
    return FAILURE;
}

// Check terminating operator
status is_terminating_operator(char ch)
{
    if(ch == ';')
        return SUCCESS;
    return FAILURE;
}

// Check whether two characters form a valid operator
static int is_two_char_operator(char first, char second)
{
    char op[3];
    op[0] = first;
    op[1] = second;
    op[2] = '\0';
    const char *operators[] =
    {
        "++", "--", "==", "!=", "<=", ">=",
        "&&", "||", "+=", "-=", "*=", "/=",
        "%=", "&=", "|=", "^=", "<<", ">>",
        "->"
    };

    for(int i = 0; i < sizeof(operators) / sizeof(operators[0]); i++)
    {
        if(strcmp(op, operators[i]) == 0)
            return 1;
    }
    return 0;
}

// Scan operators
status operator_scan(int ch, Token *token)
{
    char op[4] = {0};
    int next,third;
    op[0] = (char)ch;

    next = fgetc(token->input_fp);
    if(next != EOF)
    {
        if(is_two_char_operator((char)ch, (char)next))
        {
            op[1] = (char)next;
            if((ch == '<' || ch == '>') && next == ch)
            {
                third = fgetc(token->input_fp);
                if(third == '=')
                    op[2] = (char)third;
                else if(third != EOF)
                    ungetc(third, token->input_fp);
            }
        }
        else
            ungetc(next, token->input_fp);
    }
    printf("%-8d %-20s %s\n",token->line, op, "OPERATOR");
    fprintf(token->output_fp,"%-8d %-20s %s\n",token->line, op, "OPERATOR");
    return SUCCESS;
}

// Scan numeric constants
status numeric_scan(int ch, Token *token)
{
    int is_float = 0,i=0;
    int too_long = 0;

    token->lexeme[i++] = (char)ch;
    while((ch = fgetc(token->input_fp)) != EOF &&
          isdigit((unsigned char)ch))
    {
        if(i < sizeof(token->lexeme) - 1)
            token->lexeme[i++] = (char)ch;
        else
            too_long = 1;
    }

    // Check decimal point
    if(ch == '.')
    {
        is_float = 1;
        if(i < sizeof(token->lexeme) - 1)
            token->lexeme[i++] = (char)ch;
        else
            too_long = 1;

        while((ch = fgetc(token->input_fp)) != EOF &&
              isdigit((unsigned char)ch))
        {
            if(i < sizeof(token->lexeme) - 1)
                token->lexeme[i++] = (char)ch;
            else
                too_long = 1;
        }
    }

    // Check suffix
    if(ch == 'f' || ch == 'F' ||
       ch == 'u' || ch == 'U' ||
       ch == 'l' || ch == 'L')
    {
        if(ch == 'f' || ch == 'F')
            is_float = 1;

        if(i < sizeof(token->lexeme) - 1)
            token->lexeme[i++] = (char)ch;
        else
            too_long = 1;

        // Read the character after the suffix
        ch = fgetc(token->input_fp);
    }
   
    // Check whether the number is followed by an invalid character
if(ch != EOF && (isalnum((unsigned char)ch) || ch == '_'))
{
    // Read the remaining invalid numeric token
    do
    {
        if(i < sizeof(token->lexeme) - 1)
        {
            token->lexeme[i++] = (char)ch;
        }
        else
        {
            too_long = 1;
        }

        ch = fgetc(token->input_fp);

    } while(ch != EOF &&
            (isalnum((unsigned char)ch) || ch == '_'));

    token->lexeme[i] = '\0';

    if(ch != EOF)
        ungetc(ch, token->input_fp);

    printf("Line %d: Invalid numeric constant '%s'\n",token->line, token->lexeme);
    fprintf(token->output_fp, "Line %d: Invalid numeric constant '%s'\n",token->line, token->lexeme);
    return FAILURE;
}

token->lexeme[i] = '\0';
if(ch != EOF)
    ungetc(ch, token->input_fp);
    if(too_long)
    {
        printf("Line %d: Numeric constant exceeds maximum length\n",token->line);
        return FAILURE;
    }
    if(is_float)
    {
        printf("%-8d %-20s %s\n",token->line, token->lexeme, "FLOATING CONSTANT");
        fprintf(token->output_fp, "%-8d %-20s %s\n",token->line, token->lexeme,"FLOATING CONSTANT");
    }
    else
    {
        printf("%-8d %-20s %s\n", token->line, token->lexeme,"INTEGER CONSTANT");
        fprintf(token->output_fp,"%-8d %-20s %s\n",token->line, token->lexeme,"INTEGER CONSTANT");
    }
    return SUCCESS;
}

// Scan string literals
status string_scan(int ch, Token *token)
{
    int i = 0;
    int escaped = 0;
    int too_long = 0;
    int closed = 0;

    token->lexeme[i++] = (char)ch;

    while((ch = fgetc(token->input_fp)) != EOF)
    {
        if(i < sizeof(token->lexeme) - 1)
            token->lexeme[i++] = (char)ch;
        else
            too_long = 1;

        if(escaped)
        {
            escaped = 0;
            continue;
        }

        if(ch == '\\')
        {
            escaped = 1;
            continue;
        }

        if(ch == '"')
        {
            closed = 1;
            break;
        }

        if(ch == '\n')
        {
            printf("Line %d: Unterminated string literal\n",token->line);
            fprintf(token->output_fp, "Line %d: Unterminated string literal\n",token->line);
            token->line++;
            return FAILURE;
        }
    }

    token->lexeme[i] = '\0';

    if(!closed)
    {
        printf("Line %d: Unterminated string literal\n",token->line);
        fprintf(token->output_fp,"Line %d: Unterminated string literal\n",token->line);
        return FAILURE;
    }

    if(too_long)
    {
        printf("Line %d: String literal exceeds maximum length\n", token->line);
        return FAILURE;
    }
   printf("%-8d %-20s %s\n",token->line, token->lexeme, "STRING LITERAL");
   fprintf(token->output_fp,"%-8d %-20s %s\n",token->line, token->lexeme, "STRING LITERAL");
    return SUCCESS;
}

// Scan character constants
status char_scan(int ch, Token *token)
{
    int i = 0;
    int escaped = 0;
    int closed = 0;
    int too_long = 0;
    token->lexeme[i++] = (char)ch;
    while((ch = fgetc(token->input_fp)) != EOF)
    {
        if(i < sizeof(token->lexeme) - 1)
            token->lexeme[i++] = (char)ch;
        else
            too_long = 1;

        if(escaped)
        {
            escaped = 0;
            continue;
        }
        if(ch == '\\')
        {
            escaped = 1;
            continue;
        }
        if(ch == '\'')
        {
            closed = 1;
            break;
        }
        if(ch == '\n')
        {
            token->line++;
            printf("Line %d: Unterminated character constant\n",token->line);
            fprintf(token->output_fp,"Line %d: Unterminated character constant\n",token->line);
            return FAILURE;
        }
    }
    token->lexeme[i] = '\0';
    // Validate character constant for the simplified project
    if(closed && !(i == 3 ||(i == 4 && token->lexeme[1] == '\\')))
    {
       printf("Line %d: Invalid character constant %s\n",token->line, token->lexeme);
       fprintf(token->output_fp,"Line %d: Invalid character constant %s\n",token->line, token->lexeme);
       return FAILURE;
    }
    // Check for empty character constant
    if(closed && i == 2)
    { 
       printf("Line %d: Invalid character constant %s\n",token->line, token->lexeme);
       fprintf(token->output_fp,"Line %d: Invalid character constant %s\n", token->line, token->lexeme);
       return FAILURE;
    }
    if(!closed)
    {
        printf("Line %d: Unterminated character constant\n",token->line);
        fprintf(token->output_fp,"Line %d: Unterminated character constant\n",token->line);
        return FAILURE;
    }
    if(too_long)
    {
        printf("Line %d: Character constant exceeds maximum length\n", token->line);
        return FAILURE;
    }
     printf("%-8d %-20s %s\n",token->line, token->lexeme, "CHARACTER CONSTANT");
     fprintf(token->output_fp,"%-8d %-20s %s\n",token->line, token->lexeme, "CHARACTER CONSTANT");
    return SUCCESS;
}
