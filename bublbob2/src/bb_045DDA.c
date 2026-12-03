/* ROM 0x045DDA: append (word, word, long, long, 0) records from stack arg A0
 * into the 16-entry palette/effect queue at A5+0x20D6 (count at A5+0x20D4)
 * until a 0 word terminator; returns via rtd #4 (SP += 8). */
#include "bb_auto.h"

int Bb_045DDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint16_t d0 = rd16(m, a5 + 0x20D4u);

    r->a[7] = sp - 12u;                        /* 0x045DDA movem.l d0/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    wr32(m, r->a[7] + 8u, sv_a1);

    if (((uint16_t)(d0 - 0x10u) & 0x8000u) != 0u) { /* 0x045DE2-0x045DE6 cmpi.w #$10,d0 ; bpl */
        uint32_t a0 = rd32(m, sp + 4u);        /* 0x045DE8 movea.l $10(a7),a0 */
        uint32_t a1 = a5 + 0x20D6u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d0 << 4); /* 0x045DEC-0x045DEE */

        for (;;) {                             /* 0x045DF4..0x045E0A */
            uint16_t w = rd16(m, a0);
            a0 += 2u;
            if (w == 0u)                       /* 0x045DF6 beq $45e0c */
                break;
            wr16(m, a1, w);                    /* 0x045DF8 */
            a1 += 2u;
            wr16(m, a1, rd16(m, a0));          /* 0x045DFA */
            a0 += 2u; a1 += 2u;
            wr32(m, a1, rd32(m, a0));          /* 0x045DFC */
            a0 += 4u; a1 += 4u;
            wr32(m, a1, rd32(m, a0));          /* 0x045DFE */
            a0 += 4u; a1 += 4u;
            wr32(m, a1, 0u);                   /* 0x045E00 */
            a1 += 4u;
            wr16(m, a5 + 0x20D4u, (uint16_t)(rd16(m, a5 + 0x20D4u) + 1u)); /* 0x045E06 */
        }
    }

    r->d[0] = sv_d0;                           /* 0x045E0C movem.l (a7)+,d0/a0-a1 */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 8u;                         /* 0x045E10 rtd #$4 */
    return 0;
}
