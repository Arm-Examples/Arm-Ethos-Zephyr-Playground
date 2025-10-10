#include "animal_classification.hpp"
#include "input_data.h"
#include <zephyr/kernel.h>
#include "dog_cat_indices.h"
#include <math.h>

#ifdef CONFIG_ETHOS_U
#include "vela_model_data.h"
#define TENSOR_ARENA_SIZE 1024 * 512 * 3
#else
#include "model_data.h"
#define TENSOR_ARENA_SIZE 1024 * 512 * 4
#endif

namespace ml::animal_classification {

constexpr int kTensorArenaSize = TENSOR_ARENA_SIZE;
alignas(16) static uint8_t tensor_arena[kTensorArenaSize];

const char* kCategoryLabels[2] = {
    "cat",
    "dog"
  };

#ifdef CONFIG_ETHOS_U
static tflite::MicroMutableOpResolver<1> resolver;
#else
static tflite::MicroMutableOpResolver<10> resolver;
#endif

tflite::MicroInterpreter* setup_interpreter() {
    const tflite::Model* model =
#ifdef CONFIG_ETHOS_U
        tflite::GetModel(mobilenet_v2_1_0_224_INT8_vela_tflite);
#else
        tflite::GetModel(mobilenet_v2_1_0_224_INT8_tflite);
#endif

#ifdef CONFIG_ETHOS_U
    resolver.AddEthosU();
#else
    resolver.AddConv2D();
    resolver.AddDepthwiseConv2D();
    resolver.AddFullyConnected();
    resolver.AddSoftmax();
    resolver.AddPad();
    resolver.AddMean();
    resolver.AddAdd();
    resolver.AddAveragePool2D();
    resolver.AddReshape();
#endif

    static tflite::MicroInterpreter interpreter(model, resolver, tensor_arena, kTensorArenaSize, nullptr);
    return &interpreter;
}

bool allocate_tensors(tflite::MicroInterpreter* interpreter) {
    if (!interpreter) return false;
    return interpreter->AllocateTensors() == kTfLiteOk;
}

bool get_input(int input_class, TfLiteTensor* input) {
    int total_elements = 0;
    const int8_t* input_data = get_input_data(input_class, &total_elements);

    if (!input_data || total_elements == 0 || !input) {
        printk("Invalid input data.\n");
        return false;
    }

#ifdef CONFIG_ETHOS_U
    for (int i = 0; i < total_elements; ++i) {
        input->data.uint8[i] = static_cast<uint8_t>(input_data[i] + 128);
    }
#else
    memcpy(input->data.int8, input_data, total_elements);
#endif
    return true;
}

void print_output(const TfLiteTensor* output) {
    if (output->type != kTfLiteInt8) {
        printk("Unsupported output type: %d\n", output->type);
        return;
    }

    const int8_t* raw = output->data.int8;
    int n_dims = output->dims->size;
    int n_classes = output->dims->data[n_dims - 1];

    // Calculate confidence scores for dog and cat classes
    uint32_t sum_dog = 0, sum_cat = 0, sum_all = 0;
    
    for (int i = 0; i < n_classes; ++i) {
        sum_all += (uint8_t)(raw[i] + 128);
    }
    for (int i = 0; i < NUM_DOG_IDX; ++i) {
        int idx = kDogIdx[i];
        if (idx < n_classes) sum_dog += (uint8_t)(raw[idx] + 128);
    }
    for (int i = 0; i < NUM_CAT_IDX; ++i) {
        int idx = kCatIdx[i];
        if (idx < n_classes) sum_cat += (uint8_t)(raw[idx] + 128);
    }

    // Convert to percentages
    int dog_pct = (sum_all > 0) ? (int)((sum_dog * 100) / sum_all) : 0;
    int cat_pct = (sum_all > 0) ? (int)((sum_cat * 100) / sum_all) : 0;
    int other_pct = 100 - dog_pct - cat_pct;
    
    // Determine final prediction
    const char* prediction = "Other";
    if (sum_dog + sum_cat > sum_all / 10) {  // At least 10% confidence
        prediction = (sum_dog > sum_cat) ? "Dog" : "Cat";
    }
    
    printk("Animal Classification Result:\n");
    printk("  Dog: %d%%, Cat: %d%%, Other: %d%%\n", dog_pct, cat_pct, other_pct);
    printk("  Prediction: %s\n", prediction);
}

} // namespace ml::animal_classification