/* ROM 0x0EF054: find the first free (zero) byte slot of object array
 * (A6+0x0C) & 3 (table 0x0EF0D0: 0x400E48/0x401948/0x404148/0x404B48, with
 * stride 0x0EF0C0 = 0x20/0x40/0x80/0x20 and count+1 0x0EF0C8 =
 * 0x58/0xA0/0x14/0x10), walking the stride while the bytes are non-zero.
 * A6-8 gets the free slot's address, or 0 when the whole array is busy
 * (the loop finishes with Z clear, so 0x0EF082 zeroes A0). */
#include "bb_auto.h"

int Bb_0EF054(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a6 = r->a[6], d0, d1;
    uint16_t idx;
    uint8_t b;

    r->a[7] -= 2u;                                     /* 0x0EF054 move.w d1,-(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[1]);

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu); /* 0x0EF056 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 3u));   /* 0x0EF05A */
    idx = (uint16_t)d0;
    a0 = rd32(m, 0x000EF0D0u + (uint32_t)idx * 4u);     /* 0x0EF05E */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x000EF0C0u + (uint32_t)idx * 2u); /* 0x0EF066 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x000EF0C8u + (uint32_t)idx * 2u);      /* 0x0EF06E */

    a0 -= (uint32_t)(int32_t)(int16_t)(uint16_t)d1;     /* 0x0EF076 suba.w d1,a0 */
    for (;;) {
        a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0EF078 adda.w d1,a0 */
        b = rd8(m, a0);                                 /* 0x0EF07A tst.b (a0) */
        if (b == 0u)                                    /* 0x0EF07C dbeq d0 */
            break;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }
    if (b != 0u)                                        /* 0x0EF080 beq.b */
        a0 = 0u;                                        /* 0x0EF082 suba.l a0,a0 */

    wr32(m, a6 - 0x8u, a0);                             /* 0x0EF084 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0EF088 move.w (a7)+,d1 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 6u;                                      /* 0x0EF08A rts */
    return 0;
}
