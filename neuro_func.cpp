#include "neuro_func.h"
#include "idx_read.h"
#include <stdlib.h>

void inicilization_layer_for_train(Layer* layer, int nlast_neurons, int ncurrent_neurons)
{
    layer->input_size  = nlast_neurons;
    layer->output_size = ncurrent_neurons;
    layer->bias   = (float*) calloc(ncurrent_neurons, sizeof(float));
    layer->weight = (float*) calloc(nlast_neurons * ncurrent_neurons, sizeof(float));

    float scale = sqrt(2.0f /nlast_neurons);
    for (int i = 0; i < nlast_neurons * ncurrent_neurons; i++)
    {
        layer->weight[i] = (((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f) * scale;
        //printf("%f  ", layer->weight[i]);
    }
}

void inicilization_layer_for_tests(Network* net, char* file_name)
{
    FILE* file = fopen(file_name, "rb");
    if (!file) fprintf(stderr, "file is not open\n");
    net->l1.input_size  = INPUT_SIZE;
    net->l1.output_size  = HIDDEN_SIZE;

    net->l2.input_size  = HIDDEN_SIZE;
    net->l2.output_size  = OUTPUT_SIZE;

    net->l1.bias   = (float*) calloc(HIDDEN_SIZE, sizeof(float));
    net->l1.weight = (float*) calloc(HIDDEN_SIZE*INPUT_SIZE, sizeof(float));

    net->l2.bias   = (float*) calloc(OUTPUT_SIZE, sizeof(float));
    net->l2.weight = (float*) calloc(HIDDEN_SIZE*OUTPUT_SIZE, sizeof(float));

    fread(net->l1.weight, sizeof(float), net->l1.output_size* net->l1.input_size, file);
    fread(net->l2.weight, sizeof(float), net->l2.output_size* net->l2.input_size, file);
    fread(net->l1.bias, sizeof(float), net->l1.output_size, file);
    fread(net->l2.bias, sizeof(float), net->l2.output_size, file);
    fclose(file);

    for (int i = 0; i < net->l1.output_size; i++)
    {
        printf("output %d %f\n", i, net->l1.weight[i]);
    }
}

void forward(Layer* layer, float* input, float* output)
{
    for (int i = 0; i < layer->output_size; i++)
    {
        output[i] = layer->bias[i];
    }

    for(int i = 0; i < layer->input_size; i++)
    {
        for( int j = 0; j < layer->output_size; j++)
        {
            output[j] += input[i] * layer->weight[i*layer->output_size + j];
        }
    }

    for (int i = 0; i < layer->output_size; i++)
    {
        output[i] = output[i] > 0 ? output[i] : 0;
        //printf("output %d %f\n", i, output[i]);
    }
}

void softmax(float* output, int n)
{
    float max = output[0];
    float sum = 0.0f;
    for (int i = 1; i < n; i++)
    {
        if (output[i] > max) max = output[i];
    }
    for (int i = 0; i < n; i++)
    {
        output[i] = expf(output[i] - max);
        sum += output[i];
    }

    for (int i = 0; i < n; i++)
        output[i] /= sum;

}
void backward(Layer* layer, float* neuro_val, float* output_grad, float* input_grad, float speed)
{
    for(int i = 0; i < layer->output_size; i++)
    {
        for(int j = 0; j < layer->input_size; j++)
        {   if (input_grad)
                input_grad[j] += output_grad[i] * layer->weight[j*layer->output_size + i];
            layer->weight[j*layer->output_size + i] -= speed*output_grad[i]*neuro_val[j];
        }

    layer->bias[i] -= speed*output_grad[i];
    }
}
void learning(Data data, Network* net, char* file_name)
{
    float  input_array[INPUT_SIZE]   = {0};
    float hidden_array[HIDDEN_SIZE]  = {0};
    float output_array[OUTPUT_SIZE]  = {0};
    float output_grad[OUTPUT_SIZE] = {0};
    float input_grad[HIDDEN_SIZE] = {0}; // F'(a) F = ReLU, a = w*x + b

    for(int i = 0; i < data.ntests * INPUT_SIZE * TRAINING_PART; i += INPUT_SIZE)
    {
        for(int k = 0; k < INPUT_SIZE; k++)
        {
            input_array[k] = data.pixels[i + k] / 255.0f;
        }
        forward(&(net->l1), input_array,  hidden_array);
        forward(&(net->l2), hidden_array, output_array);
        softmax(output_array, OUTPUT_SIZE);
        for(int j = 0; j < OUTPUT_SIZE; j++)
        {
            output_grad[j] = output_array[j] - (j == data.answer[i / INPUT_SIZE])* 1.0f;
        }
        //printf("%d \n", i / INPUT_SIZE);
        for (int k=0;k<HIDDEN_SIZE;k++) input_grad[k]=0.0f;
        backward(&(net->l2), hidden_array, output_grad, input_grad, LEARNING_RATE);
        for(int k = 0; k < HIDDEN_SIZE; k++)
        {
            input_grad[k] *= (hidden_array[k] > 0 ? 1 : 0);
        }
        backward(&(net->l1), input_array, input_grad, NULL, LEARNING_RATE);
        printf("\r%f%%", i / (data.ntests * INPUT_SIZE * TRAINING_PART) * 100);
        //for(int i = 0; i < OUTPUT_SIZE; i++) { printf("2 веса %d - %f", i, net->l2.weight[i]); }
        //printf("\n");
    }
    FILE * file = fopen(file_name, "wb");
    if (!file) fprintf(stderr, "file is not open\n");
    fwrite(net->l1.weight, sizeof(net->l1.weight[0]), net->l1.input_size * net->l1.output_size, file);
    fwrite(net->l2.weight, sizeof(net->l1.weight[0]), net->l2.input_size * net->l2.output_size, file);
    fwrite(net->l1.bias, sizeof(net->l1.bias[0]), net->l1.output_size, file);
    fwrite(net->l2.bias, sizeof(net->l2.bias[0]), net->l2.output_size, file);
    fclose(file);
}

void test(Data data, Network net)
{
    int true_ans  = 0;
    int false_ans = 0;
    float  input_array[INPUT_SIZE]   = {0};
    float hidden_array[HIDDEN_SIZE]  = {0};
    float output_array[OUTPUT_SIZE]  = {0};
    for(int i = data.ntests * INPUT_SIZE * TRAINING_PART; i < data.ntests * INPUT_SIZE; i += INPUT_SIZE)
    {
        for(int k = 0; k < INPUT_SIZE; k++)
        {
            input_array[k] = data.pixels[i + k] / 255.0f;
        }
        forward(&(net.l1), input_array,  hidden_array);
        forward(&(net.l2), hidden_array, output_array);
        softmax(output_array, OUTPUT_SIZE);

        int predict = 0;
        float max_val = output_array[0];
        for(int k = 1; k < OUTPUT_SIZE; k++)
        {   //printf("%d %f\n",k,  output_array[k]);
            if (output_array[k] > max_val)
            {
                max_val = output_array[k];
                predict = k;
            }
        }
        printf("predict: %d | answer: %d |", predict, data.answer[i / INPUT_SIZE]);
        if (predict == data.answer[i / INPUT_SIZE])
        {
            true_ans++;
            printf("TRUE\n");
        } else
        {
            false_ans++;
            printf("FALSE\n");
        }
    }
    printf("TRUE: %d | FALSE: %d, accuracy: %f%%\n", true_ans, false_ans, 100*((float) true_ans / ((float) false_ans + true_ans)));
}

