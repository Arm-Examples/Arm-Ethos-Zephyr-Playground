#pragma once

#include <tensorflow/lite/c/common.h>
#include <tensorflow/lite/micro/micro_interpreter.h>
#include <tensorflow/lite/micro/micro_mutable_op_resolver.h>


namespace ml::animal_classification {

tflite::MicroInterpreter* setup_interpreter();

bool allocate_tensors(tflite::MicroInterpreter* interpreter);

bool get_input(int input_class, TfLiteTensor* input);

void print_output(const TfLiteTensor* output);

}