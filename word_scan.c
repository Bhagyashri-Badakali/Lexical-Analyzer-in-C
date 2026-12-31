
#include "header.h"

// Reserved keywords
static const char *reserved_keywords[] =
{
    "auto", "const", "double", "extern",
    "float", "int", "long", "register",
    "short", "signed", "static", "struct",
    "typedef", "union", "unsigned", "void",
    "volatile", "char", "enum"
};

// Non-reserved keywords
static const char *non_reserved_keywords[] =
{
    "if", "else", "switch", "case",
    "goto", "default", "break", "continue",
    "for", "do", "while", "return", "sizeof"
};

status word_scan(int ch, Token *token)
{
    int i = 0;
    int too_long = 0;
    int j;

    // Store the first character
    token->lexeme[i++] = (char)ch;

    // Read the remaining characters of the word
    while((ch = fgetc(token->input_fp)) != EOF &&(isalnum((unsigned char)ch) || ch == '_'))
    {
        if(i < sizeof(token->lexeme) - 1)
        {
            token->lexeme[i++] = (char)ch;
        }
        else
        {
            too_long = 1;
        }
    }

    // Add string terminator
    token->lexeme[i] = '\0';

    // Return the delimiter to the input stream
    if(ch != EOF)
    {
        ungetc(ch, token->input_fp);
    }

    if(too_long)
    {
        printf("Line %d: Word exceeds maximum length\n",
               token->line);

        return FAILURE;
    }

    // Check reserved keywords
    for(j = 0; j < sizeof(reserved_keywords) /
                    sizeof(reserved_keywords[0]); j++)
    {
        if(strcmp(token->lexeme, reserved_keywords[j]) == 0)
        {
            printf("%-8d %-20s %s\n",token->line, token->lexeme, "RESERVED KEYWORD");
            fprintf(token->output_fp,"%-8d %-20s %s\n",token->line, token->lexeme, "RESERVED KEYWORD");
            return SUCCESS;
        }
    }

    // Check non-reserved keywords
    for(j = 0; j < sizeof(non_reserved_keywords) /
                    sizeof(non_reserved_keywords[0]); j++)
    {
        if(strcmp(token->lexeme, non_reserved_keywords[j]) == 0)
        {
            printf("%-8d %-20s %s\n",token->line, token->lexeme, "NON-RESERVED KEYWORD");
            fprintf(token->output_fp,"%-8d %-20s %s\n",token->line, token->lexeme, "NON-RESERVED KEYWORD");
            return SUCCESS;
        }
    }

    // If not a keyword, it is an identifier
     printf("%-8d %-20s %s\n",token->line, token->lexeme, "IDENTIFIER");
     fprintf(token->output_fp,"%-8d %-20s %s\n", token->line, token->lexeme, "IDENTIFIER");
    return SUCCESS;
}
