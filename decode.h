#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * decoding secret file from Stego Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Secret File Info */
    char *secret_fname;        // base name given by user (extn appended after decoding)
    FILE *fptr_secret;
    char extn_secret_file[5];
    long size_secret_file;

} DecodeInfo;

/* Decoding function prototypes */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointer for stego image */
Status open_files_decode(DecodeInfo *decInfo);

/* Decode Magic String and compare against MAGIC_STRING */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo, int *size);

/* Decode secret file extension */
Status decode_secret_file_extn(int extn_size, DecodeInfo *decInfo);

/* Open the output secret file (name = secret_fname + decoded extn) */
Status open_secret_file_decode(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode a byte from LSB of image data array */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode a 32-bit size from LSB of image data array */
Status decode_size_from_lsb(char *image_buffer, int *size);

#endif
