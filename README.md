# Signed 8-bit MAC unit

A multiply-accumulate unit, the building block of a small int8 neural network
accelerator. Each clock cycle it multiplies two signed 8-bit numbers and adds
the result to a 32-bit running total.

## Setup (Ubuntu or WSL)

    sudo apt update
    sudo apt install -y build-essential verilator gtkwave

## Run

    make test    # build and run the testbench
    make wave    # run it, then open the waveform
    make clean   # delete generated files

## Files

- `mac.sv`: the hardware
- `tb_mac.cpp`: the testbench, which checks the hardware against a C++ model
- `Makefile`: build commands
