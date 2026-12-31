#include "aryx/aryx.h"
#include "aryx/core/logger.h"
#include "aryx/core/memory.h"
#include "aryx/defines.h"

#include "internal/platform/platform.h"

static struct state {

} internal_state;

boolean aryx_startup() {
  memory_startup();
  logger_startup();
  return TRUE;
}

boolean aryx_shutdown() {
  logger_shutdown();
  memory_shutdown();
  return TRUE;
}
