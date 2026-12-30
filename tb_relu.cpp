#include "Vrelu.h"
#include <cstdint>
#include <cstdio>

int main() {
    Vrelu dut;
    int errors = 0;
    const int32_t tests[] = {0, 1, -1, 5, -5, 1000, -1000, INT32_MAX, INT32_MIN};

    for (int32_t x : tests) {
        dut.in = x;
        dut.eval();  // no clock: just let the logic settle

        int32_t expected = x > 0 ? x : 0;
        int32_t got = static_cast<int32_t>(dut.out);
        printf("in=%d out=%d %s\n", x, got, got == expected ? "ok" : "WRONG");
        if (got != expected) errors++;
    }

    dut.final();
    printf("%s: %d errors\n", errors ? "FAIL" : "PASS", errors);
    return errors ? 1 : 0;
}
