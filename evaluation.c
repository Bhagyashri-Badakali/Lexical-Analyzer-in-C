
#include "header.h"

// Command line argument validation
status validate_arguments(int argc, char *argv[])
{
    // Check number of command line arguments
    if(argc != 2)
    {
        printf("Invalid number of arguments\n");
        printf("Usage: ./lexical input.c\n");
        return FAILURE;
    }

    // Check filename
    if(argv[1] == NULL)
    {
        printf("Input filename is missing\n");
        return FAILURE;
    }

    // Find the last dot in the filename
    char *ptr = strrchr(argv[1], '.');

    // Check whether extension is .c
    if(ptr == NULL || strcmp(ptr, ".c") != 0)
    {
        printf("Invalid file extension\n");
        printf("Please provide a .c file\n");
        return FAILURE;
    }

    printf("Command line arguments validated successfully\n");

    return SUCCESS;
}

status open_files(char *filename, Token *token)
{
    // Open input file in read mode
    token->input_fp = fopen(filename, "r");

    if(token->input_fp == NULL)
    {
        perror("Error opening input file");
        return FAILURE;
    }

    printf("Input file opened successfully: %s\n", filename);

    // Open output file in write mode
    token->output_fp = fopen("Analysis_Report.txt", "w");

    if(token->output_fp == NULL)
    {
        perror("Error creating output file");

        fclose(token->input_fp);
        token->input_fp = NULL;

        return FAILURE;
    }

    printf("Output file created successfully: Analysis_Report.txt\n");

    return SUCCESS;
}

// Function to close both files
void close_files(Token *token)
{
    if(token->input_fp != NULL)
    {
        fclose(token->input_fp);
        token->input_fp = NULL;
    }

    if(token->output_fp != NULL)
    {
        fclose(token->output_fp);
        token->output_fp = NULL;
    }
}
