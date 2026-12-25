# rndg

<img width="1920" height="938" alt="image" src="https://github.com/user-attachments/assets/47749d53-2093-4ab0-8ac2-8fad4f45957b" />

a small c99 pseudo-random number library built on [pcg32](https://pcg-random.org/), with a gaussian generator based on the [irwin–hall (central limit) approximation](https://en.wikipedia.org/wiki/Irwin%E2%80%93Hall_distribution), plus two demo programs: a histogram/statistics check and a random-pixel image generator.

- pcg32 (xsh-rr variant) as the core uniform generator, with per-instance state `pcg32_random_t` and a global default instance `pcg32_global`.
- uniform floats in `[0, 1)` via `rndg_f()`.
- approximate standard normal deviates via `rndg_norm_n(n)`, using the sum of `n` uniforms, centered and scaled to unit variance.
- a fixed 12-term variant, `rndg_norm()`, that needs no scaling.

### demos

- `dist_demo` generates 2^20 samples with `rndg_norm_n(16)`, prints the sample mean, variance, and standard deviation (expected values ≈ 0, ≈ 1, ≈ 1), then draws a 16-bin histogram 72 characters wide.
- `rndg_image` writes `image.ppm` (960x540, P6 binary). it places 2^24 random colored pixels using the libc `rand()`, not `rndg`.

## building

each `.c` file that contains a `main()` is a standalone program. do not link `main.c` and `rndg_image.c` together.

| command | action |
|---|---|
| `make` or `make all` | builds `bin/main` and `bin/rndg`. |
| `make run` | builds and runs `bin/main` (distribution demo). |
| `make open` | runs `bin/rndg` to create `image.ppm`, then opens it. |
| `make hot` | rebuilds and runs `bin/main` whenever a file in `src/` changes. |
| `make clean` | removes `bin/` and `obj/`. |

The compiler flags are `-Wall -Wextra -O3`. edit `CFLAGS` in the makefile to change them.

### implementation notes

- the state update is the standard pcg lcg step `state = state · 6364136223846793005 + (inc | 1)`. the output function is xsh-rr: xorshift, then a data-dependent right rotation.
- `rndg_f()` multiplies the 32-bit output by `1 / 2^32`. because `uint32_t` is converted to `float` before the multiply, the result has 24-bit mantissa precision (granularity 2^-24).
- `main.c` keeps a 4 MiB array on the stack. this is fine on linux and macos default stacks but can overflow on platforms with a 1 MiB default (e.g. Windows). Move `buffer` to static storage or the heap if needed.

## usage

### seeding

```c
#include "rndg/rndg.h"

rndg_seed(seed, seq);   // seeds the global generator pcg32_global
```

`seed` sets the starting state and `seq` selects the stream (it is forced odd internally through `inc`), so different `seq` values give independent sequences from the same seed.

### api

| function | returns | description |
|---|---|---|
| `void rndg_seed(uint64_t seed, uint64_t seq)` | - | seeds the global pcg32 instance. |
| `uint32_t rndg_u(void)` | `uint32_t` | next raw 32-bit pcg32 output. |
| `float rndg_f(void)` | `float` in `[0, 1]` | uniform float from the global generator (see known issues). |
| `float rndg_norm(void)` | `float` | approximate n(0, 1) from 12 uniforms. range is about `[-6, 6]`. |
| `float rndg_norm_n(size_t n)` | `float` | approximate n(0, 1) from `n` uniforms. |
| `uint32_t pcg32_random_r(pcg32_random_t*)` | `uint32_t` | advances a specific pcg32 state. |
| `void pcg32_srandom_r(pcg32_random_t*, uint64_t initstate, uint64_t initseq)` | - | seeds a specific pcg32 instance. |

### normal approximation

`rndg_norm_n(n)` sums `n` uniform samples and standardizes the result:

<img width="260" alt="image" src="https://github.com/user-attachments/assets/2abaea92-29ef-4f00-952c-ed47ab229ca9" />


since `e[s] = n/2` and `var[s] = n/12`, `z` has mean 0 and variance 1. the result converges to N(0, 1) as `n` grows, but the tails are truncated at `±sqrt(3n)`. Larger `n` costs more time per sample. Values around 12 to 16 are usually enough for statistical work where the tails are unimportant.

<img width="450" alt="image" src="https://github.com/user-attachments/assets/68f2e0f6-c5d5-478a-8d90-fdc180c9ea1f" />


### example

```c
#include <stdio.h>
#include "rndg/rndg.h"

int main(void) {
    rndg_seed(42, 1);
    for (int i = 0; i < 5; ++i)
        printf("%+.4f\n", rndg_norm_n(16));
    return 0;
}
```

## known issues

- `rndg.h` defines `pcg32_random_r` and `rndg_u` as plain `inline` functions. under c99 inline semantics, a translation unit that only sees the inline definition may not emit an external symbol, which can cause link errors (for example, undefined reference to `pcg32_random_r` in `rndg/rndg.c` at `-O0`). Use `static inline` in the header to make this portable.
- the conversion of `UINT32_MAX` to `float` rounds up to 2^32, so the largest output maps to exactly 1.0. the documented range should be treated as `[0, 1]`, or the conversion should be done in `double` or with a 24-bit mask.
- `pixel_val` ranges over `[-0.1, 1.1)`, and negative values are converted to `uint32_t` before clamping, which is undefined behaviour. clamp to `[0, 1]` before the conversion. the code also copies only the low 3 bytes of a little-endian `uint32_t`, which is endianness-dependent.
- `rndg_norm_n` uses `sqrt`; make sure `<math.h>` is included and `-lm` is linked (it is in `rndg/rndg.c`).
