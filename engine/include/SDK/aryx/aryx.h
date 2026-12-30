#ifndef __ARYX_H__
#define __ARYX_H__

#ifdef ARYX_BUILD
#include "internal/export.h"
#else
#define API
#endif
#include "aryx/defines.h"

API boolean aryx_startup();
API boolean aryx_shutdown();

#endif
