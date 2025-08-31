#include "sw_ref.hpp"
#include <iostream>
#include <iomanip>

/**
 * @brief Prints a 2D matrix to the console.
 */
void print_matrix(const std::vector<data_t>& matrix, int height, int width, const std::string& label) {
    std::cout << "--- " << label << " ---" << std::endl;
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            std::cout << std::setw(4) << matrix[i * width + j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief Performs a standard 2D convolution in software.
 */
void software_convolution(const std::vector<data_t>& input, const std::vector<data_t>& kernel, std::vector<data_t>& output) {
    int output_height = IMG_HEIGHT - KERNEL_SIZE + 1;
    int output_width = IMG_WIDTH - KERNEL_SIZE + 1;

    for (int oh = 0; oh < output_height; ++oh) {
        for (int ow = 0; ow < output_width; ++ow) {
            data_t sum = 0;
            for (int kh = 0; kh < KERNEL_SIZE; ++kh) {
                for (int kw = 0; kw < KERNEL_SIZE; ++kw) {
                    int ih = oh + kh;
                    int iw = ow + kw;
                    sum += input[ih * IMG_WIDTH + iw] * kernel[kh * KERNEL_SIZE + kw];
                }
            }
            output[oh * output_width + ow] = sum;
        }
    }
}

// The main function remains here to allow this file to be run as a standalone example.
int main() {
    std::vector<data_t> input_image(IMG_HEIGHT * IMG_WIDTH);
    std::vector<data_t> kernel(KERNEL_SIZE * KERNEL_SIZE);

    for (int i = 0; i < IMG_HEIGHT; ++i) {
        for (int j = 0; j < IMG_WIDTH; ++j) {
            input_image[i * IMG_WIDTH + j] = i + j;
        }
    }

    kernel = {
        0, -1,  0,
       -1,  5, -1,
        0, -1,  0
    };

    int output_height = IMG_HEIGHT - KERNEL_SIZE + 1;
    int output_width = IMG_WIDTH - KERNEL_SIZE + 1;
    std::vector<data_t> output_image(output_height * output_width);

    software_convolution(input_image, kernel, output_image);

    print_matrix(input_image, IMG_HEIGHT, IMG_WIDTH, "Input Image");
    print_matrix(kernel, KERNEL_SIZE, KERNEL_SIZE, "Kernel");
    print_matrix(output_image, output_height, output_width, "Output Image (Golden Reference)");

    return 0;
}
