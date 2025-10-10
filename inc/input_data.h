#pragma once

#include <stdint.h>

/**
 * @brief Retrieve an input data array based on a class index.
 *
 * @param input_class A numeric identifier for the input data (e.g., 0 for first class, 1 for second).
 * @param size        Pointer to an integer to receive the number of elements in the array.
 * @return const float* Pointer to the corresponding input data array, or NULL if not found.
 */
const int8_t* get_input_data(uint8_t class_label ,int* size);