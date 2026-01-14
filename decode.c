/*
 * File: decode.c
 * Description: Implementation of the Decoding (Decryption) process.
 * Reads the LSBs from the stego-image to extract the hidden file info and data.
 */

#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* Function to read and validate decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // 1. Validate Stego Image file extension
    if(argv[2] == NULL || strstr(argv[2], ".bmp") == NULL)
    {
        return e_failure;
    }
    decInfo->stego_image_fname = argv[2];

    // 2. Validate Output file name (Optional, default to output.txt)
    if(argv[3] == NULL) 
    {
        decInfo->secret_fname = "output.txt"; 
    }
    else
    {
        decInfo->secret_fname = argv[3];
    }
    
    return e_success;
}

/* Function to open files for decoding */
Status open_files_decode(DecodeInfo *decInfo)
{
    // Open Stego Image in Read Mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    
    // Open Secret Output file in Write Mode
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
    if(decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secret_fname);
        return e_failure;
    }

    return e_success;
}

/* * Function: decode_lsb_to_byte
 * Description: Extracts LSBs from 8 image bytes to reconstruct 1 byte of data.
 * Logic: Read LSB of image byte -> Place in 'i'th bit of data
 */
Status decode_lsb_to_byte(char *decode_data, char *image_buffer)
{
    *decode_data = 0; // Clear junk values
    
    for (int i = 0; i < 8; i++)
    {
        // (image_buffer[i] & 1) -> Gets the LSB (0 or 1)
        // << i -> Shifts it to the correct position (0 to 7)
        // |= -> Adds it to the byte being constructed
        *decode_data |= (image_buffer[i] & 1) << i;
    }
    return e_success;
}

/* * Function: decode_lsb_to_size
 * Description: Decodes 32 bytes from image into a long integer (Size).
 * Note: Loop runs 32 times because Encoder stored 'int' (32 bits).
 */
Status decode_lsb_to_size(long *size, FILE *fptr_stego_image)
{
    char image_buffer[32]; 
    
    // Read 32 bytes of image data
    if (fread(image_buffer, 32, 1, fptr_stego_image) != 1)
    {
        return e_failure;
    }
    
    *size = 0; // Clear the variable
    
    for (int i = 0; i < 32; i++)
    {
        // Reconstruct the integer bit by bit
        *size |= (image_buffer[i] & 1) << i;
    }
    
    return e_success;
}

/* Generic function to decode 'size' characters from image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        // 1. Read 8 bytes from the image
        if (fread(image_buffer, 8, 1, fptr_stego_image) != 1)
        {
            return e_failure;
        }

        // 2. Decode the LSBs into one character
        decode_lsb_to_byte(&data[i], image_buffer);
    }
    return e_success;
}

/* Verify the Magic String ("#*") */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    int len = strlen(magic_string);
    char decoded_data[len + 1]; // Temp buffer to store decoded string

    // Decode from image into temp buffer
    decode_data_from_image(decoded_data, len, decInfo->fptr_stego_image);
    
    decoded_data[len] = '\0'; // Null terminate string

    if (strcmp(decoded_data, magic_string) == 0)
    {
        return e_success;
    }
    else
    {
        printf("Error: Magic string mismatch. Expected: '%s', Got: '%s'\n", magic_string, decoded_data);
        return e_failure;
    }
}

/* Decode the Size of the Secret File Extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    // Pass address (&) of size_extn_size because we are modifying it
    return decode_lsb_to_size(&decInfo->size_extn_size, decInfo->fptr_stego_image);
}

/* Decode the Secret File Extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    // Use the previously decoded size, NOT strlen
    Status ret = decode_data_from_image(decInfo->extn_secret_file, decInfo->size_extn_size, decInfo->fptr_stego_image);
    
    // Null terminate the extension so we can print it
    decInfo->extn_secret_file[decInfo->size_extn_size] = '\0';
    
    return ret;
}

/* Decode the Size of the Secret File Data */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    return decode_lsb_to_size(&decInfo->size_secret_file, decInfo->fptr_stego_image);
}

/* Decode the actual Secret Data and write to file */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch_data;
    char image_buffer[8];

    // Loop exactly as many times as the file size indicates
    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        // 1. Read 8 bytes from Stego Image
        if (fread(image_buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            return e_failure;
        }

        // 2. Decode to a single Byte
        decode_lsb_to_byte(&ch_data, image_buffer);

        // 3. Write to Output File
        fputc(ch_data, decInfo->fptr_secret);
    }
    return e_success;
}

/* * Function: do_decoding
 * Description: Controller for Decoding. Calls steps in strict order matching Encoder.
 */
Status do_decoding(DecodeInfo *decInfo)
{
    printf("## Decoding Procedure Started ##\n");

    // 1. Open Files
    printf("Info: Opening required files...\n");
    if(open_files_decode(decInfo) == e_failure)
    {
        printf("Error: File open failed\n");
        return e_failure;
    }
    printf("Info: Files opened successfully\n");

    // 2. Skip BMP Header (54 bytes) - Data is hidden after this!
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // 3. Decode Magic String
    printf("Info: Decoding Magic String...\n");
    if(decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Info: Magic String Verified\n");

    // 4. Decode Secret File Extension Size
    printf("Info: Decoding Extension Size...\n");
    if(decode_secret_file_extn_size(decInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Info: Extension Size: %ld\n", decInfo->size_extn_size);

    // 5. Decode Secret File Extension
    printf("Info: Decoding Extension...\n");
    if(decode_secret_file_extn(decInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Info: Extension: %s\n", decInfo->extn_secret_file);

    // 6. Decode Secret File Size
    printf("Info: Decoding Secret File Size...\n");
    if(decode_secret_file_size(decInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Info: File Size: %ld bytes\n", decInfo->size_secret_file);

    // 7. Decode Secret Data
    printf("Info: Decoding Secret Data...\n");
    if(decode_secret_file_data(decInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Info: Secret Data Written Successfully\n");

    // 8. Close Files
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_secret);

    printf("## Decoding Done Successfully ##\n");
    return e_success;
}