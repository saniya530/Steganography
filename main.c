/*Name: Saniya Mehak
 Batch: 12A
  Date:07/09/2026
  Description : LSB (Least Significant Bit) Image Steganography is a technique used to hide secret 
                information inside an image without making noticeable changes to the image.
                In this method, the least significant bit (LSB) of the image's pixel data is modified to 
                store the bits of the secret information. Since the LSB contributes very little to the overall 
                pixel value, changing it usually causes only a very small and visually unnoticeable change in 
                the image.
*/
#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include <string.h>

OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    //step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
        // yes -> EncodeInfo encInfo;
            // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
                // failure -> print error msg and stop
                // success -> print success msg 
                            // check do_encoding(&encInfo) is returning e_success or e_failure
                                    // failure -> print error msg and stop
                                    // success -> print success msg and stop
    if(argc < 2)
    {
        printf("Insufficient arguments.\n");
        printf("./a.out: Encoding->%s -e <beautiful.bmp> <secret.txt> [output.bmp]\n",argv[0]);
        printf("./a.out: Decoding->%s -d <stego.bmp> [output.bmp]\n",argv[0]);
        return e_failure;
    }

    // Step 2: Check operation type

    if(check_operation_type(argv[1]) == e_encode)
    {
        if(argc<4)
        {
            printf("Insufficient arguments for encoding\n");
            printf("./a.out: Encoding->%s -e <beautiful.bmp> <secret.txt> [output.bmp]\n",argv[2]);
            return 0;
        }
        EncodeInfo encInfo;

        // Step 3: Validate encode arguments

        if(read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Error: Invalid encode arguments.\n");
            return 1;
        }
        else
        {
            printf("Arguments are valid.\n");
        }

        // Step 4: Perform encoding

        if(do_encoding(&encInfo) == e_failure)
        {
            printf("Encoding failed.\n");
            return 1;
        }
        else
        {
            printf("Encoding successful.\n");
        }
    }
    else if(check_operation_type(argv[1]) == e_decode) //checking if it is decoding
    {
        if(argc<3)
        {
            printf("Insufficient arguments for decoding.\n");
            printf("./a.out: Decoding->%s -d <stego.bmp> [output.bmp]\n",argv[2]);
            return e_failure;
        }

        DecodeInfo decInfo;

        // Step 3: Validate decode arguments

        if(read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Error: Invalid decode arguments.\n");
            return 1;
        }
        else
        {
            printf("Arguments are valid.\n");
        }

        // Step 4: Perform decoding

        if(do_decoding(&decInfo) == e_failure)
        {
            printf("Decoding failed.\n");
            return 1;
        }
        else
        {
            printf("Decoding successful.\n");
        }
    }
    else
    {
        printf("The operation type is unsupported.\n");
        return 1;
    }

    return 0;
    }
    

OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
        // yes -> return e_encode
     
    // step 2 -> check symbol is -d or not
        // yes -> return e_decode

    // return e_unsupported

    if(strcmp("-e",symbol)==0)
    {
        return e_encode;
    }
    else if(strcmp("-d",symbol)==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}