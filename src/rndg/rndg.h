#ifndef _RNDG_H
#define _RNDG_H

#include <stdlib.h>
#include <stdint.h>

typedef struct { 
    uint64_t state;
    uint64_t inc;
} pcg32_random_t;


inline uint32_t pcg32_random_r(pcg32_random_t* rng) {
    uint64_t oldstate = rng -> state;
    rng -> state = oldstate * 6364136223846793005ULL + (rng -> inc|1);
    
    uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
    uint32_t rot = oldstate >> 59u;

    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}


void rndg_seed(uint64_t seed, uint64_t seq);

extern pcg32_random_t pcg32_global;
inline uint32_t rndg_u(void) { return pcg32_random_r(&pcg32_global); };

float rndg_f(void);

float rndg_norm(void);

float rndg_norm_n(size_t rounds);

#endif

