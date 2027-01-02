#ifndef __ARYX_DARRAY_H__
#define __ARYX_DARRAY_H__

#ifdef ARYX_BUILD
#include "internal/export.h"
#else
#define API
#endif
#include "aryx/defines.h"

#define DARRAY_DEFAULT_CAPACITY 1
#define DARRAY_DEFAULT_RESIZE_FACTOR 2

// Indices de cada elemento no cabeçalho
enum {
  DARRAY_HEADER_CAPACITY,
  DARRAY_HEADER_LENGTH,
  DARRAY_HEADER_STRIDE,
  DARRAY_HEADER_FIELDS_LENGTH,
};

/*
 * Inicializa um novo dynamic array
 *
 * @param capacity = Qual a capacidade inicial desse container
 * @param stride = Qual o tamanho dos elementos que serão guardados
 */
API void *_darray_create(u64 capacity, u64 stride);
/*
 * Destroy um dynamic array
 *
 * @param darray = Endereço de um array
 */
API void _darray_destroy(void *darray);
/*
 * Altera uma propriedade do header de um dynamic array,
 * caso o field nn exista, nada é alterado
 *
 * @param darray = Endereço de um dynamic array
 * @param field = Qual campo será alterado
 * @param value = Qual o novo valor do campo
 */
API void _darray_field_set(void *darray, u64 field, u64 value);
/*
 * Lê um campo de um dynamic array, caso não exista, retorna zero por padrão
 *
 * @param darray = Endereço de um dynamic array
 * @param field = Qual campo será lido
 */
API u64 _darray_field_get(void *darray, u64 field);
/*
 * Adiciona um novo valor no fim do array
 *
 * @param darray = Endereço de um dynamic array
 * @param value = Endereço do valor que será copiado
 */
API void *_darray_push(void *darray, const void *value);
/*
 * Remove o ultimo elemento e salva uma cópia em dest se for diferente de NULL
 * Não diminui o dynamic array, apenas diminui o length, cuidado com lixo de memória
 * caso percorra os dados usando o capacity
 *
 * @param darray = Endereço de um dynamic array
 * @param dest = Endereço de destino dos dados
 */
API void _darray_pop(void *darray, void *dest);
/*
 * Adiciona um novo valor ao dynamix array e empurra os que estão
 * a frente em mais um índice.
 *
 * @param darray = Endereço de um dynamic array
 * @param index = Indice de inserção do dado
 * @param value = Valor a ser copiado para o dynamic array
 */
API void *_darray_push_at(void *darray, u64 index, const void *value);
/*
 * Remove um elemento de uma posição específica, se existir dest, salva uma cópia nele
 * Não diminui a alocação, apenas diminui o length, cuidado com o lixo de memória
 *
 * @param darray = Endereço de um dynamic array
 * @param index = Indece para a remoção do dado
 * @param dest = Endereço de destino dos dados
 */
API void _darray_pop_at(void *darray, u64 index, void *dest);

// Macros Auxiliares

#define darray_create(type) _darray_create(DARRAY_DEFAULT_CAPACITY, sizeof(type))
#define darray_reserve(capacity, type) _darray_create(capacity, sizeof(type));
#define darray_destroy(darray) _darray_destroy(darray);

#define darray_length(darray) _darray_field_get(darray, DARRAY_HEADER_LENGTH)
#define darray_capacity(darray) _darray_field_get(darray, DARRAY_HEADER_CAPACITY)
#define darray_stride(darray) _darray_field_get(darray, DARRAY_HEADER_STRIDE)

#define darray_push(darray, value)                                                                                     \
  {                                                                                                                    \
    typeof(value) _value = value;                                                                                      \
    darray = _darray_push(darray, &_value);                                                                            \
  }

#define darray_push_at(darray, index, value)                                                                           \
  {                                                                                                                    \
    typeof(value) _value = value;                                                                                      \
    darray = _darray_push_at(darray, index, &_value);                                                                  \
  }

#define darray_pop(darray, dest) _darray_pop(darray, dest)
#define darray_pop_at(darray, index, dest) _darray_pop_at(darray, index, dest)

#endif
