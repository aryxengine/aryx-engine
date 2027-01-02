#include "aryx/core/memory.h"

#include "aryx/core/logger.h"

#include "internal/platform/platform.h"
#include <stdio.h>

static struct state {
  u64 total_allocated;
  u64 tagged_allocated[MEMORY_TAG_COUNT];
  aryx_logger *logger;
} internal_state;

enum {
  MEMORY_HEADER_SIZE,
  MEMORY_HEADER_TAG,
  MEMORY_HEADER_FIELDS_LENGTH,
};

#define HEADER_SIZE sizeof(u64) * MEMORY_HEADER_FIELDS_LENGTH

static void format_memory(u64 bytes, char *buffer, u64 capacity);

static const char *tag_name[] = {
    "UNKNOWN:",
    "LOGGER.:",
    "STRING.:",
    "DARRAY.:",
};

boolean memory_startup() {
  azero(&internal_state, sizeof(struct state));

  internal_state.logger = aryx_logger_create(NULL, "memory");
  if (!internal_state.logger)
    return FALSE;

  return TRUE;
}

boolean memory_shutdown() {
  aryx_logger_destroy(internal_state.logger);

  azero(&internal_state, sizeof(struct state));
  return TRUE;
}

void *aset(void *block, u8 value, u64 size) { return platform_mem_set(block, value, size); }

void *azero(void *block, u64 size) { return platform_mem_zero(block, size); }

void *acopy(void *restrict dest, const void *restrict src, u64 size) { return platform_mem_copy(dest, src, size); }

void *amove(void *dest, const void *src, u64 size) { return platform_mem_move(dest, src, size); }

boolean acompare(const void *a, const void *b, u64 size) { return platform_mem_compare(a, b, size); }

void *aalloc(u64 size, memory_tag tag) {
  if (tag == MEMORY_TAG_UNKNOWN) {
    AWARN_TO(internal_state.logger, "Não aconselhado usar MEMORY_TAG_UNKNOWN para identificação");
  }

  u64 *header = platform_mem_alloc(HEADER_SIZE + size);
  if (!header) {
    AERROR_TO(internal_state.logger, "Erro ao alocar memória");
    return NULL;
  }

  header[MEMORY_HEADER_SIZE] = size;
  header[MEMORY_HEADER_TAG] = tag;

  void *data = (void *)(header + MEMORY_HEADER_FIELDS_LENGTH);
  azero(data, size);

  internal_state.total_allocated += size;
  internal_state.tagged_allocated[tag] += size;

  return data;
}

void afree(void *block) {
  if (!block)
    return;

  u64 *header = ((u64 *)block) - MEMORY_HEADER_FIELDS_LENGTH;
  u64 size = header[MEMORY_HEADER_SIZE];
  memory_tag tag = (memory_tag)header[MEMORY_HEADER_TAG];

  internal_state.total_allocated -= size;
  internal_state.tagged_allocated[tag] -= size;

  azero(header, size + HEADER_SIZE);
  platform_mem_free(header);
}

void *arealloc(void *block, u64 size) {
  if (!block)
    return NULL;

  u64 *header = ((u64 *)block) - MEMORY_HEADER_FIELDS_LENGTH;
  u64 old_size = header[MEMORY_HEADER_SIZE];
  u64 tag = header[MEMORY_HEADER_TAG];

  u64 *new_header = platform_mem_alloc(HEADER_SIZE + size);
  if (!new_header) {
    AERROR_TO(internal_state.logger, "Erro ao alocar memória");
    return block;
  }

  new_header[MEMORY_HEADER_SIZE] = size;
  new_header[MEMORY_HEADER_TAG] = tag;

  void *new_block = (void *)(new_header + MEMORY_HEADER_FIELDS_LENGTH);

  acopy(new_block, block, old_size > size ? size : old_size);

  afree(block);

  internal_state.total_allocated += size;
  internal_state.tagged_allocated[tag] += size;

  return new_block;
}

void aretag(void *block, memory_tag tag) {
  if (!block)
    return;

  if (tag == MEMORY_TAG_UNKNOWN) {
    AWARN_TO(internal_state.logger, "Não aconselhado usar MEMORY_TAG_UNKNOWN para identificação");
  }

  u64 *header = ((u64 *)block) - MEMORY_HEADER_FIELDS_LENGTH;
  u64 old_tag = header[MEMORY_HEADER_TAG];
  u64 size = header[MEMORY_HEADER_SIZE];

  internal_state.tagged_allocated[old_tag] -= size;
  internal_state.tagged_allocated[tag] += size;

  header[MEMORY_HEADER_TAG] = tag;
}

void amemdebug() {
  char output_buffer[64000] = {'\0'};
  u64 offset = 0;

  char amount[32];

  offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "Memory Debug:\n");

  format_memory(internal_state.total_allocated, amount, sizeof(amount));

  offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "  Total Allocated: %s\n", amount);

  offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "  Tagged Allocated: \n");

  for (u64 i = 0; i < MEMORY_TAG_COUNT; i++) {
    format_memory(internal_state.tagged_allocated[i], amount, sizeof(amount));

    offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "    %s %s\n", tag_name[i], amount);
  }

  ATRACE_TO(internal_state.logger, "%s", output_buffer);
}

// INTERNAL FUNCTIONS
static void format_memory(u64 bytes, char *buffer, u64 capacity) {
  azero(buffer, capacity);

  static const char *units[] = {"B", "KiB", "MiB", "GiB", "TiB"};

  double value = (double)bytes;
  u32 unit = 0;

  while (value >= 1024.0 && unit < 4) {
    value /= 1024.0;
    unit++;
  }

  snprintf(buffer, capacity, "%.2f %s", value, units[unit]);
}
