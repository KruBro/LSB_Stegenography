/*
 * File: encode.h
 * Description: Function prototypes and structure definitions for the
 * Encoding (Steganography) process.
 */

#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h" // Contains Status, uint, OperationType

/* * Constants for Buffer Sizes
 * MAX_SECRET_BUF_SIZE: Size of chunk to read from secret file (1 byte)
 * MAX_IMAGE_BUF_SIZE:  Size of chunk to read from image (8 bytes needed to store 1 byte of secret)
 * MAX_FILE_SUFFIX:     Max length for file extension (e.g., ".txt" + null)
 */
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

/* * Structure: EncodeInfo
 * Description: Holds all necessary information for the encoding process,
 * including file pointers, file names, and image capacity data.
 */
typedef struct _EncodeInfo
{
    /* Source Image info (The clean image) */
    char *src_image_fname;      // Filename of the source BMP
    FILE *fptr_src_image;       // File pointer for source BMP
    uint image_capacity;        // Total bytes available in image
    uint bits_per_pixel;        // BPP (usually 24 for BMP)
    char image_data[MAX_IMAGE_BUF_SIZE]; // Temp buffer for image data

    /* Secret File Info (The data to hide) */
    char *secret_fname;         // Filename of the secret file
    FILE *fptr_secret;          // File pointer for secret file
    char extn_secret_file[MAX_FILE_SUFFIX]; // Extension (e.g., ".txt")
    char secret_data[MAX_SECRET_BUF_SIZE];  // Temp buffer for secret data
    long size_secret_file;      // Size of the secret file in bytes

    /* Stego Image Info (The output image) */
    char *stego_image_fname;    // Filename for output BMP
    FILE *fptr_stego_image;     // File pointer for output BMP

} EncodeInfo;

/* * Function Prototypes 
 */

/* Check operation type based on argv[1] (-e or -d) */
OperationType check_operation_type(char *argv[]);

/* Read and validate command line arguments for encoding */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

/* Main driver function to perform the entire encoding sequence */
Status do_encoding(EncodeInfo *encInfo);

/* Open all required files (Source, Secret, Output) */
Status open_files(EncodeInfo *encInfo);

/* Check if the source image has enough capacity to hold the secret data */
Status check_capacity(EncodeInfo *encInfo);

/* Get the size of the image data (excluding header) */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Get the size of a generic file */
uint get_file_size(FILE *fptr);

/* Copy the BMP header (first 54 bytes) from source to destination */
Status copy_bmp_header(FILE * fptr_src_image, FILE *fptr_dest_image);

/* Encode the Magic String ("#*") to identify the image later */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

/* Encode the Secret File Extension (e.g., ".txt") */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

/* Encode the size (length) of the extension */
Status encode_secret_file_extn_size(long file_size, EncodeInfo *encInfo);

/* Encode the size of the actual secret content */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo);

/* Encode the actual content of the secret file */
Status encode_secret_file_data(EncodeInfo *encInfo);

/* Generic function: Encodes a string/data buffer into the image */
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image);

/* Generic function: Encodes a numeric size (int/long) into the LSBs */
Status encode_size_to_lsb(int size, EncodeInfo *encInfo);

/* Core LSB Algorithm: Encodes a single byte of data into 8 bytes of image buffer */
Status encode_byte_to_lsb(char data, char *image_buffer);

/* Copy remaining raw image data after encoding is complete */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif