# A Simple, Learnable Hardware Accelerator for Convolution

This project demonstrates the fundamental workflow for accelerating a software algorithm in hardware using a Xilinx Zynq device. It provides a minimal, correct, and verifiable example of a 3x3 convolution, which is the core operation in many image processing and AI applications.

This project was intentionally simplified to clearly illustrate the most important concepts without the overhead of a complex, full-scale application.

## Project Structure

The repository is organized into two main directories:

-   `sw_src/`: Contains the pure C++ software reference implementation.
-   `hls/`: Contains the High-Level Synthesis (HLS) source code for the hardware accelerator.

```
.
├── hls/
│   ├── convolution.cpp       # The HLS C++ code for the hardware accelerator
│   ├── convolution.hpp       # The header file for the accelerator
│   └── convolution_tb.cpp    # The testbench for verifying the accelerator
├── sw_src/
│   ├── sw_ref.cpp            # The "golden" software reference implementation
│   └── sw_ref.hpp            # The header for the software reference
├── reading_list.md           # A list of external resources used
└── README.md                 # This file
```

## How to Use This Project

### 1. The Software Reference

The `sw_src/sw_ref.cpp` file is a standard C++ program. You can compile and run it on any machine with a C++ compiler. It doesn't require any special libraries.

```bash
# Example compilation and execution
g++ sw_src/sw_ref.cpp -o sw_reference
./sw_reference
```

When you run it, it will print the initial input data, the kernel, and the final "golden" output matrix. This output is our trusted result.

### 2. The HLS Project (Verification)

The files in the `hls/` directory are intended for a **Vitis HLS project**. This is where you verify that your hardware design is correct.

1.  **Create a Vitis HLS Project:** In Vitis HLS, create a new project.
2.  **Add Source Files:**
    -   Add `hls/convolution.cpp` as a **Design File**.
    -   Add `hls/convolution_tb.cpp` as a **TestBench File**.
    -   Also add `sw_src/sw_ref.cpp` and `sw_src/sw_ref.hpp` to the testbench files, as the testbench depends on them.
3.  **Run C Simulation:** Run the "C Simulation". The tool will compile and run your testbench (`convolution_tb.cpp`). The testbench will execute both the hardware and software functions and compare their results. If they match, it will print a **`>>> TEST PASSED <<<`** message. This proves your HLS logic is correct.

## Next Steps: The Path to a Full System

These source files are the core of the project. Here is the roadmap to integrate this accelerator into a full Zynq system on your Zybo board:

1.  **Synthesize the HLS IP:** After the C Simulation passes in Vitis HLS, run **"C Synthesis"**. This will convert your C++ code into hardware description language (Verilog/VHDL). Then, run **"Export RTL"** to package the resulting hardware design as an IP block that Vivado can understand.

2.  **Create the Vivado Project:**
    -   Create a new Vivado project targeting your Zybo Z7-20 board.
    -   Add the HLS IP you just exported to the Vivado IP Catalog.
    -   Create a Block Design and add the **Zynq Processing System** and your **`hls_convolution`** IP.
    -   Use the Connection Automation tools to connect the AXI4-Lite control interface and the AXI Master data interfaces between the Zynq PS and your accelerator. (This is the step the `create_vivado_project.tcl` script from my previous attempt was automating).

3.  **Write the Final ARM Application:**
    -   The final C++ application that runs on the ARM processor will be a combination of the logic from `sw_ref.cpp` and `accelerated_app.cpp` (from my previous attempt).
    -   It will need to allocate contiguous memory buffers for the inputs and outputs.
    -   It will use memory-mapped I/O (or a library like XRT) to get access to the accelerator's control registers.
    -   It will write the physical addresses of the memory buffers to the accelerator, configure its parameters, and start it.

This simplified and correct foundation will allow you to explore these more advanced steps with a solid, verifiable starting point.
