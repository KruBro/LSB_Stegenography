/*
 * File: encode.c
 * Description: Implementation of the Encoding (Encryption) process.
 * This file handles opening the source BMP, reading the secret file,
 * and embedding the data into the Least Significant Bits (LSB) of the image.
 */

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

#define HEADER_SIZE 54 // BMP Header is always 54 bytes

/* * Function: read_and_validate_encode_args
 * Description: Validates command line arguments for Encoding.
 * Checks if source is .bmp and secret is .txt.
 */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // 1. Validate Source Image (.bmp)
    if(argv[2] != NULL && strstr(argv[2], ".bmp") != NULL)
        encInfo->src_image_fname = argv[2];
    else 
        return e_failure;

    // 2. Validate Secret File (.txt) & Store Extension
    if(argv[3] != NULL && strstr(argv[3], ".txt") != NULL)
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".txt"); 
    }
    else
        return e_failure;

    // 3. Set Output Filename (Default to stego.bmp if not provided)
    if(argv[4] != NULL)
        encInfo->stego_image_fname = argv[4];
    else
        encInfo->stego_image_fname = "stego.bmp";

    return e_success;
}

/* * Function: get_image_size_for_bmp
 * Description: Reads the height and width from the BMP header (offset 18)
 * and calculates the total pixel data size.
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    
    // Seek to byte 18 where width/height are stored
    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(int), 1, fptr_image);
    fread(&height, sizeof(int), 1, fptr_image);
    
    printf("INFO: Image Resolution: %u x %u\n", width, height);

    // Calculate total bytes: Width * Height * 3 bytes per pixel (RGB)
    return width * height * 3;
}

/* * Function: open_files
 * Description: Opens input files in Read mode and output file in Write mode.
 */
Status open_files(EncodeInfo *encInfo)
{
    // 1. Open Source Image (Read)
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    // 2. Open Secret File (Read)
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    // 3. Open Stego Output Image (Write)
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        return e_failure;
    }

    return e_success;
}

/* Helper to get file size using fseek/ftell */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

/* * Function: copy_bmp_header
 * Description: Copies the first 54 bytes (Header) directly from source
 * to destination. We do NOT encode data here, or the image will look corrupted.
 */
Status copy_bmp_header(FILE * fptr_src_image, FILE *fptr_dest_image)
{
    fseek(fptr_src_image, 0, SEEK_SET);
    char header[HEADER_SIZE];
    
    if (fread(header, HEADER_SIZE, 1, fptr_src_image) != 1)
        return e_failure;
        
    if (fwrite(header, HEADER_SIZE, 1, fptr_dest_image) != 1)
        return e_failure;

    return e_success;
}

/* * Function: check_capacity
 * Description: Verifies if the image is large enough to hold the secret data.
 * Formula: Image Capacity > Header + (Magic String + Extension Size + Extension + File Size + Data) * 8
 */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    // Calculate total bits needed
    uint required_bytes = (strlen(MAGIC_STRING) + sizeof(int) + 
                           strlen(encInfo->extn_secret_file) + sizeof(int) + 
                           encInfo->size_secret_file) * 8;

    if((encInfo->image_capacity - HEADER_SIZE) > required_bytes)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* * Function: encode_byte_to_lsb
 * Description: The Core Algorithm.
 * Takes 1 byte of secret data and spreads its 8 bits across the LSBs of 
 * 8 bytes from the image buffer.
 */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        // 1. Clear the LSB of the image byte: (image_buffer[i] & 0xFE)
        // 2. Get the i-th bit of secret data: ((data >> i) & 1)
        // 3. Combine them using OR (|)
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> i) & 1);
    }
    return e_success; 
}

/* * Function: encode_data_to_image
 * Description: High-level wrapper. Reads 8 bytes from source image, calls 
 * encode_byte_to_lsb, and writes the modified bytes to the stego image.
 */
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i = 0; i < size; i++)
    {
        // Read 8 bytes of raw image data
        if (fread(arr, 8, 1, fptr_src_image) != 1)
        {
            fprintf(stderr, "Error: Failed to read image data\n");
            return e_failure;
        }

        // Encode the current character into these 8 bytes
        encode_byte_to_lsb(data[i], arr); 

        // Write the modified 8 bytes to output
        if (fwrite(arr, 8, 1, fptr_stego_image) != 1)
        {
            fprintf(stderr, "Error: Failed to write to stego image\n");
            return e_failure;
        }
    }
    return e_success;
}

/* * Function: encode_size_to_lsb
 * Description: Encodes an integer size (32 bits) into 32 bytes of image data.
 * Used for storing file size and extension size.
 */
Status encode_size_to_lsb(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    
    // Read 32 bytes from source image
    if (fread(buffer, 32, 1, encInfo->fptr_src_image) != 1)
        return e_failure;

    for(int i = 0; i < 32; i++)
    {
        // Same LSB logic, but for 32 iterations
        buffer[i] = (buffer[i] & 0xFE) | ((size >> i) & 1);
    }
    
    // Write 32 bytes to stego image
    if (fwrite(buffer, 32, 1, encInfo->fptr_stego_image) != 1)
        return e_failure;

    return e_success; 
}

/* * Wrappers for Specific Data Encoding * */

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    return encode_data_to_image((char*)magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
}

Status encode_secret_file_extn_size(long file_size, EncodeInfo *encInfo)
{
    return encode_size_to_lsb(file_size, encInfo);
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    return encode_data_to_image((char*)file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image);
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    return encode_size_to_lsb(file_size, encInfo);
}

/* * Function: encode_secret_file_data
 * Description: Reads the actual content of the secret file and encodes it.
 */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[1024];
    long remaining = encInfo->size_secret_file;
    
    fseek(encInfo->fptr_secret, 0, SEEK_SET);
    
    while (remaining > 0)
    {
        // Read in chunks of 1024 to handle large files efficiently
        int to_read = (remaining < 1024) ? remaining : 1024;
        
        int read_count = fread(buffer, 1, to_read, encInfo->fptr_secret);
        if (read_count < to_read)
        {
             if (ferror(encInfo->fptr_secret)) return e_failure;
        }

        if (encode_data_to_image(buffer, read_count, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
        remaining -= read_count;
    }
    return e_success;
}

/* * Function: copy_remaining_img_data
 * Description: Copies all remaining bytes from source to output 
 * to ensure the final image is valid and viewable.
 */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while((ch = fgetc(fptr_src)) != EOF)
    {
        if (fputc(ch, fptr_dest) == EOF) return e_failure;
    }
    return e_success;
}

/* * Function: do_encoding
 * Description: The Controller function that calls all other functions in order.
 */
Status do_encoding(EncodeInfo *encInfo)
{
    printf("## Encoding Procedure Started ##\n");

    // 1. Open Files
    if(open_files(encInfo) == e_failure)
    {
        printf("Error: File Open Failed\n");
        return e_failure;
    }
    printf("INFO: Files Opened Successfully\n");
    
    // 2. Check Capacity
    if(check_capacity(encInfo) == e_failure)
    {
        printf("Error: Image Capacity Too Small!\n");
        return e_failure;
    }
    printf("INFO: Check Capacity Successful\n");
    
    // 3. Copy Header
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: Header File Copy Failed\n");
        return e_failure;
    }
    printf("INFO: Header File Copied Successfully\n");

    // 4. Encode Magic String
    printf("INFO: Encoding Magic String: '%s'...\n", MAGIC_STRING);
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("Error: Magic String Encoding Failed\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // 5. Encode Extension Size
    printf("INFO: Encoding Extension Size: %ld...\n", strlen(encInfo->extn_secret_file));
    if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("Error: Encoding Secret File Extension Size Failed\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // 6. Encode Extension
    printf("INFO: Encoding Extension: '%s'...\n", encInfo->extn_secret_file);
    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Error: Encoding Secret File Extension Failed\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // 7. Encode File Size
    printf("INFO: Encoding Secret File Size: %ld bytes...\n", encInfo->size_secret_file);
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Error: Encoding Secret File size Failed\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // 8. Encode Data
    printf("INFO: Encoding Secret Data...\n");
    if(encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Error: Encoding Secret File Data Failed\n");
        return e_failure;
    }
    printf("INFO: Done\n");

    // 9. Copy Remaining
    printf("INFO: Copying Remaining Data...\n");
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: Copy Remaining Data Bytes Failed\n");
        return e_failure;
    }
    printf("INFO: Done\n");
    
    // Clean up
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    printf("## Encoding Done Successfully ##\n");
    
    return e_success;
}