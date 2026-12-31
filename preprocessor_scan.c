
#include "header.h"

status preprocessor_scan(int ch, Token *token)
{
    char line[256];
    char directive[50];
    char argument[100];
    int i = 0,j = 0;
    int line_number = token->line;

    // Read the complete preprocessor line
    while((ch = fgetc(token->input_fp)) != EOF && ch != '\n')
    {
        if(i < sizeof(line) - 1)
        {
            line[i++] = (char)ch;
        }
        else
        {
            printf("Line %d: Preprocessor line too long\n",line_number);
            return FAILURE;
        }
    }

    line[i] = '\0';

    // Update line number
    if(ch == '\n')
    {
        token->line++;
    }

    // Skip leading spaces
    i = 0;
    while(isspace((unsigned char)line[i]))
    {
        i++;
    }
    // Extract directive name
    while(isalpha((unsigned char)line[i]) &&
          j < sizeof(directive) - 1)
    {
        directive[j++] = line[i++];
    }

    directive[j] = '\0';

    if(j == 0)
    {
        printf("Line %d: Invalid preprocessor directive\n",
               line_number);
        return FAILURE;
    }
   // Check whether the directive is valid
   if(strcmp(directive, "include") != 0 &&
   strcmp(directive, "define") != 0 &&
   strcmp(directive, "ifdef") != 0 &&
   strcmp(directive, "ifndef") != 0 &&
   strcmp(directive, "endif") != 0 &&
   strcmp(directive, "else") != 0 &&
   strcmp(directive, "elif") != 0 &&
   strcmp(directive, "if") != 0 &&
   strcmp(directive, "undef") != 0 &&
   strcmp(directive, "error") != 0 &&
   strcmp(directive, "pragma") != 0 &&
   strcmp(directive, "line") != 0)
  {
    printf("Line %d: Invalid preprocessor directive '%s'\n",line_number, directive);
    fprintf(token->output_fp,"Line %d: Invalid preprocessor directive '%s'\n",line_number, directive);
    return FAILURE;
   }
    // Skip spaces after directive
    while(isspace((unsigned char)line[i]))
    {
        i++;
    }

    // Extract the argument
    j = 0;

    while(line[i] != '\0' &&!isspace((unsigned char)line[i]) && j < sizeof(argument) - 1)
    {
        argument[j++] = line[i++];
    }

    argument[j] = '\0';

    // Display directive
  printf("%-8d %-20s %s\n",line_number, directive, "PREPROCESSOR DIRECTIVE");
  fprintf(token->output_fp,"%-8d %-20s %s\n",line_number, directive, "PREPROCESSOR DIRECTIVE");

    // Handle include directive
    if(strcmp(directive, "include") == 0)
    {
        if(argument[0] != '\0')
        {
           printf("%-8d %-20s %s\n",line_number, argument, "HEADER FILE");
           fprintf(token->output_fp,"%-8d %-20s %s\n",line_number, argument, "HEADER FILE");
        }
    }

    // Handle define directive
    else if(strcmp(directive, "define") == 0)
    {
        if(argument[0] != '\0')
        {
            printf("%-8d %-20s %s\n",line_number, argument, "MACRO NAME");
            fprintf(token->output_fp,"%-8d %-20s %s\n",line_number, argument, "MACRO NAME");
        }
    }
    return SUCCESS;
}

// Scan comments
status comment_scan(int ch, Token *token)
{
    int next;
    int prev;
    int line_number = token->line;

    next = fgetc(token->input_fp);
    // Single-line comment
    if(next == '/')
    {
        while((ch = fgetc(token->input_fp)) != EOF)
        {
            if(ch == '\n')
            {
                token->line++;
                break;
            }
        }

        printf("%-8d %-20s %s\n",line_number, "//", "SINGLE-LINE COMMENT");
        fprintf(token->output_fp,"%-8d %-20s %s\n",line_number, "//", "SINGLE-LINE COMMENT");
        return SUCCESS;
    }

    // Multi-line comment
    else if(next == '*')
    {
        prev = 0;
        while((ch = fgetc(token->input_fp)) != EOF)
        {
            if(ch == '\n')
                token->line++;
            
            if(prev == '*' && ch == '/')
            {
                printf("%-8d %-20s %s\n",line_number, "/*", "MULTI-LINE COMMENT");
                fprintf(token->output_fp,"%-8d %-20s %s\n", line_number, "/*", "MULTI-LINE COMMENT");
                return SUCCESS;
            }
            prev = ch;
        }
        printf("Line %d: Unterminated multi-line comment\n",line_number);
        fprintf(token->output_fp, "Line %d: Unterminated multi-line comment\n",line_number);
        return FAILURE;
    }
    // Division operator
    else
    {
        if(next != EOF)
        {
            ungetc(next, token->input_fp);
        }
        return operator_scan('/', token);
    }
}