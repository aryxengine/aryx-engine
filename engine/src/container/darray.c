#include "aryx/container/darray.h"

#include "aryx/core/logger.h"
#include "aryx/core/memory.h"

#define HEADER_SIZE sizeof(u64) * DARRAY_HEADER_FIELDS_LENGTH

static struct state {
  boolean initialized;
  aryx_logger *logger;
} internal_state = {0};

static void initialize_state();
static void *darray_resize(void *darray);

void *_darray_create(u64 capacity, u64 stride) {
  if (capacity == 0)
    capacity = 1;

  if (stride == 0)
    stride = 1;

  if (!internal_state.initialized)
    initialize_state();

  u64 total_size = HEADER_SIZE + (stride * capacity);
  u64 *header = aalloc(total_size, MEMORY_TAG_DARRAY);
  if (!header) {
    AERROR_TO(internal_state.logger, "Erro ao alocar memória para o darray");
    return NULL;
  }

  header[DARRAY_HEADER_CAPACITY] = capacity;
  header[DARRAY_HEADER_LENGTH] = 0;
  header[DARRAY_HEADER_STRIDE] = stride;

  void *data = header + DARRAY_HEADER_FIELDS_LENGTH;
  azero(data, capacity * stride);

  return data;
}

void _darray_destroy(void *darray) {
  if (!darray)
    return;

  u64 *header = ((u64 *)darray) - DARRAY_HEADER_FIELDS_LENGTH;
  afree(header);
}

void _darray_field_set(void *darray, u64 field, u64 value) {
  if (field >= DARRAY_HEADER_FIELDS_LENGTH)
    return;

  u64 *header = ((u64 *)darray) - DARRAY_HEADER_FIELDS_LENGTH;
  header[field] = value;
}

u64 _darray_field_get(void *darray, u64 field) {
  if (field >= DARRAY_HEADER_FIELDS_LENGTH)
    return 0;

  u64 *header = ((u64 *)darray) - DARRAY_HEADER_FIELDS_LENGTH;
  return header[field];
}

void *_darray_push(void *darray, const void *value) {
  if (!darray) {
    AERROR_TO(internal_state.logger, "Dynamic array já foi destruído");
    return NULL;
  }

  if (!value) {
    AERROR_TO(internal_state.logger, "Valor é um parâmetro obrigatório");
    return darray;
  }

  u64 capacity = _darray_field_get(darray, DARRAY_HEADER_CAPACITY);
  u64 length = _darray_field_get(darray, DARRAY_HEADER_LENGTH);
  u64 stride = _darray_field_get(darray, DARRAY_HEADER_STRIDE);

  if (length >= capacity)
    darray = darray_resize(darray);

  u64 addr = (u64)darray;
  addr += length * stride;

  acopy((void *)addr, value, stride);

  _darray_field_set(darray, DARRAY_HEADER_LENGTH, length + 1);
  return darray;
}

void _darray_pop(void *darray, void *dest) {
  if (!darray) {
    AERROR_TO(internal_state.logger, "Dynamic array já foi destruído");
    return;
  }

  u64 length = _darray_field_get(darray, DARRAY_HEADER_LENGTH);
  u64 stride = _darray_field_get(darray, DARRAY_HEADER_STRIDE);

  u64 addr = (u64)darray;
  addr += (length - 1) * stride;

  if (dest)
    acopy(dest, (void *)addr, stride);

  _darray_field_set(darray, DARRAY_HEADER_LENGTH, length - 1);
}

void *_darray_push_at(void *darray, u64 index, const void *value) {
  if (!darray) {
    AERROR_TO(internal_state.logger, "Dynamic array já foi destruído");
    return NULL;
  }

  if (!value) {
    AERROR_TO(internal_state.logger, "Valor é um parâmetro obrigatório");
    return darray;
  }

  u64 capacity = _darray_field_get(darray, DARRAY_HEADER_CAPACITY);
  u64 length = _darray_field_get(darray, DARRAY_HEADER_LENGTH);
  u64 stride = _darray_field_get(darray, DARRAY_HEADER_STRIDE);

  if (index > capacity - 1) {
    AERROR_TO(internal_state.logger, "Index é maior que a capacidade do dynamic array");
    return darray;
  }

  if (length + 1 >= capacity)
    darray = darray_resize(darray);

  u64 addr = (u64)darray;

  amove((void *)(addr + ((index + 1) * stride)), (void *)(addr + (index * stride)), (length - index) * stride);
  acopy((void *)addr + (index * stride), value, stride);

  _darray_field_set(darray, DARRAY_HEADER_LENGTH, length + 1);
  return darray;
}

void _darray_pop_at(void *darray, u64 index, void *dest) {
  if (!darray) {
    AERROR_TO(internal_state.logger, "Dynamic array já foi destruído");
    return;
  }

  u64 capacity = _darray_field_get(darray, DARRAY_HEADER_CAPACITY);
  u64 length = _darray_field_get(darray, DARRAY_HEADER_LENGTH);
  u64 stride = _darray_field_get(darray, DARRAY_HEADER_STRIDE);

  if (index > capacity - 1) {
    AERROR_TO(internal_state.logger, "Index é maior que a capacidade do dynamic array");
    return;
  }

  if (index == length - 1) {
    _darray_pop(darray, dest);
    return;
  }

  u64 addr = (u64)darray;

  if (dest)
    acopy(dest, (void *)(addr + (index * stride)), stride);

  amove((void *)(addr + (index * stride)), (void *)(addr + ((index + 1) * stride)), (length - index - 1) * stride);
  _darray_field_set(darray, DARRAY_HEADER_LENGTH, length - 1);
}

// INTERNAL FUNCTIONS
static void initialize_state() {
  if (internal_state.initialized)
    return;

  internal_state.logger = aryx_logger_create(NULL, "darray");
  if (!internal_state.logger)
    AERROR("Erro ao inicializar logger do darray");

  internal_state.initialized = TRUE;
}

static void *darray_resize(void *darray) {
  if (!darray)
    return NULL;

  u64 capacity = _darray_field_get(darray, DARRAY_HEADER_CAPACITY);
  u64 length = _darray_field_get(darray, DARRAY_HEADER_LENGTH);
  u64 stride = _darray_field_get(darray, DARRAY_HEADER_STRIDE);

  u64 *newData = _darray_create(capacity * DARRAY_DEFAULT_RESIZE_FACTOR, stride);
  if (!newData) {
    AERROR_TO(internal_state.logger, "Erro ao expandir array");
    return darray;
  }

  acopy(newData, darray, length * stride);
  _darray_field_set(newData, DARRAY_HEADER_LENGTH, length);

  _darray_destroy(darray);
  return newData;
}
