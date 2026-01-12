#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

//Checking Operation Type through Command Lines
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if(strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}

int main(int argc, char *argv[])
{
    // [FIX] Check if we have enough arguments FIRST to prevent Segfault
    // We need at least "./a.out -e" (2 arguments) to check operation type
    // But for encoding we usually need 4: ./a.out -e <bmp> <txt>
    if (argc < 3)
    {
        printf("Error: Missing arguments\n");
        printf("Usage for encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        printf("Usage for decoding: ./a.out -d <.bmp file> [.txt file]\n");
        return 1;
    }

    OperationType res = check_operation_type(argv);

    if (res == e_encode)
    {
        printf("Selected Encoding\n");
        EncodeInfo encInfo;
        // Check if read_and_validate returns success
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Read and Validate Args: Success\n");
            printf("Enoding Started--\n");
            
            // Perform the actual encoding
            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding Done Successfully\n");
            }
            else
            {
                printf("Encoding Failed\n");
            }
        }
        else
        {
            printf("Error: Read and Validate Args Failed\n");
        }
    }
    else if (res == e_decode)
    {
        printf("Selected Decoding\n");
        // Decode logic would go here
    }
    else
    {
        printf("Unsupported Operation\n");
    }

    return 0;
}