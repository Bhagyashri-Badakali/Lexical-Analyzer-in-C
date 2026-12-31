#include "header.h"

int main(int argc, char *argv[])
{
    Token token = {0};

    // Validate command line arguments
    if(validate_arguments(argc, argv) == FAILURE)
    {
        printf("Argument validation failed\n");
        return FAILURE;
    }

    printf("Valid input file: %s\n", argv[1]);

    // Open input and output files
    if(open_files(argv[1], &token) == FAILURE)
    {
        return FAILURE;
    }

    printf("\nBoth files opened successfully!\n");

    // Scan the input file
    if(scan_file(&token) == FAILURE)
    {
        close_files(&token);
        return FAILURE;
    }

    // Close opened files
    close_files(&token);

    printf("Files closed successfully.\n");

    return SUCCESS;
}