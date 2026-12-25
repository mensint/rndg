#include "plt.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void plt_hist(float* data, size_t len, size_t rows, size_t cols) {
    float x_min = INFINITY, x_max = -INFINITY;

    for (size_t i = 1; i < len; ++i) {
	float val = data[i];    

	if (val < x_min) {
	    x_min = val;
	}

	if (val > x_max) {
	    x_max = val;
	}
    }
    // printf("x range: [%.2f %.2f]\n", x_min, x_max);

    size_t buckets[cols] = {};
    size_t buckets_max = 0;

    float x_range_inv = 1.0f / (x_max - x_min);

    for (size_t i = 0; i < len; ++i) {
	size_t bucket_ix = (data[i] - x_min) * x_range_inv * cols;
	bucket_ix = bucket_ix > cols - 1 ? cols - 1 : bucket_ix;

	buckets[bucket_ix]++;

	if (buckets[bucket_ix] > buckets_max) {
	    buckets_max = buckets[bucket_ix];
	}
    }

    /*
    // debug
    for (size_t i = 0; i < COLS; ++i) {
	printf("%zu ", buckets[i]);
    }
    printf("\n");
    printf("bucket max: %zu\n", buckets_max);
    */

    // clang-format off 
    char* blocks[] = {
	" ",
	"\u2581",
	"\u2582",
	"\u2583",
	"\u2584",
	"\u2585",
	"\u2586",
	"\u2587",
	"\u2588",
    };
    // clang-format on 
    size_t block_counts = sizeof(blocks) / sizeof(*blocks) -1;

    // scale 
    for (size_t i = 0; i < cols; ++i) {
	buckets[i] = (buckets[i] * rows * block_counts) / buckets_max;
	// printf("%zu ", buckets[i]);
    }
    // printf("\n");

    for (size_t i = 0; i < rows; ++i) {
	size_t height = (rows - 1 - i) * block_counts;

	for (size_t j = 0; j < cols; ++j) {
	    int block_ix = buckets[j] - height;
	    block_ix = block_ix < 0 ? 0 : block_ix;
	    block_ix = block_ix > (int)block_counts ? (int)block_counts : block_ix;

	    printf("%s", blocks[block_ix]);
	}
	printf("\n");
    }
}

