#include "decode.h"

// Validate decoding command-line arguments
Status validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Check whether input image is a BMP file
    if (strlen(argv[2]) < 4 ||
        strcmp(argv[2] + strlen(argv[2]) - 4, ".bmp") != 0)
    {
        printf(RED "Error: Stego image must be a .bmp file\n" RESET);
        return failure;
    }

    // Store stego image file name
    decInfo->src_image_fname = argv[2];

    // Set default output file name
    if (argv[3] == NULL)
    {

        strcpy(decInfo->secret_fname, "default_output");
        printf(YELLOW
               "Output file not provided. Using default file: %s\n"
               RESET,
               decInfo->secret_fname);
    }
    else
    {
        // Store user-provided output file name
        strcpy(decInfo->secret_fname, argv[3]);
    }

    return success;
}


// Perform complete decoding
Status decoding(char *argv[], DecodeInfo *decInfo)
{
    // Initialize output file pointer
    decInfo->secret_fptr = NULL;

    

    // Validate decoding arguments
    printf("Validating decode arguments...\n");

    if (validate_decode_args(argv, decInfo) == failure)
    {
        printf(RED "Error: Invalid decode arguments\n" RESET);
        return failure;
    }

    printf(GREEN "Done. All arguments validated successfully.\n\n" RESET);


    // Open stego image
    printf("Opening stego image...\n");

    decInfo->src_image_fptr = fopen(decInfo->src_image_fname, "rb");

    if (decInfo->src_image_fptr == NULL)
    {
        perror("fopen");
        printf(RED "Error: Unable to open stego image\n" RESET);
        return failure;
    }

    printf(GREEN "Stego image opened successfully: %s\n" RESET,
           decInfo->src_image_fname);

    printf(GREEN "Done. Stego image opened successfully.\n\n" RESET);

    // Skip the 54-byte BMP header
    fseek(decInfo->src_image_fptr, 54, SEEK_SET);

    printf(MAGENTA "\n<----- Starting decoding process ----->\n\n" RESET);

    // Decode magic string
    printf("Decoding magic string...\n");

    if (decode_magic_string(decInfo) == failure)
    {
        fclose(decInfo->src_image_fptr);
        return failure;
    }

    //printf(GREEN "Done. Magic string decoded successfully.\n" RESET);

    // Decode secret file extension
    printf("Decoding secret file extension...\n");

    if (decode_secret_file_extn(decInfo) == failure)
    {
        fclose(decInfo->src_image_fptr);

        if (decInfo->secret_fptr != NULL)
        {
            fclose(decInfo->secret_fptr);
        }

        return failure;
    }

    printf(GREEN "Done. Secret file extension decoded successfully.\n" RESET);

    // Decode secret file size
    printf("Decoding secret file size...\n");

    if (decode_secret_file_size(decInfo) == failure)
    {
        fclose(decInfo->src_image_fptr);

        if (decInfo->secret_fptr != NULL)
        {
            fclose(decInfo->secret_fptr);
        }

        return failure;
    }

    printf(GREEN "Done. Secret file size decoded successfully.\n" RESET);

    // Decode secret file data
    printf("Decoding secret file data...\n");

    if (decode_secret_file_data(decInfo) == failure)
    {
        fclose(decInfo->src_image_fptr);

        if (decInfo->secret_fptr != NULL)
        {
            fclose(decInfo->secret_fptr);
        }

        return failure;
    }

    printf(GREEN "Done. Secret file data decoded successfully.\n" RESET);

    // Close stego image
    fclose(decInfo->src_image_fptr);

    // Close output secret file
    fclose(decInfo->secret_fptr);

    printf(MAGENTA "\n<----- Decoding completed successfully. Secret file created: %s ----->\n" RESET,
           decInfo->secret_fname);

    return success;
}


// Decode one byte from 8 image bytes
Status decode_1byte_from_lsb(char *buffer_8, char *data)
{
    // Initialize output byte
    *data = 0;

    // Extract 8 LSBs
    for (int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (buffer_8[i] & 1);
    }

    return success;
}


// Decode four bytes from 32 image bytes
Status decode_4byte_from_lsb(char *buffer_32, int *data)
{
    // Initialize output integer
    *data = 0;

    // Extract 32 LSBs
    for (int i = 0; i < 32; i++)
    {
        *data = (*data << 1) | (buffer_32[i] & 1);
    }

    return success;
}


// Decode and verify magic string
Status decode_magic_string(DecodeInfo *decInfo)
{
    char img_bytes[8];
    char magic_string[3];

    // Decode two characters
    for (int i = 0; i < 2; i++)
    {
        // Read 8 image bytes
        fread(img_bytes, sizeof(img_bytes), 1, decInfo->src_image_fptr);

        // Decode one character
        decode_1byte_from_lsb(img_bytes, &magic_string[i]);
    }

    printf(GREEN "Done. Magic string decoded successfully.\n" RESET);

    // Add string terminating character
    magic_string[2] = '\0';

    // Compare decoded string with original magic string
    if (strcmp(magic_string, MAGIC_STRING) != 0)
    {
        printf(RED "Error: Invalid magic string\n" RESET);
        return failure;
    }

    
    printf("Decoded magic string = %s\n", magic_string);
    printf(GREEN "Magic string verified successfully.\n" RESET);

    return success;
}


// Decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char img_bytes[32];

    // Read 32 image bytes
    fread(img_bytes, sizeof(img_bytes), 1, decInfo->src_image_fptr);

    // Decode extension size
    decode_4byte_from_lsb(img_bytes, &decInfo->secret_extn_size);

    printf("Decoded extension size = %d\n", decInfo->secret_extn_size);

    // Check extension size
    if (decInfo->secret_extn_size <= 0 ||
        decInfo->secret_extn_size >= sizeof(decInfo->secret_extn))
    {
        printf(RED "Error: Invalid secret extension size\n" RESET);
        return failure;
    }

    // Decode each extension character
    for (int i = 0; i < decInfo->secret_extn_size; i++)
    {
        char img_buffer[8];

        // Read 8 image bytes
        fread(img_buffer, sizeof(img_buffer), 1, decInfo->src_image_fptr);

        // Decode one extension character
        decode_1byte_from_lsb(img_buffer, &decInfo->secret_extn[i]);
    }

    // Add string terminating character
    decInfo->secret_extn[decInfo->secret_extn_size] = '\0';

    printf("Decoded extension = %s\n", decInfo->secret_extn);

    // Add extension to output file name
    strcat(decInfo->secret_fname, decInfo->secret_extn);

    printf("Output file name = %s\n", decInfo->secret_fname);

    // Create output secret file
    decInfo->secret_fptr = fopen(decInfo->secret_fname, "wb");

    if (decInfo->secret_fptr == NULL)
    {
        perror("fopen");
        printf(RED "Error: Unable to create output file\n" RESET);
        return failure;
    }

    return success;
}


// Decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char img_bytes[32];

    // Read 32 image bytes
    fread(img_bytes, sizeof(img_bytes), 1, decInfo->src_image_fptr);

    // Decode secret file size
    decode_4byte_from_lsb(img_bytes, (int *)&decInfo->secret_file_size);

    printf("Decoded secret file size = %u bytes\n", decInfo->secret_file_size);

    return success;
}


// Decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char img_bytes[8];
    char secret_data;

    // Decode one byte at a time
    for (unsigned int i = 0; i < decInfo->secret_file_size; i++)
    {
        // Read 8 image bytes
        fread(img_bytes, sizeof(img_bytes), 1, decInfo->src_image_fptr);

        // Decode one secret byte
        decode_1byte_from_lsb(img_bytes, &secret_data);

        // Write decoded byte to output file
        fwrite(&secret_data, sizeof(char), 1, decInfo->secret_fptr);
    }

    return success;
}