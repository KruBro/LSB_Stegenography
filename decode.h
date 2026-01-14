/*
 * File: decode.h
 * Description: Function prototypes and structure definitions for the
 * Decoding (Extraction) process.
 */

#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"  // Contains Status, uint, etc.
#include "common.h" // Contains MAGIC_STRING macro

/* Buffer sizing constants */
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

/* * Structure: DecodeInfo
 * Description: Holds information required to decode the secret file 
 * from the Stego Image.
 */
typedef struct _DecodeInfo
{
    /* Stego Image Info (Input) */
    char *stego_image_fname;    // Filename of stego image
    FILE *fptr_stego_image;     // File pointer to stego image
    char image_data[MAX_IMAGE_BUF_SIZE]; // Temp buffer for image bits

    /* Decoded Secret File Info (Output) */
    char *secret_fname;         // Name of the file to save decoded data
    FILE *fptr_secret;          // File pointer for output file
    char extn_secret_file[MAX_FILE_SUFFIX]; // Decoded extension (e.g., ".txt")
    long size_secret_file;      // Decoded size of the hidden message
    long size_extn_size;        // Decoded size of the extension

} DecodeInfo;

/* * Function Prototypes 
 */

/* Read and validate command line arguments for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Main driver function to perform the entire decoding sequence */
Status do_decoding(DecodeInfo *decInfo);

/* Open the Stego Image and create the Output file */
Status open_files_decode(DecodeInfo *decInfo);

/* Decode and verify the Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode the size of the secret file extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode the secret file extension text */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode the size of the secret file content */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode the actual secret data and write to file */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Generic function: Decodes 'size' bytes from the image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image);

/* Core LSB Algorithm: Extracts a single byte from 8 bytes of image data */
Status decode_lsb_to_byte(char *decode_data, char *image_buffer);

/* Core LSB Algorithm: Extracts a 32-bit integer (size) from 32 bytes of image data */
Status decode_lsb_to_size(long *size, FILE *fptr_stego_image);

#endif