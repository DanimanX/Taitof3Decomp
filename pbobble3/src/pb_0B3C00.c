/* ROM 0x0B3C00: check bubble object A1 against point (D2, D3) via 320px ROM hit-tables and flag collision on A0. */
#include "pb_auto.h"

int Pb_0B3C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 36u;
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4, d5, d1;

    r->a[7] = save_sp;                              /* 0x0B3C00 movem.l d0-d5/a1-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, d2);
    wr32(m, save_sp + 12u, d3);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, a1);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);

    if ((rd8(m, a1) & 0x80u) == 0u) {               /* 0x0B3C04..0x0B3C08 */
        goto done;
    }
    if (rd8(m, a1 + 2u) == 0u || rd8(m, a1 + 2u) == 0xFFu) { /* 0x0B3C0C..0x0B3C1C */
        goto done;
    }

    d4 = (uint32_t)(int32_t)(int16_t)(rd16(m, a1 + 0x0Cu) + 8u); /* 0x0B3C20..0x0B3C2C */
    d5 = (uint32_t)(int32_t)(int16_t)(rd16(m, a1 + 0x0Eu) + 7u); /* 0x0B3C26..0x0B3C2E */

    if (d4 == d2) {                                 /* 0x0B3C30..0x0B3C4A */
        d4 = 0u;
        wr8(m, 0x0041F82Au, 0u);
    } else if (d4 > d2) {
        d4 -= d2;
        wr8(m, 0x0041F82Au, 0u);
    } else {
        wr8(m, 0x0041F82Au, 1u);
        d4 = d2 - d4;
    }

    if (d5 == d3) {                                 /* 0x0B3C50..0x0B3C6A */
        d5 = 0u;
        wr8(m, 0x0041F82Bu, 0u);
    } else if (d5 > d3) {
        d5 -= d3;
        wr8(m, 0x0041F82Bu, 0u);
    } else {
        wr8(m, 0x0041F82Bu, 1u);
        d5 = d3 - d5;
    }

    wr16(m, 0x0041F7AEu, (uint16_t)d4);             /* 0x0B3C70 */
    wr16(m, 0x0041F7B0u, (uint16_t)d5);             /* 0x0B3C76 */

    d1 = d5 << 6;                                   /* 0x0B3C7C..0x0B3C84 d5*320 + d4 */
    d5 = (d5 << 8) + d1 + d4;
    d4 = (d4 & 0xFFFFFF00u) | (uint32_t)rd8(m, 0x00104DC4u + d5); /* 0x0B3C86..0x0B3C8C */
    d5 = rd32(m, 0x000E09C4u + d5 * 2u);            /* 0x0B3C90..0x0B3C96 move.l (a2, d5.l*2), d5 */

    if ((uint16_t)d5 <= 0x000Eu) {                  /* 0x0B3C9A..0x0B3CA6 cmpi.w #$e, d5 */
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x01u));  /* 0x0B3CAA bset.b #$0, (a0) */
        wr32(m, 0x0041F680u, a1);                   /* 0x0B3CAE */
        wr16(m, 0x0041F78Cu, (uint16_t)d5);         /* 0x0B3CB4 */
        wr8(m, 0x0041F824u, (uint8_t)d4);           /* 0x0B3CBA */
    }

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B3CC0 movem.l (a7)+, d0-d5/a1-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[7] = sp + 4u;                              /* 0x0B3CC4 rts */
    return 0;
}
