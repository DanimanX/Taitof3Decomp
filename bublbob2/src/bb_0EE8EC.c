/* ROM 0x0EE8EC: expand one tile block (8 longs per row) into the line RAM at
 * 0x61E000 + (row << 5). Each 4-bit nibble of the source (A6+0xC) is a pixel
 * index; a nibble of 0 is replaced by the next nibble of the mask block
 * (A6+0x14), consumed LSB-first, one per source nibble. A6+0x10 = number of
 * rows, A6+0x12 = line RAM row. A0 (source cursor) and D0 survive.
 * Fixed: the movem.l d1-d5/d7/a1-a2 save was written in reverse order at
 * SP-32..SP-4 without moving SP; D1 now lands at SP-32 and A2 at SP-4. */
#include "bb_auto.h"

#define LO(x)      ((uint16_t)(x))
#define SETB(r, b) ((r) = ((r) & 0xFFFFFF00u) | (uint8_t)(b))

int Bb_0EE8EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[8];
    uint32_t a0, a1, a2, d0, d1, d2, d3, d4, d5, d7;
    int i;

    sv[0] = r->d[1]; sv[1] = r->d[2]; sv[2] = r->d[3]; sv[3] = r->d[4];
    sv[4] = r->d[5]; sv[5] = r->d[7]; sv[6] = r->a[1]; sv[7] = r->a[2]; /* 0x0EE8EC movem.l */
    r->a[7] -= 32u;
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    a0 = rd32(m, r->a[6] + 0x0Cu);                        /* 0x0EE8F0 movea.l $c(a6),a0 */
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; d7 = r->d[7];
    a1 = r->a[1]; a2 = r->a[2];

    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[6] + 0x12u); /* 0x0EE8F4 move.w */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[6] + 0x10u); /* 0x0EE8F8 move.w */
    d0 = set_word(d0, (uint16_t)(LO(d0) << 5));                 /* 0x0EE8FC lsl.w #5 */
    d1 = set_word(d1, (uint16_t)(LO(d1) - 1u));                 /* 0x0EE8FE subq.w #1 */
    a1 = 0x61E000u;                                        /* 0x0EE900 movea.l */
    a1 = (a1 + (uint32_t)(int32_t)(int16_t)LO(d0)) & 0xFFFFFFFFu; /* 0x0EE906 adda.w */

    for (;;) {
        a2 = rd32(m, r->a[6] + 0x14u);                     /* 0x0EE908 movea.l $14(a6),a2 */
        d2 = 7u;                                           /* 0x0EE90C moveq #7,d2 */
        do {
            d0 = rd32(m, a0); a0 += 4u;                    /* 0x0EE90E move.l (a0)+,d0 */
            d3 = rd32(m, a2); a2 += 4u;                    /* 0x0EE910 move.l (a2)+,d3 */
            d7 = 7u;                                       /* 0x0EE912 moveq #7,d7 */
            do {
                SETB(d4, (uint8_t)d0);                     /* 0x0EE914 move.b d0,d4 */
                SETB(d4, (uint8_t)(d4 & 0x0Fu));           /* 0x0EE916 andi.b #$f,d4 */
                if ((d4 & 0xFFu) != 0u) {                  /* 0x0EE91A bne $ee928 */
                    /* source nibble is kept */
                } else {
                    d5 = d3;                               /* 0x0EE91C move.l d3,d5 */
                    SETB(d5, (uint8_t)(d5 & 0x0Fu));       /* 0x0EE91E andi.b #$f,d5 */
                    SETB(d0, (uint8_t)(d0 & 0xF0u));       /* 0x0EE922 andi.b #$f0,d0 */
                    SETB(d0, (uint8_t)((d0 & 0xFFu) | (d5 & 0xFFu))); /* 0x0EE926 or.b d5,d0 */
                }
                d0 = (d0 >> 4) | (d0 << 28);               /* 0x0EE928 ror.l #4,d0 */
                d3 = (d3 >> 4) | (d3 << 28);               /* 0x0EE92A ror.l #4,d3 */
                d7 = set_word(d7, (uint16_t)(LO(d7) - 1u));
                if (LO(d7) == 0xFFFFu) break;              /* 0x0EE92C dbra d7 */
            } while (1);
            wr32(m, a1, d0); a1 += 4u;                     /* 0x0EE930 move.l d0,(a1)+ */
            d2 = set_word(d2, (uint16_t)(LO(d2) - 1u));
        } while (LO(d2) != 0xFFFFu);                       /* 0x0EE932 dbra d2 */
        d1 = set_word(d1, (uint16_t)(LO(d1) - 1u));
        if (LO(d1) == 0xFFFFu) break;                      /* 0x0EE936 dbra d1 */
    }

    r->d[1] = rd32(m, r->a[7] + 0u); r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u); r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u); r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u); r->a[2] = rd32(m, r->a[7] + 28u); /* 0x0EE93A movem.l */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 32u;
    r->a[7] += 4u;                                         /* 0x0EE93E rts */
    return 0;
}
