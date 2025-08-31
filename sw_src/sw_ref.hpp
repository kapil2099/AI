#ifndef SW_REF_HPP
#define SW_REF_HPP

#include <vector>
#include <string>

// Define constants for the image and kernel dimensions
constexpr int IMG_HEIGHT = 10;
constexpr int IMG_WIDTH = 10;
constexpr int KERNEL_SIZE = 3;

// Define a simple integer type for our data
using data_t = int;

/**
 * @brief Prints a 2D matrix to the console.
 * @param matrix The matrix to print.
 * @param height The height of the matrix.
 * @param width The width of the matrix.
 * @param label A descriptive label for the matrix.
 */
void print_matrix(const std::vector<data_t>& matrix, int height, int width, const std::string& label);

/**
 * @brief Performs a standard 2D convolution in software.
 *
 * This function serves as the "golden" reference for our hardware accelerator.
 *
 * @param input The input matrix.
 * @param kernel The convolution kernel.
 * @param output The resulting output matrix.
 */
void software_convolution(const std::vector<data_t>& input, const std::vector<data_t>& kernel, std::vector<data_t>& output);

#endif // SW_REF_HPP
