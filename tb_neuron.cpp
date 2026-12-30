#include "Vneuron.h"
#include <cstdint>
#include <cstdio>
#include <random>

static Vneuron* dut;
static int runs = 0, errors = 0;

static void tick() {
    dut->clk = 0; dut->eval();
    dut->clk = 1; dut->eval();
}

static void check(int x0, int x1, int x2, int x3, bool print) {
    const int x[4] = {x0, x1, x2, x3};
    const int w[4] = {4, 5, -1, 10};  // must match weights.hex
    int expected = 2;                 // must match BIAS
    for (int i = 0; i < 4; i++) {
        dut->x[i] = static_cast<uint8_t>(x[i]);
        expected += w[i] * x[i];
    }
    if (expected < 0) expected = 0;   // ReLU

    dut->start = 1; tick();
    dut->start = 0;
    int cycles = 0;
    while (!dut->done && cycles < 20) { tick(); cycles++; }

    const int got = static_cast<int32_t>(dut->out);
    const bool ok = dut->done && cycles == 4 && got == expected;
    if (print || (!ok && errors < 10))
        printf("x={%d,%d,%d,%d} expected=%d got=%d cycles=%d %s\n",
               x0, x1, x2, x3, expected, got, cycles, ok ? "ok" : "WRONG");
    runs++;
    if (!ok) errors++;
    tick();  // DONE -> IDLE
}

int main() {
    dut = new Vneuron;
    dut->start = 0;
    dut->rst = 1; tick();
    dut->rst = 0;

    check(3, -2, 7, 1, true);
    check(-3, -2, 7, 1, true);
    check(0, 0, 0, 0, true);
    check(127, 127, -128, 127, true);

    std::mt19937 rng(1);
    std::uniform_int_distribution<int> byte(-128, 127);
    for (int i = 0; i < 10000; i++) {
        const int a = byte(rng), b = byte(rng), c = byte(rng), d = byte(rng);
        check(a, b, c, d, false);
    }

    dut->final();
    delete dut;
    printf("%s: %d runs, %d errors\n", errors ? "FAIL" : "PASS", runs, errors);
    return errors ? 1 : 0;
}
