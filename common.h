/*
 * File: common.h
 * Description: Contains global definitions and macros shared between
 * encoding and decoding operations.
 * Author: [Your Name]
 * Date: [Current Date]
 */

#ifndef COMMON_H
#define COMMON_H

/* * Magic String: "#*"
 * Description: A unique identifier embedded at the start of the stego-image.
 * The decoder checks for this string first. If found, it confirms
 * that the image has been encoded by this program.
 */
#define MAGIC_STRING "#*"

#endif