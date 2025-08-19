#ifndef __NEUROFUNC__
#define __NEUROFUNC__
#include "idx_read.h"
#include <cmath>
#include <string.h>

const int INPUT_SIZE  = 784;
const int HIDDEN_SIZE = 256;
const int OUTPUT_SIZE = 10;
const float LEARNING_RATE = 0.005f;
const float TRAINING_PART = 0.9f;

typedef struct Layer
{
    float* bias;
    float* weight;
    int    input_size;
    int    output_size;
} Layer;

typedef struct Network
{
    Layer l1;
    Layer l2;
} Network;

void inicilization_layer_for_train(Layer* layer, int nlast_neurons, int ncurrent_neurons);
void inicilization_layer_for_tests(Network* net, char* file_name);
void forward(Layer* layer, float* input, float* output);
void learning(Data data, Network* net, char* file_name);
void backward(Layer* layer, float* neuro_val, float* output_grad, float* input_grad, float speed);
void test(Data data, Network net);
#endif
