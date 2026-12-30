/* ROM 0x002D7E: flush queued palette-RAM transfers from 0x4130C0 to 0x440000 when state A5-0x235E is 2. */
#include "pb_auto.h"

int Pb_002D7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x235Eu);           /* 0x002D7E move.w -$235e(a5), d0 */

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                /* 0x002D82 jmp $2d86(pc, d0.w) */
        r->a[7] += 4u;                              /* 0x002D86 rts */
        return 0;
    }
    if (d0w != 2u) {
        return -1;
    }

    {
        uint32_t a0 = 0x00440000u;                  /* 0x002D88 lea.l $440000.l, a0 */
        uint32_t a2 = 0x004130C0u;                  /* 0x002D92 lea.l $4130c0.l, a2 */
        uint32_t a3 = r->a[3];
        uint16_t d1w = (uint16_t)r->d[1];
        uint16_t d2w = (uint16_t)r->d[2];
        uint16_t d3w;

        wr16(m, a5 - 0x235Eu, 0u);                  /* 0x002D8E clr.w -$235e(a5) */
        d3w = (uint16_t)(rd16(m, a5 - 0x2360u) - 1u); /* 0x002D98..0x002D9C move.w -$2360(a5), d3 ; subq.w #$1, d3 */

        do {
            d2w = rd16(m, a2);                      /* 0x002D9E move.w (a2), d2 */
            a3 = rd32(m, a2 + 2u);                  /* 0x002DA0 movea.l $2(a2), a3 */
            d1w = rd16(m, a2 + 6u);                 /* 0x002DA4 move.w $6(a2), d1 */
            d2w = (uint16_t)(d2w - 1u);             /* 0x002DA8 subq.w #$1, d2 */
            do {
                wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d1w, rd32(m, a3)); /* 0x002DAA move.l (a3)+, (a0, d1.w) */
                a3 += 4u;
                d1w = (uint16_t)(d1w + 4u);         /* 0x002DAE addq.w #$4, d1 */
                d2w = (uint16_t)(d2w - 1u);         /* 0x002DB0 dbra d2, $2daa */
            } while (d2w != 0xFFFFu);
            a2 += 8u;                               /* 0x002DB4 lea.l $8(a2), a2 */
            d3w = (uint16_t)(d3w - 1u);             /* 0x002DB8 dbra d3, $2d9e */
        } while (d3w != 0xFFFFu);

        wr16(m, a5 - 0x2360u, 0u);                  /* 0x002DBC clr.w -$2360(a5) */

        r->a[0] = a0;
        r->a[2] = a2;
        r->a[3] = a3;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;                              /* 0x002DC0 rts */
        return 0;
    }
}
