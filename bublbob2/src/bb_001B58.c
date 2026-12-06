/* ROM 0x001B58: expand a 36x26 raw tile-type map at SP+8 into a 40x26
 * padded block-map buffer at SP+4, wrapping each row with 0x01,0x01 borders
 * and mapping tile IDs through the 8-byte lookup table at 0x001B9A/0x001BA2.
 * Fix: write the entry movem.l d0-d2/a0-a2,-(a7) save (24 bytes below SP). */
#include "bb_auto.h"

int Bb_001B58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];

    r->a[7] = sp - 24u;                        /* 0x001B58 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] +  0u, sv_d0);
    wr32(m, r->a[7] +  4u, sv_d1);
    wr32(m, r->a[7] +  8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_a0);
    wr32(m, r->a[7] + 16u, sv_a1);
    wr32(m, r->a[7] + 20u, sv_a2);
    r->a[7] = sp;
    uint32_t a0 = rd32(m, sp + 0x08u);         /* 0x001B5C movea.l $20(a7),a0 */
    uint32_t a1 = rd32(m, sp + 0x04u);         /* 0x001B60 movea.l $1c(a7),a1 */
    int16_t idx = (rd16(m, 0x00001B98u) == 0u) ? -1 : 0; /* 0x001B64-0x001B6C tst.w; seq; ext.w */
    uint32_t a2 = 0x00001BA2u + (uint32_t)(int32_t)idx * 8u; /* 0x001B6E lea $1ba2(pc,d0.w*8),a2 */
    int r2;

    for (r2 = 0; r2 < 26; r2++) {              /* 0x001B72 move.w #$19,d2 .. dbra d2 */
        int c0;
        wr16(m, a1, 0x0101u);                  /* 0x001B76 move.w #$101,(a1)+ */
        a1 += 2u;
        for (c0 = 0; c0 < 36; c0++) {          /* 0x001B7A move.w #$23,d0 .. dbra d0 */
            uint16_t d1 = rd8(m, a0++);        /* 0x001B7E-0x001B80 move.b (a0)+,d1 */
            wr8(m, a1++, rd8(m, a2 + d1));     /* 0x001B82 move.b (a2,d1.w),(a1)+ */
        }
        wr16(m, a1, 0x0101u);                  /* 0x001B8A move.w #$101,(a1)+ */
        a1 += 2u;
    }

    r->d[0] = sv_d0;                           /* 0x001B92 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                         /* 0x001B96 rts */
    return 0;
}
