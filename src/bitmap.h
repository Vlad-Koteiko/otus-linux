
#include "setting.h"
#include <linux/bitmap.h>
#include <linux/bitops.h>
#include <linux/kernel.h>
#include <linux/slab.h>

int bitmap_init(void);
int bitmap_free_alloc(void);

void bit_set(size_t index);

void bit_clear(size_t index);

int bit_test(size_t index);

void bit_set_range(size_t start, size_t count);

size_t bit_find_free(size_t total_blocks, size_t blocks_needed);

size_t bit_count_free(size_t total_blocks);
