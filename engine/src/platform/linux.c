#include "internal/platform/platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *ansi_fg_color[] = {"39", "30", "31", "32", "33", "34", "35", "36", "37"};
static const char *ansi_bg_color[] = {"49", "40", "41", "42", "43", "44", "45", "46", "47"};

boolean platform_write(FILE *file, const char *buffer, u8 bg_color, u8 fg_color) {
  int fd = fileno(file);

  if (isatty(fd)) {
    fprintf(file, "\033[00;%s;%sm%s\033[0m", ansi_fg_color[fg_color], ansi_bg_color[bg_color], buffer);
  } else {
    fprintf(file, "%s", buffer);
  }

  return TRUE;
}

void *platform_mem_alloc(u64 bytes) {
  void *addr = malloc(bytes);

  if (!addr)
    return NULL;

  return addr;
}

void platform_mem_free(void *addr) {
  if (!addr)
    return;

  free(addr);
  addr = NULL;
}

void *platform_mem_realloc(void *addr, u64 bytes) {
  if (!addr)
    return platform_mem_alloc(bytes);

  void *newPtr = realloc(addr, bytes);

  if (!newPtr)
    return addr;

  return newPtr;
}

void *platform_mem_set(void *addr, u8 value, u64 bytes) { return memset(addr, value, bytes); }

void *platform_mem_zero(void *addr, u64 bytes) { return platform_mem_set(addr, 0, bytes); }

void *platform_mem_copy(void *restrict dest, const void *restrict src, u64 bytes) { return memcpy(dest, src, bytes); }

void *platform_mem_move(void *dest, const void *src, u64 bytes) { return memmove(dest, src, bytes); }

boolean platform_mem_compare(const void *a, const void *b, u64 bytes) { return memcmp(a, b, bytes) == 0; }
