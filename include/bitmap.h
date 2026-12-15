#ifndef __BITMAP_H__
#define __BITMAP_H__

#include <limits.h>
#include <stdint.h>

enum {
    BITMAP_BITS_PER_INT = sizeof(int) * CHAR_BIT
};

#define BITMAP_INT_OFFSET(b) ((b) / BITMAP_BITS_PER_INT)
#define BITMAP_BIT_OFFSET(b) ((b) % BITMAP_BITS_PER_INT)

uint_least64_t bitmap_bswap64(uint_least64_t ooctet);
uint_least32_t bitmap_bswap32(uint_least32_t qoctet);
uint_least16_t bitmap_bswap16(uint_least16_t doctet);

void bitmap_not_checked_setbit(int *bits, size_t bitpos);
void bitmap_not_checked_clearbit(int *bits, size_t bitpos);
unsigned int bitmap_not_checked_getbit(int *bits, size_t bitpos);
unsigned int bitmap_set8(int *bits,
                         size_t octetlen,
                         uint_least8_t octet,
                         size_t pos);
unsigned int bitmap_get8(int *bits,
                         size_t octetlen,
                         uint_least8_t *dest,
                         size_t currbitpos);
unsigned int bitmap_get16(int *bits,
                          size_t octetlen,
                          uint_least16_t *dest,
                          size_t currbitpos,
                          bool rev_it);
unsigned int bitmap_get32(int *bits,
                          size_t octetlen,
                          uint_least32_t *dest,
                          size_t currbitpos,
                          bool rev_it);
unsigned int bitmap_get64(int *bits,
                          size_t octetlen,
                          uint_least64_t *dest,
                          size_t currbitpos,
                          bool rev_it);
size_t bitmap_getn(int *bits,
                   size_t octetlen,
                   int *dest,
                   size_t currbitpos,
                   size_t nbitlen,
                   bool rev_it);

#endif
