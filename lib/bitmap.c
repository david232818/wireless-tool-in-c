#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <stdint.h>
#include "bitmap.h"

/*
 * Converting endians was questioned in the stack overflow. Chux answered
 * as below code and Andriy Berestovskyy made a good point of this task.
 * As he said, Most of the modern processors are little-endian, while all
 * network protocols are big-endian. This means our processors convert
 * between little and big-endian millions of times while we browse the
 * Internet. That is why most architectures have a dedicated processor
 * instructions to facilitate this task. For x86-64, it's BSWAP, and for
 * ARM, it's REV. This is the most efficient way for this task.
 * (URL: https://stackoverflow.com/questions/19275955/convert-little-endian-to-big-endian)
 *
 * However, neither using dedicated processor instructions nor using
 * built-in functions defined by a compiler is good for portability.
 * Because of this, I used bit operations for conversion.
 */

uint_least64_t bitmap_bswap64(uint_least64_t ooctet)
{
    uint_least64_t b0, b1, b2, b3, b4, b5, b6, b7;

    b0 = (ooctet & 0x00000000000000ff) << 56;
    b1 = (ooctet & 0x000000000000ff00) << 40;
    b2 = (ooctet & 0x0000000000ff0000) << 24;
    b3 = (ooctet & 0x00000000ff000000) << 8;
    b4 = (ooctet & 0x000000ff00000000) >> 8;
    b5 = (ooctet & 0x0000ff0000000000) >> 24;
    b6 = (ooctet & 0x00ff000000000000) >> 40;
    b7 = (ooctet & 0xff00000000000000) >> 56;
    return (b0 | b1 | b2 | b3 | b4 | b5 | b6 | b7);
}

uint_least32_t bitmap_bswap32(uint_least32_t qoctet)
{
    uint_least32_t b0, b1, b2, b3;

    b0 = (qoctet & 0x000000ff) << 24;
    b1 = (qoctet & 0x0000ff00) << 8;
    b2 = (qoctet & 0x00ff0000) >> 8;
    b3 = (qoctet & 0xff000000) >> 24;
    return (b0 | b1 | b2 | b3);
}

uint_least16_t bitmap_bswap16(uint_least16_t doctet)
{
    uint_least16_t b0, b1;

    b0 = (doctet & 0x00ff) << 8;
    b1 = (doctet & 0xff00) >> 8;
    return (b0 | b1);
}

void bitmap_not_checked_setbit(int *bits, size_t bitpos)
{
    bits[BITMAP_INT_OFFSET(bitpos)] |= 1 << BITMAP_BIT_OFFSET(bitpos);
    bits = NULL;
}

void bitmap_not_checked_clearbit(int *bits, size_t bitpos)
{
    bits[BITMAP_INT_OFFSET(bitpos)] &= ~(1 << BITMAP_BIT_OFFSET(bitpos));
    bits = NULL;
}

unsigned int bitmap_not_checked_getbit(int *bits, size_t bitpos)
{
    unsigned int bit = bits[BITMAP_INT_OFFSET(bitpos)]
        & (1 << BITMAP_BIT_OFFSET(bitpos));
    bits = NULL;
    return (bit ? 1 : 0);
}

unsigned int bitmap_set8(int *bits,
                         size_t octetlen,
                         uint_least8_t octet,
                         size_t currbitpos)
{
    unsigned int written = 0;

    if (bits == NULL)
        goto out;

    if ((currbitpos + 8) > (octetlen << 3))
        goto out;

    for (written = 0; written < 8; written++) {
        if ((octet) & (1 << written))
            bitmap_not_checked_setbit(bits, currbitpos + written);
        else
            bitmap_not_checked_clearbit(bits, currbitpos + written);
    }
    
out:
    bits = NULL;
    return written;
}

unsigned int bitmap_get8(int *bits,
                         size_t octetlen,
                         uint_least8_t *dest,
                         size_t currbitpos)
{
    unsigned int gotten = 0;
    uint_least8_t bit = 0;
    uint_least8_t octet = 0;

    if (bits == NULL || dest == NULL)
        goto out;

    if ((currbitpos + 8) > (octetlen << 3))
        goto out;

    bit = bitmap_not_checked_getbit(bits, currbitpos);
    octet |= bit;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 1);
    octet |= bit << 1;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 2);
    octet |= bit << 2;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 3);
    octet |= bit << 3;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 4);
    octet |= bit << 4;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 5);
    octet |= bit << 5;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 6);
    octet |= bit << 6;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 7);
    octet |= bit << 7;
    *dest = octet;
    gotten = 8;

out:
    bits = NULL;
    dest = NULL;
    return gotten;
}

unsigned int bitmap_get16(int *bits,
                          size_t octetlen,
                          uint_least16_t *dest,
                          size_t currbitpos,
                          bool rev_it)
{
    unsigned int gotten = 0;
    uint_least16_t bit = 0;
    uint_least16_t doctet = 0;

    if (bits == NULL || dest == NULL)
        goto out;

    if ((currbitpos + 16) > (octetlen << 3))
        goto out;

    bit = bitmap_not_checked_getbit(bits, currbitpos);
    doctet |= bit;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 1);
    doctet |= bit << 1;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 2);
    doctet |= bit << 2;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 3);
    doctet |= bit << 3;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 4);
    doctet |= bit << 4;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 5);
    doctet |= bit << 5;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 6);
    doctet |= bit << 6;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 7);
    doctet |= bit << 7;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 8);
    doctet |= bit << 8;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 9);
    doctet |= bit << 9;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 10);
    doctet |= bit << 10;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 11);
    doctet |= bit << 11;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 12);
    doctet |= bit << 12;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 13);
    doctet |= bit << 13;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 14);
    doctet |= bit << 14;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 15);
    doctet |= bit << 15;
    *dest = bitmap_bswap16(doctet);
    if (rev_it)
        *dest = doctet;
    
    gotten = 16;

out:
    bits = NULL;
    dest = NULL;
    return gotten;
}

unsigned int bitmap_get32(int *bits,
                          size_t octetlen,
                          uint_least32_t *dest,
                          size_t currbitpos,
                          bool rev_it)
{
    unsigned int gotten = 0;
    uint_least32_t bit = 0;
    uint_least32_t qoctet = 0;

    if (bits == NULL || dest == NULL)
        goto out;

    if ((currbitpos + 32) > (octetlen << 3))
        goto out;

    bit = bitmap_not_checked_getbit(bits, currbitpos);
    qoctet |= bit;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 1);
    qoctet |= bit << 1;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 2);
    qoctet |= bit << 2;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 3);
    qoctet |= bit << 3;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 4);
    qoctet |= bit << 4;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 5);
    qoctet |= bit << 5;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 6);
    qoctet |= bit << 6;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 7);
    qoctet |= bit << 7;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 8);
    qoctet |= bit << 8;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 9);
    qoctet |= bit << 9;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 10);
    qoctet |= bit << 10;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 11);
    qoctet |= bit << 11;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 12);
    qoctet |= bit << 12;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 13);
    qoctet |= bit << 13;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 14);
    qoctet |= bit << 14;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 15);
    qoctet |= bit << 15;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 16);
    qoctet |= bit << 16;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 17);
    qoctet |= bit << 17;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 18);
    qoctet |= bit << 18;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 19);
    qoctet |= bit << 19;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 20);
    qoctet |= bit << 20;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 21);
    qoctet |= bit << 21;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 22);
    qoctet |= bit << 22;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 23);
    qoctet |= bit << 23;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 24);
    qoctet |= bit << 24;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 25);
    qoctet |= bit << 25;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 26);
    qoctet |= bit << 26;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 27);
    qoctet |= bit << 27;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 28);
    qoctet |= bit << 28;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 29);
    qoctet |= bit << 29;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 30);
    qoctet |= bit << 30;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 31);
    qoctet |= bit << 31;
    *dest = bitmap_bswap32(qoctet);
    if (rev_it)
        *dest = qoctet;
    
    gotten = 32;

out:
    bits = NULL;
    dest = NULL;
    return gotten;
}

unsigned int bitmap_get64(int *bits,
                          size_t octetlen,
                          uint_least64_t *dest,
                          size_t currbitpos,
                          bool rev_it)
{
    unsigned int gotten = 0;
    uint_least64_t bit = 0;
    uint_least64_t ooctet = 0;

    if (bits == NULL || dest == NULL)
        goto out;

    if ((currbitpos + 64) > (octetlen << 3))
        goto out;

    bit = bitmap_not_checked_getbit(bits, currbitpos);
    ooctet |= bit;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 1);
    ooctet |= bit << 1;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 2);
    ooctet |= bit << 2;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 3);
    ooctet |= bit << 3;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 4);
    ooctet |= bit << 4;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 5);
    ooctet |= bit << 5;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 6);
    ooctet |= bit << 6;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 7);
    ooctet |= bit << 7;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 8);
    ooctet |= bit << 8;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 9);
    ooctet |= bit << 9;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 10);
    ooctet |= bit << 10;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 11);
    ooctet |= bit << 11;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 12);
    ooctet |= bit << 12;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 13);
    ooctet |= bit << 13;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 14);
    ooctet |= bit << 14;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 15);
    ooctet |= bit << 15;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 16);
    ooctet |= bit << 16;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 17);
    ooctet |= bit << 17;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 18);
    ooctet |= bit << 18;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 19);
    ooctet |= bit << 19;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 20);
    ooctet |= bit << 20;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 21);
    ooctet |= bit << 21;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 22);
    ooctet |= bit << 22;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 23);
    ooctet |= bit << 23;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 24);
    ooctet |= bit << 24;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 25);
    ooctet |= bit << 25;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 26);
    ooctet |= bit << 26;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 27);
    ooctet |= bit << 27;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 28);
    ooctet |= bit << 28;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 29);
    ooctet |= bit << 29;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 30);
    ooctet |= bit << 30;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 31);
    ooctet |= bit << 31;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 32);
    ooctet |= bit << 32;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 33);
    ooctet |= bit << 33;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 34);
    ooctet |= bit << 34;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 35);
    ooctet |= bit << 35;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 36);
    ooctet |= bit << 36;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 37);
    ooctet |= bit << 37;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 38);
    ooctet |= bit << 38;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 39);
    ooctet |= bit << 39;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 40);
    ooctet |= bit << 40;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 41);
    ooctet |= bit << 41;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 42);
    ooctet |= bit << 42;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 43);
    ooctet |= bit << 43;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 44);
    ooctet |= bit << 44;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 45);
    ooctet |= bit << 45;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 46);
    ooctet |= bit << 46;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 47);
    ooctet |= bit << 47;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 48);
    ooctet |= bit << 48;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 49);
    ooctet |= bit << 49;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 50);
    ooctet |= bit << 50;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 51);
    ooctet |= bit << 51;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 52);
    ooctet |= bit << 52;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 53);
    ooctet |= bit << 53;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 54);
    ooctet |= bit << 54;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 55);
    ooctet |= bit << 55;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 56);
    ooctet |= bit << 56;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 57);
    ooctet |= bit << 57;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 58);
    ooctet |= bit << 58;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 59);
    ooctet |= bit << 59;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 60);
    ooctet |= bit << 60;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 61);
    ooctet |= bit << 61;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 62);
    ooctet |= bit << 62;
    bit = bitmap_not_checked_getbit(bits, currbitpos + 63);
    ooctet |= bit << 63;
    *dest = bitmap_bswap64(ooctet);
    if (rev_it)
        *dest = ooctet;

    gotten = 64;

out:
    bits = NULL;
    dest = NULL;
    return gotten;
}

size_t bitmap_getn(int *bits,
                   size_t octetlen,
                   int *dest,
                   size_t currbitpos,
                   size_t nbitlen,
                   bool rev_it)
{
    size_t gotten = 0;

    if (bits == NULL || dest == NULL)
        goto out;

    if ((currbitpos + nbitlen) > (octetlen << 3))
        goto out;

    for (gotten = 0; gotten < nbitlen; gotten++) {
        unsigned int bit = bitmap_not_checked_getbit(bits,
                                                     currbitpos + gotten);
        if (bit)
            bitmap_not_checked_setbit(dest, gotten);
        else
            bitmap_not_checked_clearbit(dest, gotten);
    }

out:
    bits = NULL;
    dest = NULL;
    return gotten;
}
