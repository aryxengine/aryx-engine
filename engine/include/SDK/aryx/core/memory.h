#ifndef __ARYX_MEMORY_H__
#define __ARYX_MEMORY_H__

#ifdef ARYX_BUILD
#include "internal/export.h"
#else
#define API
#endif
#include "aryx/defines.h"

// Tag de classe da memória
typedef enum memory_tag {
  MEMORY_TAG_UNKNOWN = 0,
  MEMORY_TAG_LOGGER,
  MEMORY_TAG_STRING,
  MEMORY_TAG_DARRAY,
  MEMORY_TAG_COUNT,
} memory_tag;

/*
 * Inicializa o subsistema de memória
 */
boolean memory_startup();
/*
 * Finaliza o subsistema de memória
 */
boolean memory_shutdown();

/*
 * Define N bytes de uma região de memória para um valor predefinido
 *
 * @param block = Endereço do bloco de memória
 * @param value = Valor que será definido nos bytes
 * @param size = Quantidade de bytes que serão definidos
 */
API void *aset(void *block, u8 value, u64 size);
/*
 * Zera uma região da memória
 *
 * @param block = Endereço do bloco de memória
 * @param size = Quantidade de bytes que serão zerados
 */
API void *azero(void *block, u64 size);
/*
 * Copia N bytes de uma região para a outra
 *
 * @param dest = Endereço de destino dos dados
 * @param src = Endereço de origem dos dados
 * @param size = Quantidade de bytes a serem copiados
 */
API void *acopy(void *restrict dest, const void *restrict src, u64 size);
/*
 * Move N bytes de uma região para a outra
 *
 * @param dest = Endereço de destino dos dados
 * @param src = Endereço de origem dos dados
 * @param size = Quantidade de bytes a serem movidos
 */
API void *amove(void *dest, const void *src, u64 size);
/*
 * Compara N bytes entre duas regiões de memória
 *
 * @param a = Endereço onde os dados serão comparados
 * @param b = Endereço onde os dados irão comparar
 * @param size = Quantidade de bytes a serem comparados
 */
API boolean acompare(const void *a, const void *b, u64 size);

/*
 * Aloca N bytes na memória com uma tag de verificação
 *
 * @param size = Quantidade de bytes a serem reservados
 * @param tag = Classe da memória que será alocada
 */
API void *aalloc(u64 size, memory_tag tag);
/*
 * Libera região alocada na memória
 *
 * @param block = Endereço da memória
 */
API void afree(void *block);
/*
 * Realoca uma região de memória
 *
 * @param block = Endereço de memória
 * @param size = Novo tamanho da região de memória
 */
API void *arealloc(void *block, u64 size);
/*
 * Troca a classificação da memória já alocada
 *
 * @param block = Endereço da memória
 * @param tag = Nova tag a ser adicionada
 */
API void aretag(void *block, memory_tag tag);

/*
 * Imprime um debug do estado interno do alocador para gerenciamento
 * do gasto de memória da engine
 */
API void amemdebug();

#endif /* ifndef __ARYX_MEMORY_H__ */
