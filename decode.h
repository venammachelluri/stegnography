#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

// Structure containing decoding information
typedef struct DecodeInfo
{
    // Stego image information
    char *src_image_fname;
    FILE *src_image_fptr;

    // Output secret file information
    char secret_fname[50];
    FILE *secret_fptr;

    // Secret file extension
    char secret_extn[7];
    int secret_extn_size;

    // Secret file size
    unsigned int secret_file_size;

} DecodeInfo;

// Validate decoding arguments
Status validate_decode_args(char *argv[], DecodeInfo *decInfo);

// Perform decoding
Status decoding(char *argv[], DecodeInfo *decInfo);

// Decode one byte from LSB
Status decode_1byte_from_lsb(char *buffer_8, char *data);

// Decode four bytes from LSB
Status decode_4byte_from_lsb(char *buffer_32, int *data);

// Decode magic string
Status decode_magic_string(DecodeInfo *decInfo);

// Decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo);

// Decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo);

// Decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif