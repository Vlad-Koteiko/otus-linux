
#include "bitmap.h"
#include <linux/slab.h>
#include <linux/types.h>

struct memory_allocator {
  void *memory_pool;
  size_t total_blocks;
  size_t block_size;
};

struct allocation_info {
  size_t start_block;
  size_t num_blocks;
};

struct stats_info {
  size_t total_blocks;
  size_t free_blocks;
  size_t allocated_blocks;
  size_t total_memory;
  size_t free_memory;
  size_t allocated_memory;
  size_t fragmentation_percent;
};

int allocator_init(void);
void allocator_cleanup(void);

void *allocator_alloc(size_t bytes);
int allocator_free(void *ptr);

struct stats_info allocator_get_stats(void);
