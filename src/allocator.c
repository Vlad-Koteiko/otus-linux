#include "allocator.h"
#include "bitmap.h"
#include <linux/slab.h>
#include <linux/string.h>

static struct memory_allocator allocator;

int allocator_init(void) {

  bitmap_init();

  allocator.memory_pool = kmalloc(TOTAL_MEMORY, GFP_KERNEL);
  if (!allocator.memory_pool)
    return ALLOC_NOMEM;

  allocator.total_blocks = TOTAL_BLOCKS;
  allocator.block_size = BLOCK_SIZE;

  return ALLOC_OK;
}

void allocator_cleanup(void) {
  bitmap_free_alloc();
  if (allocator.memory_pool)
    kfree(allocator.memory_pool);
}

void *allocator_alloc(size_t bytes) {
  size_t blocks_needed, start_block;

  if (bytes == 0)
    return NULL;

  blocks_needed = (bytes + BLOCK_SIZE - 1) / BLOCK_SIZE;

  start_block = bit_find_free(allocator.total_blocks, blocks_needed);

  if (start_block == (size_t)-1)
    return NULL;

  bit_set_range(start_block, blocks_needed);

  return allocator.memory_pool + start_block * BLOCK_SIZE;
}

int allocator_free(void *ptr) {
  size_t offset, start_block;

  if (!ptr)
    return ALLOC_INVALID;

  offset = ptr - allocator.memory_pool;

  if (offset >= TOTAL_MEMORY)
    return ALLOC_INVALID;

  start_block = offset / BLOCK_SIZE;

  if (!bit_test(start_block))
    return ALLOC_NOT_FOUND;

  bit_clear(start_block);

  return ALLOC_OK;
}

struct stats_info allocator_get_stats(void) {
  struct stats_info stats;
  size_t free_blocks = bit_count_free(allocator.total_blocks);

  stats.total_blocks = allocator.total_blocks;
  stats.free_blocks = free_blocks;
  stats.allocated_blocks = allocator.total_blocks - free_blocks;
  stats.total_memory = TOTAL_MEMORY;
  stats.free_memory = free_blocks * BLOCK_SIZE;
  stats.allocated_memory = stats.total_memory - stats.free_memory;
  stats.fragmentation_percent = 0;

  return stats;
}
