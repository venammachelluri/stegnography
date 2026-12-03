#include "encode.h"

// Check operation type
Opr_type check_operation(char *option)
{
    if (strcmp(option, "-e") == 0)
    {
        return encode;
    }
    else if (strcmp(option, "-d") == 0)
    {
        return decode;
    }
    else
    {
        return unsupported;
    }
}


// Perform complete encoding
Status do_encoding(char *argv[], EncodeInfo *encInfo)
{
    // Validate encoding arguments
    if (validate_encode_args(argv, encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. All arguments validated successfully.\n\n" RESET);

    // Open required files
    if (open_files(encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. All files opened successfully.\n" RESET);

    // Check image capacity
    if (check_capacity(encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "\nAll validation checks passed successfully.\n" RESET);

    printf(MAGENTA "\n<----- Starting encoding process ----->\n\n" RESET);

    // Copy BMP header
    printf("Copying image header from source image to output image...\n");

    if (copy_bmp_header(encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. BMP header copied successfully.\n" RESET);

    // Encode magic string
    printf("Encoding magic string...\n");

    if (encode_magic_string(MAGIC_STRING, encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. Magic string encoded successfully.\n" RESET);

    // Encode secret file extension
    printf("Encoding secret file extension...\n");

    if (encode_secret_file_extn(encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. Secret file extension encoded successfully.\n" RESET);

    // Encode secret file size and data
    printf("Encoding secret file data...\n");

    if (encode_secret_file_data(encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. Secret file data encoded successfully.\n" RESET);

    // Copy remaining image data
    printf("Copying remaining image data...\n");

    if (copy_remaining_img_data(encInfo) == failure)
    {
        return failure;
    }

    printf(GREEN "Done. Remaining image data copied successfully.\n" RESET);

    printf(MAGENTA
           "\n<----- Encoding completed successfully. Stego image created: %s ----->\n"
           RESET,
           encInfo->output_image_fname);

    return success;
}


// Validate encoding arguments
Status validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    printf("Validating encode arguments...\n");

    // Check source image extension
    if (strlen(argv[2]) < 4 ||
        strcmp(argv[2] + strlen(argv[2]) - 4, ".bmp") != 0)
    {
        printf(RED
               "Error: Source image file must be a .bmp file\n"
               RESET);

        return failure;
    }

    // Store source image file name
    encInfo->src_image_fname = argv[2];

    // Get secret file extension
    char *extension = strrchr(argv[3], '.');

    if (extension == NULL)
    {
        printf(RED
               "Error: Secret file must have a valid extension\n"
               RESET);

        return failure;
    }

    // Check supported secret file extensions
    if (strcmp(extension, ".txt") != 0 &&
        strcmp(extension, ".c") != 0 &&
        strcmp(extension, ".cpp") != 0 &&
        strcmp(extension, ".sh") != 0)
    {
        printf(RED
               "Error: Secret file must be a .txt, .c, .cpp, or .sh file\n"
               RESET);

        return failure;
    }

    // Store secret file name
    encInfo->secret_fname = argv[3];

    // Store secret file extension
    strcpy(encInfo->secret_extn, extension);

    // Store extension size
    encInfo->secret_extn_size =
        strlen(encInfo->secret_extn);

    // Check output image
    if (argv[4] != NULL)
    {
        // Check output image extension
        if (strlen(argv[4]) < 4 ||
            strcmp(argv[4] + strlen(argv[4]) - 4, ".bmp") != 0)
        {
            printf(RED
                   "Error: Output image file must be a .bmp file\n"
                   RESET);

            return failure;
        }

        // Store output image file name
        encInfo->output_image_fname = argv[4];
    }
    else
    {
        // Set default output image name
        encInfo->output_image_fname =
            "default_stego.bmp";

        printf(YELLOW
               "Output image file not provided. Using default: %s\n"
               RESET,
               encInfo->output_image_fname);
    }

    return success;
}


// Open source, secret and output files
Status open_files(EncodeInfo *encInfo)
{
    printf(MAGENTA "Opening required files...\n" RESET);

    // Open source image
    encInfo->src_image_fptr =
        fopen(encInfo->src_image_fname, "rb");

    if (encInfo->src_image_fptr == NULL)
    {
        perror("fopen");

        fprintf(stderr,
                RED "ERROR: Unable to open file %s\n" RESET,
                encInfo->src_image_fname);

        return failure;
    }

    printf(GREEN
           "Source image file opened successfully: %s\n"
           RESET,
           encInfo->src_image_fname);

    // Open secret file
    encInfo->secret_fptr =
        fopen(encInfo->secret_fname, "rb");

    if (encInfo->secret_fptr == NULL)
    {
        perror("fopen");

        fprintf(stderr,
                RED "ERROR: Unable to open file %s\n" RESET,
                encInfo->secret_fname);

        fclose(encInfo->src_image_fptr);

        return failure;
    }

    printf(GREEN
           "Secret file opened successfully: %s\n"
           RESET,
           encInfo->secret_fname);

    // Open output image
    encInfo->output_image_fptr =
        fopen(encInfo->output_image_fname, "wb");

    if (encInfo->output_image_fptr == NULL)
    {
        perror("fopen");

        fprintf(stderr,
                RED "ERROR: Unable to open file %s\n" RESET,
                encInfo->output_image_fname);

        fclose(encInfo->src_image_fptr);
        fclose(encInfo->secret_fptr);

        return failure;
    }

    printf(GREEN
           "Output image file opened successfully: %s\n"
           RESET,
           encInfo->output_image_fname);

    return success;
}


// Check whether image has enough capacity
Status check_capacity(EncodeInfo *encInfo)
{
    unsigned int image_capacity;
    unsigned int total_bytes_to_encode;

    printf(MAGENTA "\nChecking image capacity...\n" RESET);

    // Print source image name
    printf(YELLOW
           "Source image file: %s\n"
           RESET,
           encInfo->src_image_fname);

    // Get image capacity
    image_capacity =
        get_image_size_for_bmp(encInfo->src_image_fptr);

    printf(BLUE
           "Image capacity: %u bytes\n"
           RESET,
           image_capacity);

    // Print secret file name
    printf(YELLOW
           "Secret file: %s\n"
           RESET,
           encInfo->secret_fname);

    // Get secret file size
    encInfo->secret_file_size =
        get_file_size(encInfo->secret_fptr);

    // Check whether secret file is empty
    if (encInfo->secret_file_size == 0)
    {
        printf(RED
               "Error: Secret file is empty\n"
               RESET);

        return failure;
    }

    printf(GREEN
           "Done. Secret file is not empty\n"
           RESET);

    printf(BLUE
           "Secret file size = %lu bytes\n"
           RESET,
           encInfo->secret_file_size);

    // Get secret extension size
    encInfo->secret_extn_size =
        strlen(encInfo->secret_extn);

    // Calculate total bytes required
    total_bytes_to_encode =
        (strlen(MAGIC_STRING) +
         sizeof(int) +
         encInfo->secret_extn_size +
         sizeof(unsigned int) +
         encInfo->secret_file_size) * 8;

    printf(BLUE
           "Total bytes to encode = %u bytes\n"
           RESET,
           total_bytes_to_encode);

    printf("Checking if image has enough capacity...\n");

    // Check image capacity
    if (total_bytes_to_encode > image_capacity)
    {
        printf(RED
               "Error: Secret file is larger than the available space in the image\n"
               RESET);

        return failure;
    }

    printf(GREEN
           "Done. Image has sufficient capacity\n"
           RESET);

    return success;
}


// Get image size
unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width;
    unsigned int height;

    // Move to width position
    fseek(fptr_image, 18, SEEK_SET);

    // Read width
    fread(&width, sizeof(unsigned int), 1, fptr_image);

    // Read height
    fread(&height, sizeof(unsigned int), 1, fptr_image);

    printf(BLUE "width = %u\n" RESET, width);
    printf(BLUE "height = %u\n" RESET, height);

    // Return image capacity for 24-bit BMP
    return width * height * 3;
}


// Get secret file size
unsigned int get_file_size(FILE *fptr)
{
    unsigned int size;

    // Move to end of file
    fseek(fptr, 0, SEEK_END);

    // Get file size
    size = ftell(fptr);

    // Move back to beginning
    rewind(fptr);

    return size;
}


// Copy BMP header
Status copy_bmp_header(EncodeInfo *encInfo)
{
    char buffer[54];

    // Move source image pointer to beginning
    rewind(encInfo->src_image_fptr);

    // Read BMP header
    fread(buffer, sizeof(buffer), 1,
          encInfo->src_image_fptr);

    // Write BMP header
    fwrite(buffer, sizeof(buffer), 1,
           encInfo->output_image_fptr);

    return success;
}


// Encode magic string
Status encode_magic_string(const char *magic_string,
                           EncodeInfo *encInfo)
{
    char img_bytes[8];

    // Encode each character of magic string
    for (int i = 0;
         magic_string[i] != '\0';
         i++)
    {
        // Read 8 image bytes
        fread(img_bytes, sizeof(img_bytes), 1,
              encInfo->src_image_fptr);

        // Encode one character
        encode_1byte_to_lsb(
            magic_string[i],
            img_bytes);

        // Write modified image bytes
        fwrite(img_bytes, sizeof(img_bytes), 1,
               encInfo->output_image_fptr);
    }

    return success;
}


// Encode one byte into 8 image bytes
Status encode_1byte_to_lsb(char data,
                           char *buffer_8)
{
    int get_bit;

    // Store 8 bits in 8 image bytes
    for (int i = 0; i < 8; i++)
    {
        // Get one bit from secret data
        get_bit = (data >> (7 - i)) & 1;

        // Replace image byte LSB
        buffer_8[i] =
            (buffer_8[i] & 0xFE) | get_bit;
    }

    return success;
}


// Encode secret file extension
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    char img_bytes_size[32];

    // Read 32 image bytes
    fread(img_bytes_size,
          sizeof(img_bytes_size),
          1,
          encInfo->src_image_fptr);

    // Encode extension size
    encode_4byte_to_lsb(
        encInfo->secret_extn_size,
        img_bytes_size);

    // Write modified image bytes
    fwrite(img_bytes_size,
           sizeof(img_bytes_size),
           1,
           encInfo->output_image_fptr);

    // Encode extension characters
    for (int i = 0;
         encInfo->secret_extn[i] != '\0';
         i++)
    {
        char img_bytes_extn[8];

        // Read 8 image bytes
        fread(img_bytes_extn,
              sizeof(img_bytes_extn),
              1,
              encInfo->src_image_fptr);

        // Encode one extension character
        encode_1byte_to_lsb(
            encInfo->secret_extn[i],
            img_bytes_extn);

        // Write modified image bytes
        fwrite(img_bytes_extn,
               sizeof(img_bytes_extn),
               1,
               encInfo->output_image_fptr);
    }

    return success;
}


// Encode four bytes into 32 image bytes
Status encode_4byte_to_lsb(int data,
                           char *buffer_32)
{
    // Store 32 bits in 32 image bytes
    for (int i = 0; i < 32; i++)
    {
        // Get one bit from integer
        int get_bit =
            (data >> (31 - i)) & 1;

        // Replace image byte LSB
        buffer_32[i] =
            (buffer_32[i] & 0xFE) | get_bit;
    }

    return success;
}


// Encode secret file size and data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char img_bytes_size[32];

    // Read 32 image bytes
    fread(img_bytes_size,
          sizeof(img_bytes_size),
          1,
          encInfo->src_image_fptr);

    // Encode secret file size
    encode_4byte_to_lsb(
        encInfo->secret_file_size,
        img_bytes_size);

    // Write modified image bytes
    fwrite(img_bytes_size,
           sizeof(img_bytes_size),
           1,
           encInfo->output_image_fptr);

    // Encode secret file data
    for (unsigned int i = 0;
         i < encInfo->secret_file_size;
         i++)
    {
        char img_bytes_data[8];

        // Read 8 image bytes
        fread(img_bytes_data,
              sizeof(img_bytes_data),
              1,
              encInfo->src_image_fptr);

        // Read one byte from secret file
        char data_byte =
            fgetc(encInfo->secret_fptr);

        // Encode one secret byte
        encode_1byte_to_lsb(
            data_byte,
            img_bytes_data);

        // Write modified image bytes
        fwrite(img_bytes_data,
               sizeof(img_bytes_data),
               1,
               encInfo->output_image_fptr);
    }

    return success;
}


// Copy remaining image data
Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    int data;

    // Copy remaining bytes
    while ((data = fgetc(encInfo->src_image_fptr)) != EOF)
    {
        fputc(data,
              encInfo->output_image_fptr);
    }

    // Close files after encoding
    fclose(encInfo->src_image_fptr);
    fclose(encInfo->secret_fptr);
    fclose(encInfo->output_image_fptr);

    return success;
}