#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char **argv)
{
   
    
    if(check_operation_type(argv)==e_encode)
    {
        printf("you choosed encoding\n");

        //structure variable
        EncodeInfo encInfo;

        if(read_and_validate_encode_args(argv,&encInfo)==e_success)
        {
            printf("read and validate is successful\n");
             do_encoding(&encInfo);
            
        }
        else
        {
            printf("read and validate is un-successful\n");
            return e_failure;
          
        }
    }

    else if(check_operation_type(argv)==e_decode)
    {
        printf("you choosed decoding\n");
        DecodeInfo decInfo;

        if(read_and_validate_decode_args(argv,&decInfo)==e_success)
        {
            printf("read and validate is successful\n");
             do_decoding(&decInfo);
            
        }
        else
        {
            printf("read and validate is un-successful\n");
            return e_failure;
          
        }
    }

    else
    {
        printf("Invalid input\n");
    }


}