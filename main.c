/*
 * ============================================================
 *  NAME         : Gowtham R
 *  ID           : 26012_019
 *  START DATE   : [01-09-2026]
 *  END DATE     : [29-09-2026]
 *  PROJECT      : LSB Image Steganography
 *  DESCRIPTION  : A command-line C program that hides a text file
 *                 inside a 24-bit BMP image using the least
 *                 significant bit (LSB) of each image byte, and
 *                 extracts it again. A magic string identifies
 *                 stego images, and the image capacity is checked
 *                 before encoding.
 *
 *  SAMPLE INPUT  (Encoding) :
 *     ./a.out -e beautiful.bmp secret.txt stego.bmp
 *
 *  SAMPLE OUTPUT (Encoding) :
 *     1-> Encoding
 *     Files opened successfully
 *     width = 1024
 *     height = 768
 *     Capacity check completed successfully
 *     Secret file size = 12
 *     BMP header copied successfully
 *     Magic string encoded successfully
 *     Secret file extension size encoded successfully
 *     Secret file extension encoded successfully
 *     Secret File size encoded successfully
 *     Secret File data encoded successfully
 *     Remaining data encoded successfully
 *
 *  SAMPLE INPUT  (Decoding) :
 *     ./a.out -d stego.bmp decode.txt
 *
 *  SAMPLE OUTPUT (Decoding) :
 *     1-> Decoding
 *     Decoding files opened successfully
 *     Magic string decoded successfully
 *     Decoded secret file extension size successfully
 *     Secret file extension decoded successfully
 *     Secret file size decoded successfully
 *     Decoded secret file size = 12
 *     Output file opened successfully
 *     Data in secret file decoded successfully
 * ============================================================
 */
#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
     // Step 1 : argc >= 4 true : go to the step 2
     // false : Print the error message and terminate
     // Step 2 :  Call the check_operation_type(argv[1]) == e_encode
     // true : print user selected the encoding part , go to the step 3
     // Step 3 : Declare the structure variable Encodeinfo encinfo;
     // Step 4 : call the  read_and_validate_encode_args(argv , &encinfo ) == e_success
     // true : Go to the step 5;
     // false : return e_failure
     // Step 5 : Call the do_encoding function (&encinfo) == e_success
      // true : print the prompt message ;
     // false : return e_failure

     

     if(check_operation_type(argv[1])==e_encode){
          if(argc<4){
               printf("Insufficient Arguments\n");
          }
          printf("1-> Encodeing\n");
          EncodeInfo encinfo;
          if(read_and_validate_encode_args(argv,&encinfo)==e_success){
               if(do_encoding(&encinfo) == e_success){
                    return e_success;
               }
               else{
                    return e_failure;
               }
          }
          else{
               return e_failure;
          }
     }
     else if(check_operation_type(argv[1])==e_decode){
          if(argc<3){
               printf("Insufficient Arguments\n");
          }
          printf("1-> Decoding\n");
          DecodeInfo decinfo;
          if(read_and_validate_decode_args(argv,&decinfo)==e_success){
               if(do_decoding(&decinfo) == e_success){
                    return e_success;
               }
               else{
                    return e_failure;
               }
          }
          else{
               return e_failure;
          }
     }
}
OperationType check_operation_type(char *symbol)
{
     // Step 1 : check whether ths symbol is having -e or not
     // true : return e_encode
     // false : go to step 2 :
     // Step 2 : check whether ths symbol is having -d or not
     // true : return e_decode
     // false : return e_unsupported

     if(strcmp(symbol,"-e")==0)
     return e_encode;

     if(strcmp(symbol,"-d")==0)
     return e_decode;

     return e_unsupported;
}
