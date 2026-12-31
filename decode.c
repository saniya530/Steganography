#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/*
 * Read and validate Decode args from argv
 * Input: argv (command line args)
 * Output: encInfo -> stego_image_fname, secret_fname populated
 * Description:
 *   argv[2] -> must be a .bmp file -> stego_image_fname
 *   argv[3] -> optional output file base name (extension is
 *              recovered from the stego image itself, so the
 *              user does not need to supply one). Defaults to
 *              "decode" if not given.
 */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // step 1 -> check argv[2] is having .bmp or not
    char *dot = strrchr(argv[2], '.');
    if (dot != NULL && strcmp(dot, ".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    // step 2 -> argv[3] is optional output file name.
    // No extension is required here — if one isn't given,
    // open_secret_file_decode() appends the extension that
    // gets decoded from the stego image (e.g. "decode" -> "decode.txt").
    if (argv[3] != NULL)
    {
        decInfo->secret_fname = argv[3];
    }
    else
    {
        decInfo->secret_fname = "decode";
    }

    return e_success;
}

/*
 * Open the stego image file (read mode)
 */
Status open_files_decode(DecodeInfo *decInfo)
{
    // Stego Image file
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }

    return e_success;
}

/*
 * Decode a single byte from the LSBs of 8 image bytes
 * (mirror of encode_byte_to_lsb)
 */
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (image_buffer[i] & 0x01);
    }

    return e_success;
}

/*
 * Decode a 32-bit size value from the LSBs of 32 image bytes
 * (mirror of encode_size_to_lsb)
 */
Status decode_size_from_lsb(char *image_buffer, int *size)
{
    *size = 0;

    for (int i = 0; i < 32; i++)
    {
        *size = (*size << 1) | (image_buffer[i] & 0x01);
    }

    return e_success;
}

/*
 * Decode the magic string (length = strlen(MAGIC_STRING)) byte by byte
 * from the stego image. Caller compares result against MAGIC_STRING.
 */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{
    char buffer[8];
    int len = strlen(MAGIC_STRING);

    for (int i = 0; i < len; i++)
    {
        // read 8 bytes from stego image
        fread(buffer, 8, 1, decInfo->fptr_stego_image);

        // decode 1 byte from those 8 LSBs
        decode_byte_from_lsb(&magic_string[i], buffer);
    }
    magic_string[len] = '\0';

    return e_success;
}

/*
 * Decode secret file extension size (32 bits)
 */
Status decode_secret_file_extn_size(DecodeInfo *decInfo, int *size)
{
    char buffer[32];

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_size_from_lsb(buffer, size);

    return e_success;
}

/*
 * Decode secret file extension, extn_size bytes
 */
Status decode_secret_file_extn(int extn_size, DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < extn_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_byte_from_lsb(&decInfo->extn_secret_file[i], buffer);
    }
    decInfo->extn_secret_file[extn_size] = '\0';

    return e_success;
}

/*
 * Build the final output file name and open it for writing.
 *
 * If the base name the user gave (argv[3]) already has an
 * extension (e.g. "output.txt"), it is used as-is. Otherwise
 * (e.g. "output", or the default "decode") the extension
 * recovered from the stego image is appended, so a decoded
 * .txt secret always ends up as "<base>.txt".
 */
Status open_secret_file_decode(DecodeInfo *decInfo)
{
    char final_fname[110];

    strcpy(final_fname, decInfo->secret_fname);

    if (strrchr(decInfo->secret_fname, '.') == NULL)
    {
        strcat(final_fname, decInfo->extn_secret_file);
    }

    decInfo->fptr_secret = fopen(final_fname, "wb");
    if (decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", final_fname);

        return e_failure;
    }

    printf("Output secret file: %s\n", final_fname);

    return e_success;
}

/*
 * Decode secret file size (32 bits)
 */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    int size;

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_size_from_lsb(buffer, &size);
    decInfo->size_secret_file = size;

    return e_success;
}

/*
 * Decode secret file data, byte by byte, and write straight to
 * the output secret file (not buffered into a fixed array, since
 * the secret data can be larger than a small local buffer)
 */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        // read 8 bytes from stego image
        fread(buffer, 8, 1, decInfo->fptr_stego_image);

        // decode 1 byte from those 8 LSBs
        decode_byte_from_lsb(&ch, buffer);

        // write the decoded byte to the output secret file
        fwrite(&ch, 1, 1, decInfo->fptr_secret);
    }

    return e_success;
}

/*
 * Master decode routine - mirrors do_encoding()
 */
Status do_decoding(DecodeInfo *decInfo)
{
    // step 1 -> open stego image file
    if (open_files_decode(decInfo) == e_failure)
    {
        printf("Error: Unable to open files.\n");
        return e_failure;
    }
    printf("Files opened successfully.\n");

    // step 2 -> skip the 54 byte BMP header
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // step 3 -> decode & validate magic string
    char magic_string[10];
    if (decode_magic_string(magic_string, decInfo) == e_failure)
    {
        printf("Error: Magic string decoding failed.\n");
        return e_failure;
    }
    printf("Decoded magic = [%s]\n", magic_string);
    printf("Expected magic = [%s]\n", MAGIC_STRING);
    if (strcmp(magic_string, MAGIC_STRING) != 0)
    {
        printf("Error: Magic string does not match. Not a valid stego file.\n");
        return e_failure;
    }
    printf("Magic string matched successfully.\n");

    // step 4 -> decode secret file extension size
    int extn_size = 0;
    if (decode_secret_file_extn_size(decInfo, &extn_size) == e_failure)
    {
        printf("Error: Extension size decoding failed.\n");
        return e_failure;
    }

    // step 5 -> decode secret file extension
    if (decode_secret_file_extn(extn_size, decInfo) == e_failure)
    {
        printf("Error: Extension decoding failed.\n");
        return e_failure;
    }
    printf("Secret file extension decoded successfully: %s\n", decInfo->extn_secret_file);

    // step 6 -> open output secret file (name + decoded extn)
    if (open_secret_file_decode(decInfo) == e_failure)
    {
        printf("Error: Unable to open output secret file.\n");
        return e_failure;
    }

    // step 7 -> decode secret file size
    if (decode_secret_file_size(decInfo) == e_failure)
    {
        printf("Error: Secret file size decoding failed.\n");
        return e_failure;
    }

    // step 8 -> decode secret file data
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        printf("Error: Secret file data decoding failed.\n");
        return e_failure;
    }
    printf("Secret file data decoded successfully.\n");

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_secret);

    return e_success;

}
