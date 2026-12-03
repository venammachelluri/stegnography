#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

// Structure containing encoding information
typedef struct EncodeInfo
{
    // Source image information
    char *src_image_fname;
    FILE *src_image_fptr;

    // Secret file information
    char *secret_fname;
    FILE *secret_fptr;
    char secret_extn[7];
    int secret_extn_size;
    unsigned long int secret_file_size;

    // Output stego image information
    char *output_image_fname;
    FILE *output_image_fptr;

} EncodeInfo;

// Check the operation type
Opr_type check_operation(char *option);

// Validate encoding arguments
Status validate_encode_args(char *argv[], EncodeInfo *encInfo);

// Perform encoding
Status do_encoding(char *argv[], EncodeInfo *encInfo);

// Open required files
Status open_files(EncodeInfo *encInfo);

// Check image capacity
Status check_capacity(EncodeInfo *encInfo);

// Get image size
unsigned int get_image_size_for_bmp(FILE *fptr_image);

// Get secret file size
unsigned int get_file_size(FILE *fptr);

// Copy BMP header
Status copy_bmp_header(EncodeInfo *encInfo);

// Encode magic string
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

// Encode secret file extension
Status encode_secret_file_extn(EncodeInfo *encInfo);

// Encode secret file data
Status encode_secret_file_data(EncodeInfo *encInfo);

// Encode one byte into LSB
Status encode_1byte_to_lsb(char data, char *buffer_8);

// Encode four bytes into LSB
Status encode_4byte_to_lsb(int data, char *buffer_32);

// Copy remaining image data
Status copy_remaining_img_data(EncodeInfo *encInfo);

#endif