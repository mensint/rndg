#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include "rndg.h"

// *Really* minimal PCG32 code / (c) 2014 M.E. O'Neill / pcg-random.org
// Licensed under Apche License 2.0 (NO WARRANTY, etc. see website)
#define PCG32_INITIALIZER { 0x853c49e6748fea9bULL, 0xda3e39db94b95bdbULL }

pcg32_random_t pcg32_global = PCG32_INITIALIZER;

void pcg32_srandom_r(pcg32_random_t* rndg, uint64_t initstate, uint64_t initseq) {
    rndg -> state = 0U;
    rndg -> inc = (initseq << 1u) | 1u;
    pcg32_random_r(rndg);
    rndg -> state += initstate;
    pcg32_random_r(rndg);
}

void rndg_seed(uint64_t seed, uint64_t seq) {
    pcg32_srandom_r(&pcg32_global, seed, seq);
}

float rndg_f() {
    return pcg32_random_r(&pcg32_global) * (1.0f / (UINT32_MAX + 1.0f));
}

float rndg_norm(void) {
    float result = -6.0;

    for (size_t i = 0; i < 12; ++i) {
	result += rndg_f();
    }

    return result;
}

float rndg_norm_n(size_t rounds) {
    float result = -0.5f * rounds;

    for (size_t i = 0; i < rounds; ++i) {
	result += rndg_f();
    }

    return result * sqrt(12.0f / rounds);
}
