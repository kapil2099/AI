#include <iostream>
#include <vector>
#include <cmath>

// Include the header for the HLS hardware function
#include "convolution.hpp"

// Include the header for the golden software reference function
// Note the path to the sw_src directory
#include "../sw_src/sw_ref.hpp"

/**
 * @brief Testbench for the HLS convolution accelerator.
 *
 * This program verifies the correctness of the HLS implementation by comparing
 * its output against a trusted software implementation (the "golden model").
 *
 * It follows these steps:
 * 1. Initializes identical input data and kernel for both functions.
 * 2. Runs the hardware function (`hls_convolution`) to get the hardware result.
 * 3. Runs the software function (`software_convolution`) to get the golden result.
 * 4. Compares the two output buffers element by element.
 * 5. Returns 0 if they match (PASS) and 1 if they do not (FAIL).
 *
 * This is the standard methodology for verifying hardware designs in HLS.
 */
int main() {
    // --- 1. Initialize Test Data ---
    // Use std::vector for easy memory management in the testbench.
    std::vector<data_t> input_image(IMG_HEIGHT * IMG_WIDTH);
    std::vector<data_t> kernel(KERNEL_SIZE * KERNEL_SIZE);

    // Create simple gradient image and kernel
    for (int i = 0; i < IMG_HEIGHT; ++i) {
        for (int j = 0; j < IMG_WIDTH; ++j) {
            input_image[i * IMG_WIDTH + j] = i + j;
        }
    }
    kernel = { 0, -1,  0, -1,  5, -1, 0, -1,  0 };

    // Allocate memory for both hardware and software outputs
    int output_height = IMG_HEIGHT - KERNEL_SIZE + 1;
    int output_width = IMG_WIDTH - KERNEL_SIZE + 1;
    std::vector<data_t> hw_output_image(output_height * output_width);
    std::vector<data_t> sw_output_image(output_height * output_width);

    std::cout << "--- HLS Testbench Initialized ---" << std::endl;
    std::cout << "Running simulation with " << IMG_HEIGHT << "x" << IMG_WIDTH << " image." << std::endl;

    // --- 2. Run Hardware and Software Implementations ---
    hls_convolution(input_image.data(), kernel.data(), hw_output_image.data());
    software_convolution(input_image, kernel, sw_output_image);

    // --- 3. Compare Results ---
    int errors = 0;
    for (int i = 0; i < output_height * output_width; ++i) {
        if (hw_output_image[i] != sw_output_image[i]) {
            std::cerr << "Mismatch found at index " << i << "! "
                      << "HW: " << hw_output_image[i]
                      << ", SW: " << sw_output_image[i] << std::endl;
            errors++;
        }
    }

    // --- 4. Report Final Status ---
    if (errors == 0) {
        std::cout << "\n>>> TEST PASSED <<<" << std::endl;
        std::cout << "The HLS implementation is bit-accurate with the software reference." << std::endl;
        return 0; // Return 0 for success
    } else {
        std::cout << "\n>>> TEST FAILED <<<" << std::endl;
        std::cout << "Found " << errors << " mismatches." << std::endl;
        return 1; // Return 1 for failure
    }
}
