#include "aryx/core/logger.h"

#include "aryx/core/memory.h"
#include "internal/platform/platform.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct aryx_logger {
  FILE *stream;
  char *name;
};

static struct state {
  aryx_logger *global_logger;
} internal_state;

static struct logger_style {
  u8 fg;
  u8 bg;
} logger_style;

static const struct logger_style styles[] = {
    {STYLE_COLOR_WHITE, STYLE_COLOR_RED},      {STYLE_COLOR_RED, STYLE_COLOR_DEFAULT},
    {STYLE_COLOR_YELLOW, STYLE_COLOR_DEFAULT}, {STYLE_COLOR_GREEN, STYLE_COLOR_DEFAULT},
    {STYLE_COLOR_PURPLE, STYLE_COLOR_DEFAULT}, {STYLE_COLOR_CYAN, STYLE_COLOR_DEFAULT},
};
boolean logger_startup() {
  azero(&internal_state, sizeof(struct state));

  internal_state.global_logger = aryx_logger_create(stdout, NULL);
  if (!internal_state.global_logger)
    return FALSE;

  return TRUE;
}

boolean logger_shutdown() {
  aryx_logger_destroy(internal_state.global_logger);
  return TRUE;
}

aryx_logger *aryx_logger_create(FILE *file, const char *name) {
  aryx_logger *logger = aalloc(sizeof(aryx_logger), MEMORY_TAG_LOGGER);
  if (!logger) {
    // TODO(RICARDO): Log de Erro
    return NULL;
  }

  if (file == NULL) {
    file = stdout;
  }

  logger->stream = file;

  if (!name)
    return logger;

  logger->name = aalloc(strlen(name) + 1, MEMORY_TAG_STRING);
  if (!logger->name)
    return logger;

  acopy(logger->name, name, strlen(name) + 1);

  return logger;
}

void aryx_logger_destroy(aryx_logger *logger) {
  if (!logger)
    return;

  if (logger->name)
    afree(logger->name);

  afree(logger);
}

void aryx_logger_output(aryx_logger *logger, aryx_logger_level level, const char *message, ...) {
  if (level < LEVEL_FATAL || level > LEVEL_TRACE)
    return;

  if (!logger) {
    logger = internal_state.global_logger;
  }

  const char *level_name[6] = {"FATAL", "ERROR", "WARN", "INFO", "DEBUG", "TRACE"};

  char formatted_buffer[32000] = {'\0'};
  va_list args;
  va_start(args, message);
  vsnprintf(formatted_buffer, sizeof(formatted_buffer), message, args);
  va_end(args);

  char output_buffer[48000] = {'\0'};
  u64 offset = 0;

  offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "[%s] ", level_name[level]);

  if (logger->name) {
    offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "[%s] ", logger->name);
  }

  offset += snprintf(output_buffer + offset, sizeof(output_buffer) - offset, "%s\n", formatted_buffer);

  struct logger_style style = styles[level];

  platform_write(logger->stream, output_buffer, style.bg, style.fg);
}
