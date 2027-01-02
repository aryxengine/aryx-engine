#include "aryx/container/darray.h"
#include "aryx/core/memory.h"
#include <aryx/aryx.h>

int main(void) {
  aryx_startup();

  int *darr = _darray_create(1, sizeof(int));

  int x = 10;
  darr = _darray_push(darr, &x);
  x += 10;
  darr = _darray_push_at(darr, 0, &x);
  _darray_pop_at(darr, 0, NULL);

  for (u64 i = 0; i < _darray_field_get(darr, DARRAY_HEADER_LENGTH); i++) {
    ADEBUG("darr[%llu] = %d", i, darr[i]);
  }

  amemdebug();

  _darray_destroy(darr);

  aryx_shutdown();
  return 0;
}
