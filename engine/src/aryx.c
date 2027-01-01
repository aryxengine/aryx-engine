#include "aryx/aryx.h"
#include "aryx/core/logger.h"
#include "aryx/core/memory.h"
#include "aryx/defines.h"

#include "internal/platform/platform.h"

#define SUBSYSTEM_STARTUP(subsystem)                                                                                   \
  {                                                                                                                    \
    AINFO_TO(internal_state.logger, "Iniciando subsistema %s...", #subsystem);                                         \
    if (subsystem##_startup() != TRUE) {                                                                               \
      AFATAL_TO(internal_state.logger, "Erro ao iniciar subsistema %s", #subsystem);                                   \
      return FALSE;                                                                                                    \
    }                                                                                                                  \
  }

#define SUBSYSTEM_SHUTDOWN(subsystem)                                                                                  \
  {                                                                                                                    \
    AINFO_TO(internal_state.logger, "Finalizando subsistema %s...", #subsystem);                                       \
    if (subsystem##_shutdown() != TRUE) {                                                                              \
      AFATAL_TO(internal_state.logger, "Erro ao finalizar subsistema %s", #subsystem);                                 \
      return FALSE;                                                                                                    \
    }                                                                                                                  \
  }

static struct state {
  aryx_logger *logger;
} internal_state;

boolean aryx_startup() {
  internal_state.logger = aryx_logger_create(NULL, "application");

  SUBSYSTEM_STARTUP(memory);
  SUBSYSTEM_STARTUP(logger);
  return TRUE;
}

boolean aryx_shutdown() {
  SUBSYSTEM_SHUTDOWN(logger);
  SUBSYSTEM_SHUTDOWN(memory);

  aryx_logger_destroy(internal_state.logger);
  return TRUE;
}
