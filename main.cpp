#include "idx_read.h"
#include "neuro_func.h"
#include <time.h>

int main(int argc, char* argv[])
{
    Data file_data = {};
    read_idx_data(argv[2], &(file_data.pixels), &(file_data.ntests));
    read_idx_answer(argv[3], &(file_data.answer), &(file_data.nanswer));
    printf("number tests: %d | number answer: %d\n", file_data.ntests, file_data.nanswer);

    if (argc < 2)
    {
        fprintf(stderr, "please write 1. mode: test/train\n2. name file with data\n 3. name file with answer 4. name file with bias and weights");
        exit(1);
    }

    Network net = {};
    if ((strcmp(argv[1], "train")) == 0)
    {
        printf("start train network...\n");
        inicilization_layer_for_train(&(net.l1), INPUT_SIZE,  HIDDEN_SIZE);
        inicilization_layer_for_train(&(net.l2), HIDDEN_SIZE, OUTPUT_SIZE);
        clock_t start = clock();
        learning(file_data, &net, argv[4]);
        clock_t end = clock();
        double seconds = (double)(end - start) / CLOCKS_PER_SEC;
        printf("training time: %.0f sec\n", seconds);
    } else if ((strcmp(argv[1], "test")) == 0)
    {
        printf("start testing network...\n");
        inicilization_layer_for_tests(&net, argv[4]);
        test(file_data, net);
    } else
    {
        printf("wrong name mode\n");
    }

    free(file_data.pixels);
    free(file_data.answer);
    free(net.l1.bias);
    free(net.l2.bias);
    free(net.l1.weight);
    free(net.l2.weight);
}
