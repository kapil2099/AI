#include "convolution.hpp"

/**
 * @brief Top-level HLS function for a 3x3 convolution.
 *
 * This function is designed to be synthesized into a hardware block by Vitis HLS.
 * The logic is very similar to the software version, but we add HLS pragmas
 * to guide the synthesis tool in creating efficient hardware.
 *
 * @param input_image The input image data.
 * @param kernel The 3x3 convolution kernel.
 * @param output_image The computed output image.
 */
void hls_convolution(
    const data_t input_image[IMG_HEIGHT * IMG_WIDTH],
    const data_t kernel[KERNEL_SIZE * KERNEL_SIZE],
    data_t output_image[(IMG_HEIGHT - KERNEL_SIZE + 1) * (IMG_WIDTH - KERNEL_SIZE + 1)]
) {
    // Define the output dimensions
    constexpr int output_height = IMG_HEIGHT - KERNEL_SIZE + 1;
    constexpr int output_width = IMG_WIDTH - KERNEL_SIZE + 1;

    // It is good practice in HLS to buffer small arrays like the kernel
    // into local RAMs to ensure fast access.
    data_t kernel_buf[KERNEL_SIZE * KERNEL_SIZE];
    for(int i = 0; i < KERNEL_SIZE * KERNEL_SIZE; ++i) {
        kernel_buf[i] = kernel[i];
    }

    // Iterate over each pixel of the output image
    ROW_LOOP: for (int oh = 0; oh < output_height; ++oh) {
        COL_LOOP: for (int ow = 0; ow < output_width; ++ow) {

            // This pragma is the key to high performance. It tells HLS to
            // "pipeline" the operations within this loop, allowing them to
            // execute in an overlapping, assembly-line fashion. This means
            // the hardware can start working on the next output pixel before
            // it has finished the current one, dramatically increasing throughput.
            #pragma HLS PIPELINE

            data_t sum = 0;
            // Apply the 3x3 kernel
            KERNEL_LOOP_H: for (int kh = 0; kh < KERNEL_SIZE; ++kh) {
                KERNEL_LOOP_W: for (int kw = 0; kw < KERNEL_SIZE; ++kw) {
                    int ih = oh + kh;
                    int iw = ow + kw;
                    sum += input_image[ih * IMG_WIDTH + iw] * kernel_buf[kh * KERNEL_SIZE + kw];
                }
            }
            output_image[oh * output_width + ow] = sum;
        }
    }
}
