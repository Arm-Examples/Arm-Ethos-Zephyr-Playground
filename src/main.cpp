#include <zephyr/kernel.h>
#include "animal_classification.hpp"

#define CAT 0
#define DOG 1
#define PUG 2
#define OTTER 3

int main(void) {
    printk("Starting Dog vs Cat classification example...\n");

#ifdef CONFIG_ETHOS_U
    printk("Using Vela-compiled model with Ethos-U support.\n");
#else
    printk("Using regular TFLite (non-vela compiled) model.\n");
#endif

    tflite::MicroInterpreter* interpreter = ml::animal_classification::setup_interpreter();
    if (!ml::animal_classification::allocate_tensors(interpreter)) {
        printk("Failed to allocate tensors!\n");
        return -1;
    }

    printk("Tensor arena used: %d bytes\n", interpreter->arena_used_bytes());

    TfLiteTensor* input = interpreter->input(0);
    TfLiteTensor* output = interpreter->output(0);

    if (!ml::animal_classification::get_input(DOG, input)) {
        printk("Failed to prepare input.\n");
        return -1;
    }


    if (interpreter->Invoke() != kTfLiteOk) {
        printk("Failed to invoke the interpreter!\n");
        return -1;
    }

    printk("Interpreter invoked successfully!\n");

    ml::animal_classification::print_output(output);

    return 0;
}