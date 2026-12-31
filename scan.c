
#include "header.h"

status scan_file(Token *token)
{
    int ch;
    token->line = 1;
    
    printf("\n");
    printf("-------------------------------------------------------------\n");
    printf("%-8s %-20s %s\n", "LINE", "LEXEME", "TOKEN TYPE");
    printf("-------------------------------------------------------------\n");

    fprintf(token->output_fp, "\n");
    fprintf(token->output_fp, "-------------------------------------------------------------\n");
    fprintf(token->output_fp, "%-8s %-20s %s\n", "LINE", "LEXEME", "TOKEN TYPE");
    fprintf(token->output_fp, "-------------------------------------------------------------\n");
    while(1)
    {
        ch = fgetc(token->input_fp);

        if(ch == EOF)
        {
            break;
        }

        if(ch == '\n')
        {
            token->line++;
            continue;
        }

        if(ch == '\r' || ch == ' ' || ch == '\t')
        {
            continue;
        }
        // Check preprocessor directives
       if(ch == '#')
       {
          if(preprocessor_scan(ch, token) == FAILURE)
            return FAILURE;
          continue;
       }
        // Check words
        if(isalpha((unsigned char)ch) || ch == '_')
        {
             if(word_scan(ch, token) == FAILURE)
             {
                return FAILURE;
             }         

         continue;
        }

        // Check numeric constants
       if(isdigit((unsigned char)ch))
       {
         if(numeric_scan(ch, token) == FAILURE)
         {
          return FAILURE;
         }
       continue;
       }
      // Check comments and division operator
      if(ch == '/')
      {
         if(comment_scan(ch, token) == FAILURE)
        {
        return FAILURE;
       }
       continue;
      }
      
      // Check string literals
      if(ch == '"')
      {
         if(string_scan(ch, token) == FAILURE)
         {
           return FAILURE;
          }
          continue;
       }

       // Check character constants
       if(ch == '\'')
        {
           if(char_scan(ch, token) == FAILURE)
           {
             return FAILURE;
           }
                continue;
        }
      // Check operators
      if(is_operator(ch) == SUCCESS || ch == '?')
      {
         if(operator_scan(ch, token) == FAILURE)
         {
           return FAILURE;
         }
       continue;
       }
        // Check symbols
        if(is_symbol(ch) == SUCCESS)
        {
          if(ch == '(' || ch == '{' || ch == '[')
          {
             printf("%-8d %-20c %s\n",token->line, ch, "OPEN BRACE");
             fprintf(token->output_fp,"%-8d %-20c %s\n",token->line, ch, "OPEN BRACE");
          }
          else if(ch == ')' || ch == '}' || ch == ']')
          {
             printf("%-8d %-20c %s\n",token->line, ch, "CLOSE BRACE");
             fprintf(token->output_fp,"%-8d %-20c %s\n",token->line, ch, "CLOSE BRACE");
          }
          else
          {
              printf("%-8d %-20c %s\n",token->line, ch, "SYMBOL");
              fprintf(token->output_fp, "%-8d %-20c %s\n",token->line, ch, "SYMBOL");
           }
           continue;
        }     
       // Check semicolon
        if(is_terminating_operator(ch) == SUCCESS)
        {
             printf("%-8d %-20c %s\n",token->line, ch, "TERMINATING OPERATOR");
             fprintf(token->output_fp,"%-8d %-20c %s\n",token->line, ch, "TERMINATING OPERATOR");
              continue;
        }
     // Report invalid characters
     printf("Line %d: Invalid character '%c'\n", token->line, ch);
     fprintf(token->output_fp,"Line %d: Invalid character '%c'\n",token->line, ch);

      return FAILURE;
    }

    if(ferror(token->input_fp))
    {
        perror("Error reading input file");
        return FAILURE;
    }

    return SUCCESS;
}
