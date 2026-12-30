/* ROM 0x064CFC: scan A5-0x0632 entry list of count (A5-0x0636)+1 comparing type and relative coordinates against A4; returns D0.w=0x7FFF if empty. */
#include "pb_auto.h"

int Pb_064CFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d5w;

    r->a[7] = save_sp;                              /* 0x064CFC movem.l d2-d5, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);

    d5w = rd16(m, a5 - 0x0636u);                    /* 0x064D00 move.w -$636(a5), d5 */
    if ((int16_t)d5w < 0) {                         /* 0x064D04 blt.b $64d40 */
        r->d[0] = set_word(r->d[0], 0x7FFFu);       /* 0x064D40 move.w #$7fff, d0 */
        r->d[2] = rd32(m, save_sp + 0u);            /* 0x064D44 movem.l (a7)+, d2-d5 */
        r->d[3] = rd32(m, save_sp + 4u);
        r->d[4] = rd32(m, save_sp + 8u);
        r->d[5] = rd32(m, save_sp + 12u);
        r->a[7] = sp + 4u;                          /* 0x064D48 rts */
        return 0;
    }

    a0 = a5 - 0x0632u;                              /* 0x064D06 lea.l -$632(a5), a0 */
    for (;;) {
        a1 = rd32(m, a0);                           /* 0x064D0A movea.l (a0)+, a1 */
        a0 += 4u;
        d0w = rd16(m, a4 + 0xACu);                  /* 0x064D0C move.w $ac(a4), d0 */
        d1w = (uint16_t)(int16_t)(int8_t)rd8(m, a1 + 1u); /* 0x064D10..0x064D14 move.b $1(a1), d1 ; ext.w d1 */
        d0w ^= d1w;                                 /* 0x064D16 eor.w d1, d0 */
        if (d0w != 0u) {                            /* 0x064D18 beq.b $64d36 */
            uint16_t ref_x = rd16(m, a4 + 0x46u);
            uint16_t ref_y = rd16(m, a4 + 0x4Au);
            uint16_t diff0, diff1;
            int n0, v0, n1, v1;

            d0w = rd16(m, a1 + 0x08u);              /* 0x064D1A move.w $8(a1), d0 */
            d1w = rd16(m, a1 + 0x0Cu);              /* 0x064D1E move.w $c(a1), d1 */

            diff0 = (uint16_t)(d0w - ref_x);        /* 0x064D22 sub.w $46(a4), d0 */
            n0 = (diff0 & 0x8000u) != 0u;
            v0 = (((d0w ^ ref_x) & (d0w ^ diff0)) & 0x8000u) != 0u;
            d0w = (n0 == v0) ? diff0 : (uint16_t)(-(int16_t)diff0); /* 0x064D26..0x064D28 bge.b $64d2a ; neg.w d0 */

            diff1 = (uint16_t)(d1w - ref_y);        /* 0x064D2A sub.w $4a(a4), d1 */
            n1 = (diff1 & 0x8000u) != 0u;
            v1 = (((d1w ^ ref_y) & (d1w ^ diff1)) & 0x8000u) != 0u;
            if (diff1 != 0u && n1 == v1) {          /* 0x064D2E..0x064D30 ble.b $64d34 ; move.w #$8000, d1 */
                diff1 = 0x8000u;
            }
            d1w = (uint16_t)(-(int16_t)diff1);      /* 0x064D34 neg.w d1 */
        }

        if (d5w == 0u) {                            /* 0x064D36 dbra d5, $64d0a */
            break;
        }
        d5w--;
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x064D3A movem.l (a7)+, d2-d5 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x064D3E rts */
    return 0;
}
