#include "aryx/core/logger.h"
#include "aryx/core/memory.h"
#include <aryx/aryx.h>

int main(void) {
  aryx_startup();

  aryx_logger *logger = aryx_logger_create(NULL, "main");

  AFATAL("TESTE");
  AERROR("TESTE");
  AWARN("TESTE");
  AINFO("TESTE");
  ADEBUG("TESTE");
  ATRACE("TESTE");

  AFATAL_TO(logger, "TESTE");
  AERROR_TO(logger, "TESTE");
  AWARN_TO(logger, "TESTE");
  AINFO_TO(logger, "TESTE");
  ADEBUG_TO(logger, "TESTE");
  ATRACE_TO(logger, "TESTE");

  aryx_logger_destroy(logger);

  aryx_shutdown();

  return 0;
}
