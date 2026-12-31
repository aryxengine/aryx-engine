#include <stdio.h>
#ifndef __INTERNAL_PLATFORM_H__

#include "aryx/defines.h"

// Estilos para a escrita
enum {
  STYLE_COLOR_DEFAULT = 0,
  STYLE_COLOR_BLACK = 1,
  STYLE_COLOR_RED = 2,
  STYLE_COLOR_GREEN = 3,
  STYLE_COLOR_YELLOW = 4,
  STYLE_COLOR_BLUE = 5,
  STYLE_COLOR_PURPLE = 6,
  STYLE_COLOR_CYAN = 7,
  STYLE_COLOR_WHITE = 8,
};

/*
 * Escreve um buffer em um arquivo, caso consiga, escreve com formatação
 *
 * @param file = Arquivo de saida
 * @param buffer = Buffer que será gravado
 * @param bg_color = Define a cor do fundo
 * @param fg_color = Define a cor do texto
 */
boolean platform_write(FILE *file, const char *buffer, u8 bg_color, u8 fg_color);

/*
 * Aloca N bytes na Heap através do sistema operacional
 * e retorna NULL em caso de falha
 *
 * @param bytes = Tamanho do bloco de memoria
 */
void *platform_mem_alloc(u64 bytes);
/*
 * Libera uma memória alocada pelo sistema operacional
 *
 * @param addr = Ponteiro para a memória que será liberada
 */
void platform_mem_free(void *addr);
/*
 * Realoca com N bytes um endereço já alocado, caso ainda não esteja
 * alocado ele aloca automaticamente, em caso de falha, os dados não são
 * apagados, mas o endereço continua o mesmo sem aumentar
 *
 * @param addr = Endereço para a memória
 * @param bytes = Nova quantidade de bytes a ser realocada
 */
void *platform_mem_realloc(void *addr, u64 bytes);

/*
 * Seta um bloco de bytes com um determinado valor
 *
 * @param addr = Endereço para a memoria
 * @param value = Valor que será definido em todo o bloco
 * @param bytes = Quantidade de bytes que será alterada
 */
void *platform_mem_set(void *addr, u8 value, u64 bytes);
/*
 * Zera N bytes de uma região da memória
 *
 * @param addr = Endereço de memória
 * @param bytes = Quantidade de bytes a ser zerada
 */
void *platform_mem_zero(void *addr, u64 bytes);
/*
 * Copia N bytes de um endereço para outro endereço de memória
 * Não podem apontar para a mesma região de memória
 *
 * @param dest = Endereço onde os dados serão copiados
 * @param src = Endereço onde estão os dados para copiar
 * @param bytes = Quantidade de bytes que serão copiados
 */
void *platform_mem_copy(void *restrict dest, const void *restrict src, u64 bytes);
/*
 * Move N bytes da memória de um lugar para o outro
 *
 * @param dest = Endereço para onde irão os dados
 * @param src = Endereço onde estão os dados
 * @param bytes = Quantidade de bytes a ser movido
 */
void *platform_mem_move(void *dest, const void *src, u64 bytes);
/*
 * Compara N bytes em duas regiões de memória e retorna se elas
 * têm os mesmos dados
 *
 * @param a = Endereço a qual vai sofrer a comparação
 * @param b = Endereço que vai servir pra comparar
 * @param bytes = Quantidade de bytes a ser comparado
 */
boolean platform_mem_compare(const void *a, const void *b, u64 bytes);

#endif /* ifndef __INTERNAL_PLATFORM_H____INTERNAL_PLATFORM_H__ */
