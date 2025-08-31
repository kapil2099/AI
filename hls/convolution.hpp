#ifndef CONVOLUTION_HPP
#define CONVOLUTION_HPP

// Define constants for the image and kernel dimensions for HLS
// These must match the software reference for verification.
constexpr int IMG_HEIGHT = 10;
constexpr int IMG_WIDTH = 10;
constexpr int KERNEL_SIZE = 3;

// Define a simple integer type for our data
using data_t = int;

/**
 * @brief Top-level HLS function for a 3x3 convolution.
 *
 * This function is designed to be synthesized into a hardware block by Vitis HLS.
 * It takes an input image and a kernel and produces an output image.
 *
 * @param input_image The input image data.
 * @param kernel The 3x3 convolution kernel.
 * @param output_image The computed output image.
 */
void hls_convolution(
    const data_t input_image[IMG_HEIGHT * IMG_WIDTH],
    const data_t kernel[KERNEL_SIZE * KERNEL_SIZE],
    data_t output_image[(IMG_HEIGHT - KERNEL_SIZE + 1) * (IMG_WIDTH - KERNEL_SIZE + 1)]
);

#endif // CONVOLUTION_HPP
