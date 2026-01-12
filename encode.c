#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h" // [FIX] Added to use MAGIC_STRING
#define HEADER_SIZE 54

/* Function Definitions */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Check for .bmp extension
    if(strstr(argv[2], ".bmp") != NULL)
        encInfo->src_image_fname = argv[2];
    else 
        return e_failure;

    // Check for .txt extension and store extension
    if(strstr(argv[3], ".txt") != NULL)
    {
        encInfo->secret_fname = argv[3];
        // [FIX] Must actually copy the extension for check_capacity to work
        strcpy(encInfo->extn_secret_file, ".txt"); 
    }
    else
        return e_failure;

    // [FIX] Check if argv[4] is NULL (pointer check), not "NULL" (string literal check)
    if(argv[4] != NULL)
        encInfo->stego_image_fname = argv[4];
    else
        encInfo->stego_image_fname = "stego.bmp";

    return e_success;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("Image width: %d\n", width);
    
    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("Image hegith: %d\n", height);

    // Return image capacity
    return width * height * 3;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
    	return e_failure;
    }

    return e_success;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

//Copying the header files from source to destination.
Status copy_bmp_header(FILE * fptr_src_image, FILE *fptr_dest_image)
{
    //Set fp to the begining
    fseek(fptr_src_image, 0, SEEK_SET);
    char header[HEADER_SIZE];
    fread(header, HEADER_SIZE, 1, fptr_src_image);
    fwrite(header, HEADER_SIZE, 1, fptr_dest_image);
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if((encInfo->image_capacity - 54) > 
       (strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file) * 8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i = 0; i < size; i++)
    {
        fread(arr, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], arr); 
        fwrite(arr, 8, 1, fptr_stego_image);
    }
    return e_success; // [FIX] Added return
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> i) & 1);
    }   
}

Status encode_size_to_lsb(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    for(int i = 0; i < 32; i++)
    {
        buffer[i] = (buffer[i] & 0xFE) | ((size >> i) & 1);
    }
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);   
}

Status encode_secret_file_extn_size(long file_size, EncodeInfo *encInfo)
{
    encode_size_to_lsb(file_size, encInfo);
    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image((char*)magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    encode_data_to_image((char*)file_extn, sizeof(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    encode_size_to_lsb(file_size, encInfo);
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    // This is the skeleton controller. 
    // Logic should handle returns. For now, assuming success for skeleton.
    
    // if(open_files(encInfo) == e_failure) return e_failure;
    // if(check_capacity(encInfo) == e_failure) return e_failure;
    // ... etc
    if(open_files(encInfo) == e_failure)
        return e_failure;
    printf("File Opened Successfully\n");
    if(check_capacity(encInfo) == e_failure)
    {
        printf("Capacity Exceeds!\n");
        return e_failure;
    }
    printf("Check Capacity Successfull\n");
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Header File Copy Error:\n");
        return e_failure;
    }
    printf("Header File Copied Successfully\n");

    if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("Magic String Encoding Failed\n");
        return e_failure;
    }
    printf("Encoding Magic String Completed\n");
    strcpy(encInfo->extn_secret_file, strchr(encInfo->secret_fname, '.'));
    if(encode_secret_file_extn_size(sizeof(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("Encoding Secret File Extension Size is Failed\n");
        return e_failure;
    }
    printf("Encoding Secret File Extension Size is completed\n");

    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("Encoding Secret File Extension is failed\n");
        return e_failure;
    }
    printf("Encoding Secret File Extension is completed\n");

    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Encoding Secret File size is failied\n");
        return e_failure;
    }
    printf("Encoding Secret File size is Completed\n");

    return e_success;
}