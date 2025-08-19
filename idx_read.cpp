#include "idx_read.h"

void read_idx_data(const char* file_name, unsigned char** pixels, int* ntests)
{
    FILE* file = fopen(file_name, "rb");
    int type_data = 0;
    int height    = 0;
    int width     = 0;
    fread(&type_data, sizeof(int), 1, file);
    fread(ntests, sizeof(int), 1, file);
    *ntests = __builtin_bswap32(*ntests); //reverse bytes

    fread(&height, sizeof(int), 1, file);
    fread(&width, sizeof(int), 1, file);
    height = __builtin_bswap32(height);  //reverse bytes
    width  = __builtin_bswap32(width);   //reverse bytes

    *pixels = (unsigned char*) calloc(height*width*(*ntests), sizeof(unsigned char));
    fread(*pixels, sizeof(unsigned char), height*width*(*ntests), file);

    //printf("width: %d, height: %d\n", width, height);
    //for(int i = 0; i <= *ntests; i++)
    //{
    //    if ((*pixels)[i] > 128) {
    //            printf("#");
    //        } else {
    //            printf(".");
    //        }
    //    if (i % 28 == 0) printf("\n");
    //}

    fclose(file);
}

void read_idx_answer(const char* file_name, unsigned char** answer, int* nanswer)
{
    FILE* file = fopen(file_name, "rb");
    int type_data = 0;
    fread(&type_data, sizeof(int), 1, file);
    fread(nanswer, sizeof(int), 1, file);
    *nanswer = __builtin_bswap32(*nanswer); //reverse bytes
    *answer = (unsigned char*) calloc(*nanswer, sizeof(unsigned char));
    fread(*answer, sizeof(unsigned char), *nanswer, file);
    fclose(file);
}

