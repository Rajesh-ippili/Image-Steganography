#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "encode.h"
#include "types.h"


OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}


Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        printf("the file is (.bmp) present\n");
        printf(".bmp is storing in the structure\n");

        encInfo->src_image_fname = argv[2];

        if (strstr(argv[3], ".txt") != NULL)
        {
            printf("the comparsion has done\n");
            printf("it is .txt file\n");

            encInfo->secret_fname = argv[3];

            strcpy(encInfo->extn_secret_file, ".txt");

            /* IMPORTANT */
            encInfo->extn_secret_file_size =strlen(encInfo->extn_secret_file);


            if (argv[4] == NULL)
            {
                printf("you have not mention the output file name\n");
                printf("default output file: stego.bmp\n");

                encInfo->stego_image_fname = "stego.bmp";
            }
            else
            {
                if (strstr(argv[4], ".bmp") != NULL)
                {
                    printf("the file is (.bmp) present\n");
                    printf(".bmp is storing in the structure\n");

                    encInfo->stego_image_fname = argv[4];
                }
                else
                {
                    printf("the file is (.bmp) NOT--present\n");
                    return e_failure;
                }
            }
        }
        else
        {
            printf("this is not a .txt file\n");
            return e_failure;
        }
    }
    else
    {
        printf("this is not a .bmp file\n");
        return e_failure;
    }

    return e_success;
}


Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
    {
        printf("in opening the files, there is a error\n");
        return e_failure;
    }


    if (check_capacity(encInfo) == e_failure)
    {
        printf("in check capacity, there is a error\n");
        return e_failure;
    }


    if (copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("error while coping to header\n");
        return e_failure;
    }


    if (encode_magic_string_size(encInfo->magic_size,encInfo) == e_failure)
    {
        return e_failure;
    }


    if (encode_magic_string(encInfo->magic_string,encInfo) == e_failure)
    {
        return e_failure;
    }


    if (encode_secret_file_extn_size(encInfo->extn_secret_file_size,encInfo) == e_failure)
    {
        return e_failure;
    }


    if (encode_secret_file_extn(encInfo->extn_secret_file,
                                encInfo) == e_failure)
    {
        return e_failure;
    }


    if (encode_secret_file_data_size(encInfo->size_secret_file,encInfo) == e_failure)
    {
        return e_failure;
    }


    if (encode_secret_file_data(encInfo->secret_data,encInfo) == e_failure)
    {
        return e_failure;
    }


    if (copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("error while copying remaining image data\n");
        return e_failure;
    }


    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}


Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image =fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        printf("ERROR: Unable to open file %s\n",encInfo->src_image_fname);

        return e_failure;
    }


    encInfo->fptr_secret =
        fopen(encInfo->secret_fname, "r");

    if (encInfo->fptr_secret == NULL)
    {
        printf("ERROR: Unable to open file %s\n",encInfo->secret_fname);

        return e_failure;
    }


    encInfo->fptr_stego_image =
        fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open file %s\n",encInfo->stego_image_fname);

        return e_failure;
    }


    return e_success;
}


Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity =get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file =get_file_size(encInfo->fptr_secret);

    rewind(encInfo->fptr_secret);

    fread(encInfo->secret_data,1,encInfo->size_secret_file,encInfo->fptr_secret);

    printf("Enter the magic string: ");
    scanf(" %[^\n]", encInfo->magic_string);

    encInfo->magic_size =strlen(encInfo->magic_string);

    int size_of_info;

    size_of_info =sizeof(int)+ strlen(encInfo->magic_string)+ sizeof(int)+ strlen(encInfo->extn_secret_file)+ sizeof(int)+ encInfo->size_secret_file;

    if (size_of_info * 8 < encInfo->image_capacity)
    {
        return e_success;
    }

    return e_failure;
}


uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;


    fseek(fptr_image, 18, SEEK_SET);


    fread(&width, sizeof(int), 1, fptr_image);

    printf("width = %u\n", width);


    fread(&height, sizeof(int), 1, fptr_image);

    printf("height = %u\n", height);


    rewind(fptr_image);


    return width * height * 3;
}


uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);

    uint secret_size = ftell(fptr);

    rewind(fptr);

    return secret_size;
}


Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_dest_image)
{
    char buffer[54];


    rewind(fptr_src_image);


    if (fread(buffer, 54, 1, fptr_src_image) != 1)
    {
        return e_failure;
    }


    if (fwrite(buffer, 54, 1, fptr_dest_image) != 1)
    {
        return e_failure;
    }


    printf("header completed successfully");

    return e_success;
}


Status encode_magic_string_size(int file_size,EncodeInfo *encInfo)
{
    if (encode_byte_to_lsb(file_size, encInfo) == e_success)
    {
        printf("encoded magic string size completed\n");
    }
    else
    {
        printf("encoded magic string size not completed\n");
        return e_failure;
    }

    return e_success;
}


Status encode_magic_string(char *magic_string,EncodeInfo *encInfo)
{
    if (encode_data_to_image(magic_string, encInfo) == e_success)
    {
        printf("encoded magic string completed\n");
    }
    else
    {
        printf("encoded magic string not completed\n");
        return e_failure;
    }

    return e_success;
}


Status encode_secret_file_extn_size(int file_size,EncodeInfo *encInfo)
{
    if (encode_byte_to_lsb(file_size, encInfo) == e_success)
    {
        printf("encoded secret_file_extn_size completed\n");
    }
    else
    {
        printf("encoded secret_file_extn_size not completed\n");
        return e_failure;
    }

    return e_success;
}


Status encode_secret_file_extn(const char *file_extn,EncodeInfo *encInfo)
{
    if (encode_data_to_image(file_extn, encInfo) == e_success)
    {
        printf("encoded secret_file_extn completed\n");
    }
    else
    {
        printf("encoded secret_file_extn not completed\n");
        return e_failure;
    }

    return e_success;
}


Status encode_secret_file_data_size(int file_size,EncodeInfo *encInfo)
{
    if (encode_byte_to_lsb(file_size, encInfo) == e_success)
    {
        printf("encoded secret_file_data_size completed\n");
    }
    else
    {
        printf("encoded secret_file_data_size not completed\n");
        return e_failure;
    }

    return e_success;
}


Status encode_secret_file_data(const char *secret_file,EncodeInfo *encInfo)
{
    if (encode_data_to_image(secret_file, encInfo) == e_success)
    {
        printf("encoded secret_file_data completed\n");
    }
    else
    {
        printf("encoded secret_file_data not completed\n");
        return e_failure;
    }

    return e_success;
}


Status encode_byte_to_lsb(int n,EncodeInfo *encInfo)
{
    char arr[32];


    if (fread(arr, 1, 32,
              encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }


    for (int i = 0; i < 32; i++)
    {
        int bit = (n >> i) & 1;


        arr[i] = arr[i] & (~1);

        arr[i] = arr[i] | bit;
    }


    if (fwrite(arr, 1, 32,encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }


    return e_success;
}


Status encode_data_to_image(const char *buffer,EncodeInfo *encInfo)
{
    char arr[8];


    for (int j = 0; buffer[j] != '\0'; j++)
    {
        char ch = buffer[j];


        if (fread(arr, 1, 8,encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }


        for (int i = 0; i < 8; i++)
        {
            int bit = (ch >> i) & 1;


            arr[i] = arr[i] & (~1);

            arr[i] = arr[i] | bit;
        }


        if (fwrite(arr, 1, 8,encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }


    return e_success;
}


Status copy_remaining_img_data(FILE *fptr_src,FILE *fptr_dest)
{
    char ch;


    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }


    return e_success;
}