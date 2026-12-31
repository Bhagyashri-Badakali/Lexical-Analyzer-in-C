
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum
{
    FAILURE,
    SUCCESS
} status;

typedef struct
{
    int line;
    char lexeme[100];

    FILE *input_fp;
    FILE *output_fp;

} Token;

// Function declaration
status validate_arguments(int argc, char *argv[]);
status open_files(char *filename, Token *token);
void close_files(Token *token);
status scan_file(Token *token);
status is_operator(char ch);
status is_symbol(char ch);
status is_terminating_operator(char ch);
status word_scan(int ch, Token *token);
status numeric_scan(int ch, Token *token);
status operator_scan(int ch, Token *token);
status comment_scan(int ch, Token *token);
status string_scan(int ch, Token *token);
status char_scan(int ch, Token *token);
status preprocessor_scan(int ch, Token *token);
#endif
