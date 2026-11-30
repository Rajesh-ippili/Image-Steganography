#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "types.h"


Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        printf("the file is (.bmp) present\n");
        printf(".bmp is storing in the structure\n");

        decInfo->dest_image_fname = argv[2];
    }
    else
    {
        printf("this is not a .bmp file\n");
        return e_failure;
    }

    return e_success;
}


Status open_decode_file(DecodeInfo *decInfo)
{
    decInfo->fptr_dest_image =
        fopen(decInfo->dest_image_fname, "rb");

    if (decInfo->fptr_dest_image == NULL)
    {
        printf("ERROR: Unable to open file %s\n",decInfo->dest_image_fname);

        return e_failure;
    }

    return e_success;
}


Status do_decoding(DecodeInfo *decInfo)
{
    int magic_size;
    int extn_size;
    int secret_file_size;

    char magic_string[100];
    char extn[20];

    if (open_decode_file(decInfo) == e_failure)
    {
        printf("in opening the files, there is a error\n");
        return e_failure;
    }

    printf("successfully opened file\n");

    fseek(decInfo->fptr_dest_image, 54, SEEK_SET);


    printf("Enter the magic string: ");

    scanf(" %[^\n]", decInfo->magic_string);

    decInfo->magic_size = strlen(decInfo->magic_string);


    /* Decode magic size */

    if (decode_byte_to_lsb(&magic_size, decInfo) == e_failure)
    {
        printf("decoded magic string size not completed\n");
        return e_failure;
    }

    printf("decoded magic string size completed\n");


    /* Compare magic size */

    if (magic_size != decInfo->magic_size)
    {
        printf("user entered magic string size is not matching\n");

        fclose(decInfo->fptr_dest_image);

        return e_failure;
    }


    /* Decode magic string */

    if (decode_data_to_image(magic_string,magic_size,decInfo) == e_failure)
    {
        printf("decoded magic string not completed\n");
        return e_failure;
    }

    magic_string[magic_size] = '\0';

    printf("decoded magic string completed\n");


    /* Compare magic string */

    if (strcmp(magic_string, decInfo->magic_string) != 0)
    {
        printf("Magic string is not matching\n");

        fclose(decInfo->fptr_dest_image);

        return e_failure;
    }

    printf("Magic string matched successfully\n");


    /* Decode extension size */

    if (decode_byte_to_lsb(&extn_size, decInfo) == e_failure)
    {
        printf("decoded secret file extension size not completed\n");
        return e_failure;
    }

    printf("decoded secret file extension size completed\n");

    printf("extn_size -> %d\n", extn_size);


    /* Decode extension */

    if (decode_data_to_image(extn,extn_size,decInfo) == e_failure)
    {
        printf("decoded secret file extension not completed\n");
        return e_failure;
    }

    extn[extn_size] = '\0';

    printf("decoded secret file extension completed\n");

    printf("Secret file extension : %s\n", extn);


    /* Decode secret file size */

    if (decode_byte_to_lsb(&secret_file_size, decInfo) == e_failure)
    {
        printf("decoded secret file data size not completed\n");
        return e_failure;
    }

    printf("decoded secret file data size completed\n");

    printf("Secret file size : %d\n", secret_file_size);


    /* Allocate memory */

    char *secret_data = malloc(secret_file_size);

    if (secret_data == NULL)
    {
        printf("Memory allocation failed\n");

        fclose(decInfo->fptr_dest_image);

        return e_failure;
    }

    

    /* Decode secret data */

    if (decode_data_to_image(secret_data,secret_file_size,decInfo) == e_failure)
    {
        printf("decoded secret file data not completed\n");

        free(secret_data);

        fclose(decInfo->fptr_dest_image);

        return e_failure;
    }

    printf("decoded secret file data completed\n");
    printf("%s\n",secret_data);


    /* Create output file */

    char output_fname[50];

    strcpy(output_fname, "output");
    strcat(output_fname, extn);


    FILE *fptr_output;

    fptr_output = fopen(output_fname, "wb");

    if (fptr_output == NULL)
    {
        printf("Unable to create output file\n");

        free(secret_data);

        fclose(decInfo->fptr_dest_image);

        return e_failure;
    }


    /* Write decoded data */

    fwrite(secret_data, 1, secret_file_size, fptr_output);

    fclose(fptr_output);

    printf("Decoded file successfully stored as %s\n",
           output_fname);


    free(secret_data);

    fclose(decInfo->fptr_dest_image);

    return e_success;
}


Status decode_byte_to_lsb(int *data, DecodeInfo *decInfo)
{
    unsigned char arr[32];

    if (fread(arr, 1, 32,decInfo->fptr_dest_image) != 32)
    {
        return e_failure;
    }

    int value = 0;

    for (int i = 0; i < 32; i++)
    {
        int bit = arr[i] & 1;

        value = value | (bit << i);
    }

    *data = value;

    return e_success;
}


Status decode_data_to_image(char *buffer, int size,DecodeInfo *decInfo)
{
    for (int j = 0; j < size; j++)
    {
        unsigned char arr[8];

        if (fread(arr, 1, 8,decInfo->fptr_dest_image) != 8)
        {
            return e_failure;
        }

        char ch = 0;

        for (int i = 0; i < 8; i++)
        {
            int bit = arr[i] & 1;

            ch = ch | (bit << i);
        }

        buffer[j] = ch;
    }

    return e_success;
}
