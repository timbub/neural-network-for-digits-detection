#ifndef __IDX_READ__
#define __IDX_READ__
#include <stdio.h>
#include <stdlib.h>
typedef struct Data
{
    unsigned char* pixels;
    unsigned char* answer;
    int ntests;
    int nanswer;
} Data;

void read_idx_data(const char* file_name, unsigned char** pixels, int* ntests);
void read_idx_answer(const char* file_name, unsigned char** answer, int* nanswer);
#endif

