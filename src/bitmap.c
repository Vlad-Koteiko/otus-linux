#include "bitmap.h"

static unsigned long *bitmap;

int bitmap_init(void) {

  bitmap = kzalloc(BITMAP_SIZE, GFP_KERNEL);
  if (!bitmap) {
    return ALLOC_NOMEM;
  }

  return ALLOC_OK;
};

int bitmap_free_alloc(void) {
  kfree(bitmap);
  return 0;
};

void bit_set_range(size_t start, size_t count) {
  size_t i;
  for (i = 0; i < count; i++)
    bit_set(start + i);
}

void bit_set(size_t index) { bitmap[index / 8] |= (1 << (index % 8)); }

void bit_clear(size_t index) { bitmap[index / 8] &= ~(1 << (index % 8)); }

int bit_test(size_t index) { return bitmap[index / 8] & (1 << (index % 8)); }

size_t bit_find_free(size_t total, size_t needed) {
  size_t i, count = 0, start = 0;

  for (i = 0; i < total; i++) {
    if (!bit_test(i)) {
      if (count == 0)
        start = i;
      count++;
      if (count == needed)
        return start;
    } else {
      count = 0;
    }
  }
  return -1;
}

size_t bit_count_free(size_t total) {
  size_t i, count = 0;
  for (i = 0; i < total; i++)
    if (!bit_test(i))
      count++;
  return count;
}
