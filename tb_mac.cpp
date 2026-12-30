// Testbench: drives the MAC and compares it with a C++ model after every cycle.
#include "Vmac.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

#include <cstdint>
#include <cstdio>
#include <memory>
#include <random>

static std::unique_ptr<Vmac> dut;
static std::unique_ptr<VerilatedVcdC> trace;
static uint64_t sim_time = 0;
static int32_t expected = 0;  // what acc should be, according to C++
static long checks = 0;
static long errors = 0;

// Run one full clock cycle with these inputs, then check the output.
static void cycle(bool rst, bool en, bool clear, int a, int b) {
    // Set inputs while the clock is low, so they are stable at the rising edge.
    dut->clk = 0;
    dut->rst = rst;
    dut->en = en;
    dut->clear = clear;
    dut->a = static_cast<uint8_t>(a);
    dut->b = static_cast<uint8_t>(b);
    dut->eval();
    trace->dump(sim_time);
    sim_time += 5;

    dut->clk = 1;  // rising edge: the register updates here
    dut->eval();
    trace->dump(sim_time);
    sim_time += 5;

    // The reference model.
    if (rst) expected = 0;
    else if (en) expected = clear ? a * b : expected + a * b;

    const int32_t got = static_cast<int32_t>(dut->acc);
    checks++;
    if (got != expected) {
        if (errors < 10)
            printf("MISMATCH at t=%llu: a=%d b=%d expected=%d got=%d\n",
                   static_cast<unsigned long long>(sim_time), a, b, expected, got);
        errors++;
    }
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);
    dut = std::make_unique<Vmac>();
    trace = std::make_unique<VerilatedVcdC>();
    dut->trace(trace.get(), 99);
    trace->open("mac.vcd");

    cycle(true, false, false, 0, 0);

    // 1. By hand: (3*4) + (-2*5) + (7*-1) = -5
    cycle(false, true, true, 3, 4);
    cycle(false, true, false, -2, 5);
    cycle(false, true, false, 7, -1);
    printf("Small dot product: %d (should be -5)\n", static_cast<int32_t>(dut->acc));

    // 2. en low: the total must hold, whatever the other inputs do.
    cycle(false, false, false, 100, 100);
    cycle(false, false, true, 100, 100);

    // 3. Every possible pair of inputs, each as a new sum.
    for (int a = -128; a <= 127; a++)
        for (int b = -128; b <= 127; b++) cycle(false, true, true, a, b);

    // 4. Random control and data, with a fixed seed so failures repeat.
    std::mt19937 rng(1);
    std::uniform_int_distribution<int> byte(-128, 127), percent(0, 99);
    for (int i = 0; i < 100000; i++) {
        const bool rst = percent(rng) < 1;
        const bool en = percent(rng) < 80;
        const bool clear = percent(rng) < 5;
        const int a = byte(rng);
        const int b = byte(rng);
        cycle(rst, en, clear, a, b);
    }

    dut->final();
    trace->close();
    // Free these before main returns, while Verilator's own globals still exist.
    dut.reset();
    trace.reset();
    printf("%s: %ld checks, %ld errors\n", errors ? "FAIL" : "PASS", checks, errors);
    return errors ? 1 : 0;
}
