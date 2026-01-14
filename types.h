/*
 * File: types.h
 * Description: Defines custom data types and enums used across the project
 * to handle status codes and operation modes.
 */

#ifndef TYPES_H
#define TYPES_H

/* User defined type for unsigned integer */
typedef unsigned int uint;

/* * Enum: Status
 * Description: Used as the return type for most functions to indicate result.
 */
typedef enum
{
    e_success,  // Function completed successfully
    e_failure   // Function failed (e.g., file error, validation error)
} Status;

/* * Enum: OperationType
 * Description: Identifies the mode of operation requested by the user.
 */
typedef enum
{
    e_encode,       // User selected Encryption/Encoding (-e)
    e_decode,       // User selected Decryption/Decoding (-d)
    e_unsupported   // Invalid or missing flag
} OperationType;

#endif