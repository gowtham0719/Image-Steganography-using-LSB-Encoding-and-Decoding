#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    /* Check .bmp extension */
    /* Store stego image name */

    char *ptr = strstr(argv[2],".bmp");
    if(strcmp(ptr,".bmp")==0){
        decInfo->stego_image_fname = argv[2];
    }
    else{
        printf("\nError: Invalid input image file format -> it should be .bmp\n");
        return e_failure;
    }
    /* Store output file name if provided */

    if(argv[3]!=NULL){
        ptr = strstr(argv[3],".");
        if(strcmp(ptr,".txt")==0){
            decInfo->output_fname = argv[3];
            return e_success;
        }
        else{
            printf("\nError: Invalid output image file format -> it should be .txt\n");
            return e_failure;
        }
    }
    else{
        decInfo->output_fname = "default_dec.txt";
        return e_success;
    }

    return e_success;
}



/* Perform the decoding */

Status do_decoding(DecodeInfo *decInfo)
{

    if(open_decode_files(decInfo)==e_success){
        printf("Decoding files opened successfully\n");
        fseek(decInfo->fptr_stego_image,54,SEEK_SET); //For skiping bmp header
        if(decode_magic_string(MAGIC_STRING,decInfo)==e_success){
            printf("Magic string decoded successfully\n");
            if(decode_secret_file_extn_size(&decInfo->extn_size,decInfo)==e_success){
                printf("Decoded secret file extension size successfully\n");
                if(decode_secret_file_extn(decInfo->extn_secret_file,decInfo->extn_size,decInfo)==e_success){
                    printf("Secret file extension decoded successfully\n");
                    if(decode_secret_file_size(&decInfo->size_secret_file,decInfo)==e_success){
                        printf("Secret file size decoded successfully\n");
                        printf("Decoded secret file size = %d\n", decInfo->size_secret_file);
                        if(open_output_file(decInfo)==e_success){
                            printf("Output file opened successfully\n");
                            if(decode_secret_file_data(decInfo)==e_success){
                                printf("Data in secret file decoded successfully\n");
                                fclose(decInfo->fptr_stego_image);
                                fclose(decInfo->fptr_output);
                                return e_success;
                            }
                            else{
                                printf("Error: Decoding data in secret file failed\n");
                                fclose(decInfo->fptr_stego_image);
                                fclose(decInfo->fptr_output);
                                return e_failure;
                            }
                        }
                        else{
                            printf("Error: Opening output file failed\n");
                            return e_failure;
                        }
                    }
                    else{
                        printf("Error: Decoding secret file size failed\n");
                        return e_failure;
                    }
                }
                else{
                    printf("Error: Decoding secret file extension failed\n");
                    return e_failure;
                }
            }
            else{
                printf("Error: Decoding secret file extension size failed\n");
                return e_failure;
            }
        }
        else{
            printf("Error: Decoding magic string failed\n");
            return e_failure;
        }
    }
    else{
        printf("Error: opening decoding files failed\n");
        return e_failure;
    }

}


/* Get file pointer for input and output files */

Status open_decode_files(DecodeInfo *decInfo)
{
    /*
     * Open stego image in read binary mode
     *
     * fopen(decInfo->stego_image_fname, "rb")
     *
     * Check whether fopen() is successful
     *
     * Store FILE pointer in:
     *      decInfo->fptr_stego_image
     */

    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"r");

    if(decInfo->fptr_stego_image==NULL){
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }

    /*
     * Output file will be opened later
     * after decoding the secret file extension.
     */

    return e_success;
}


/* Decode a byte from LSB of image data */

Status decode_byte_from_lsb(char *data, char *imageBuffer)
{
    /*
     * imageBuffer contains 8 bytes from stego image.
     *
     * Extract LSB from each byte.
     *
     * Construct one byte of secret data.
     *
     * Store the decoded byte in:
     *      *data
     *
     */
    *data =0;
    for(int i=0;i<8;i++){
        *data = *data | (( imageBuffer[i] & 1)<<i);

    }

    return e_success;
}


/* Decode a size from LSB of image data */

Status decode_size_from_lsb(int *size, char *imageBuffer)
{
    /*
     * imageBuffer contains enough image bytes
     * to represent an integer.
     *
     * Extract the LSBs.
     *
     * Reconstruct the integer.
     *
     * Store result in:
     *      *size
     */

    *size =0;
    for(int i=0;i<32;i++){
        *size = *size | (( imageBuffer[i] & 1)<<i);

    }

    return e_success;
}


/* Decode Magic String */

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    /*
     * 1. Determine the length of magic_string.
     *
     * 2. Read required number of bytes from
     *    stego image.
     *
     * 3. For every character:
     *
     *      - Read 8 image bytes
     *      - Decode one character
     *
     * 4. Compare decoded magic string with
     *    magic_string.
     *
     * 5. If they match:
     *      return e_success
     *
     *    Otherwise:
     *      return e_failure
     */

    char image_buffer[8];
    char decoded_char;

    for(int i=0;magic_string[i];i++){
        if(fread(image_buffer,1,8,decInfo->fptr_stego_image)!=8){
            return e_failure;
        }
        decode_byte_from_lsb(&decoded_char,image_buffer);
        if(decoded_char != magic_string[i]){
            return e_failure;
        }
    }

    return e_success;
}


/* Decode Secret File Extension Size */

Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    /*
     * Read required number of image bytes.
     *
     * Decode integer using:
     *
     *      decode_size_from_lsb()
     *
     * Store result in:
     *
     *      *size
     */
    char image_buffer[32];

    if(fread(image_buffer,1,32,decInfo->fptr_stego_image)!=32){
        return e_failure;
    }
    if(decode_size_from_lsb(size,image_buffer)==e_failure){
        return e_failure;
    }

    return e_success;
}


/* Decode Secret File Extension */

Status decode_secret_file_extn(char *file_extn,int size,DecodeInfo *decInfo)
{
    /*
     * Repeat 'size' times:
     *
     *      Read 8 bytes from stego image
     *
     *      Decode one character
     *
     *      Store character in file_extn[]
     *
     * Finally:
     *
     *      file_extn[size] = '\0';
     */

    char image_buffer[8];
    
    int i;
    for(i=0;i<size;i++){
        if(fread(image_buffer,1,8,decInfo->fptr_stego_image)!=8){
            return e_failure;
        }
        if(decode_byte_from_lsb(&file_extn[i],image_buffer)==e_failure){
            return e_failure;
        }
    }

    file_extn[i] = '\0';

    return e_success;
}


/* Decode Secret File Size */

Status decode_secret_file_size(int *file_size, DecodeInfo *decInfo)
{
    /*
     * Decode the size of secret file.
     *
     * Use:
     *
     *      decode_size_from_lsb()
     *
     * Store the result in:
     *
     *      *file_size
     */

    char image_buffer[32];
    if(fread(image_buffer,1,32,decInfo->fptr_stego_image)!=32){
        return e_failure;
    }
    if(decode_size_from_lsb(file_size,image_buffer)==e_failure){
        return e_failure;
    }

    

    return e_success;
}


/* Open Output File */

Status open_output_file(DecodeInfo *decInfo)
{
    /*
     * Open output file in write binary mode.
     *
     * fopen(decInfo->output_fname, "wb")
     *
     * Check whether fopen() is successful.
     *
     * Store FILE pointer in:
     *
     *      decInfo->fptr_output
     */

    
    decInfo->fptr_output = fopen(decInfo->output_fname,"w");
    if(decInfo->fptr_output==NULL){
        return e_failure;
    }
    

    return e_success;
}


/* Decode Secret File Data */

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char data;

    for(int i = 0; i < decInfo->size_secret_file; i++)
    {
        if(fread(image_buffer, 1, 8,
                 decInfo->fptr_stego_image) != 8)
        {
            printf("ERROR: fread failed at byte %d\n", i);
            return e_failure;
        }

        if(decode_byte_from_lsb(&data, image_buffer) == e_failure)
        {
            printf("ERROR: decode_byte_from_lsb failed at byte %d\n", i);
            return e_failure;
        }

        if(fwrite(&data, sizeof(char), 1,
                  decInfo->fptr_output) != 1)
        {
            printf("ERROR: fwrite failed at byte %d\n", i);
            return e_failure;
        }
    }

    return e_success;
}


