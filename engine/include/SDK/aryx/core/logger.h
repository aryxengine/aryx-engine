#ifndef __ARYX_LOGGER_H__
#define __ARYX_LOGGER_H__

#ifdef ARYX_BUILD
#include "internal/export.h"
#else
#define API
#endif
#include "aryx/defines.h"

#include <stdio.h>

// Niveis de log
typedef enum aryx_logger_level {
  LEVEL_FATAL = 0,
  LEVEL_ERROR = 1,
  LEVEL_WARN = 2,
  LEVEL_INFO = 3,
  LEVEL_DEBUG = 4,
  LEVEL_TRACE = 5,
} aryx_logger_level;

typedef struct aryx_logger aryx_logger;

/*
 * Inicializa o estado interno do logger
 */
boolean logger_startup();
/*
 * Finaliza o estado interno do logger
 */
boolean logger_shutdown();

/*
 * Cria um logger com saída definida pelo usuário e um nome opcional
 *
 * @param file = Arquivo de saída do logger
 * @param name = Um nome opcional do logger
 */
API aryx_logger *aryx_logger_create(FILE *file, const char *name);
/*
 * Destroi um logger criado
 *
 * @param logger = Um logger já criado
 */
API void aryx_logger_destroy(aryx_logger *logger);
/*
 * Despeja uma mensagem por um logger com estilo predefinido pelo level
 *
 * @param logger = Qual logger vai despejar
 * @param level = Qual o level do log
 * @param message = Qual a mensagem a ser despejada
 * @param ... = Formatação estilo printf
 */
API void aryx_logger_output(aryx_logger *logger, aryx_logger_level level, const char *message, ...);

// Macros Auxiliares
#define AFATAL(message, ...) aryx_logger_output(NULL, LEVEL_FATAL, message, ##__VA_ARGS__)
#define AERROR(message, ...) aryx_logger_output(NULL, LEVEL_ERROR, message, ##__VA_ARGS__)
#define AWARN(message, ...) aryx_logger_output(NULL, LEVEL_WARN, message, ##__VA_ARGS__)
#define AINFO(message, ...) aryx_logger_output(NULL, LEVEL_INFO, message, ##__VA_ARGS__)
#define ADEBUG(message, ...) aryx_logger_output(NULL, LEVEL_DEBUG, message, ##__VA_ARGS__)
#define ATRACE(message, ...) aryx_logger_output(NULL, LEVEL_TRACE, message, ##__VA_ARGS__)

#define AFATAL_TO(logger, message, ...) aryx_logger_output(logger, LEVEL_FATAL, message, ##__VA_ARGS__)
#define AERROR_TO(logger, message, ...) aryx_logger_output(logger, LEVEL_ERROR, message, ##__VA_ARGS__)
#define AWARN_TO(logger, message, ...) aryx_logger_output(logger, LEVEL_WARN, message, ##__VA_ARGS__)
#define AINFO_TO(logger, message, ...) aryx_logger_output(logger, LEVEL_INFO, message, ##__VA_ARGS__)
#define ADEBUG_TO(logger, message, ...) aryx_logger_output(logger, LEVEL_DEBUG, message, ##__VA_ARGS__)
#define ATRACE_TO(logger, message, ...) aryx_logger_output(logger, LEVEL_TRACE, message, ##__VA_ARGS__)

#endif
