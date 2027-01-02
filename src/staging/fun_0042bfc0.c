#include "hexplore_types.h"

/*
 * Pentium FDIV bug check: computes x - (x / y) * y for x = 4195835.0 and
 * y = 3145727.0, returning 1 if the residual exceeds 1.0.
 *
 * Volatile is required here so MSVC 4.1 performs the runtime FPU division
 * rather than constant-folding the expression to 0.0.
 */

// @hexplore 0x0042bfc0
// src: CRT_LIB testfdiv.obj::__ms_p5_test_fdiv
s32 crt_ms_p5_test_fdiv(void)
{
    // RULE-EXCEPTION: Q7, FDIV bug test requires volatile to prevent constant folding
    volatile f64 operands[2];
    // RULE-EXCEPTION: Q7, FDIV bug test requires volatile to prevent constant folding
    volatile f64 residual;

    operands[1] = 3145727.0;
    operands[0] = 4195835.0;
    residual = operands[0] - (operands[0] / operands[1]) * operands[1];
    return (residual > 1.0) ? 1 : 0;
}
