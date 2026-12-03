#include <stdio.h>
#include "common.h"
#include "encode.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    // Create structure variable for encoding
    EncodeInfo encodeInfo;

    // Create structure variable for decoding
    DecodeInfo decodeInfo;

    // Check whether arguments are provided
    if (argc == 1)
    {
        printf(RED "Error: No arguments provided\n" RESET);

        printf("Usage for encoding: %s -e <source_image.bmp> <secret_file> [output_image.bmp]\n",
               argv[0]);

        printf("Usage for decoding: %s -d <stego_image.bmp> [output_file]\n",
               argv[0]);

        return failure;
    }

    // Check the operation type
    Opr_type opr = check_operation(argv[1]);


    // Perform encoding
    if (opr == encode)
    {
        // Check number of arguments for encoding
        if (argc < 4 || argc > 5)
        {
            printf(RED "Error: Invalid number of arguments\n" RESET);

            printf("Usage: %s -e <source_image.bmp> <secret_file> [output_image.bmp]\n",
                   argv[0]);

            return failure;
        }

        // Start encoding
        if (do_encoding(argv, &encodeInfo) == failure)
        {
            printf(RED "Error: Encoding failed\n" RESET);
            return failure;
        }

      
    }


    // Perform decoding
    else if (opr == decode)
    {
        // Check number of arguments for decoding
        if (argc < 3 || argc > 4)
        {
            printf(RED "Error: Invalid number of arguments\n" RESET);

            printf("Usage: %s -d <stego_image.bmp> [output_file]\n",
                   argv[0]);

            return failure;
        }

        // Start decoding
        if (decoding(argv, &decodeInfo) == failure)
        {
            printf(RED "Error: Decoding failed\n" RESET);
            return failure;
        }
    }


    // Invalid operation
    else
    {
        printf(RED "Error: Invalid operation type\n" RESET);
        return failure;
    }

    return success;
}