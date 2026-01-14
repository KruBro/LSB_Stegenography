/*
Name: Shahad K
Date: 14-02-2026
Project: LSB STEGENOGRAPHY
*/ 
/*
 * File: main.c
 * Description: Entry point of the application. 
 * Handles command line argument parsing and switching between Encode/Decode modes.
 */

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

/* * Function: check_operation_type
 * Description: Checks the first argument to decide operation mode.
 * Returns: e_encode (-e), e_decode (-d), or e_unsupported
 */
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
    // Basic Argument Check: We need at least the program name + flag
    if (argc < 2)
    {
        printf("Error: Missing arguments\n");
        printf("Usage for encoding: ./a.out -e <src.bmp> <secret.txt> [output.bmp]\n");
        printf("Usage for decoding: ./a.out -d <stego.bmp> [output.txt]\n");
        return 1;
    }

    OperationType res = check_operation_type(argv);

    if (res == e_encode)
    {
        // Specific Check for Encoding: Needs src.bmp and secret.txt
        if (argc < 4)
        {
            printf("Error: Missing arguments for encoding\n");
            printf("Usage: ./a.out -e <src.bmp> <secret.txt> [output.bmp]\n");
            return 1;
        }

        printf("Selected Encoding\n");
        EncodeInfo encInfo;
        
        // 1. Validate Arguments
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Read and Validate Args: Success\n");
            printf("Encoding Started--\n");
            
            // 2. Perform Encoding
            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding Done Successfully\n");
            }
            else
            {
                printf("Encoding Failed\n");
                return 1; 
            }
        }
        else
        {
            printf("Error: Read and Validate Args Failed\n");
            return 1;
        }
    }
    else if (res == e_decode)
    {
        // Decoding Logic
        printf("Selected Decoding\n");
        DecodeInfo decInfo;
        
        // 1. Validate Arguments
        if(read_and_validate_decode_args(argv,&decInfo) == e_success)
        {
            printf("Read and Validate args: Success\n");
            printf("Decoding Started--\n");
            
            // 2. Perform Decoding
            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decoding Done Successfully\n");
            }
            else
            {
                printf("Decoding Failed\n");
                return 1;
            }
        }
        else
        {
            printf("Error: Read and Validate Args Failed\n");
            return 1;
        }
    }
    else
    {
        printf("Unsupported Operation\n");
    }

    return 0;
}