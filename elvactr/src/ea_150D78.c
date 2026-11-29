/* ROM 0x150D78: fill a 464-byte window with one repeated long. The word at
 * A5+0x1C36 gates it (nonzero = do nothing). Otherwise A0 = the long argument
 * at 8(A6) plus the signed word A5-0x7EC0 plus 0x1D0, and the word argument at
 * 0xC(A6) is replicated into a long (both halves) that 14 `movem.l d0-d7,-
 * (A0)` block stores plus one `movem.l d0-d3,-(A0)` write downwards: 464
 * bytes, leaving A0 at the low end. All D registers are saved and restored;
 * the stack args stay for the caller to pop. */
#include "ea_auto.h"

int Ea_150D78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a0 = r->a[0];
    uint32_t v;
    uint16_t w;
    int k, j;

    wr32(m, a6, r->a[6]);                          /* 150D78 link.w a6,#0 */
    /* 150D7C movem.l d0-d7,-(a7): D0 at the lowest of the 32 bytes */
    for (j = 0; j < 8; j++)
        wr32(m, a6 - 32u + 4u * (uint32_t)j, r->d[j]);

    if (rd16(m, r->a[5] + 0x1C36u) == 0) {         /* 150D80 tst.w / bne.w */
        a0 = rd32(m, a6 + 8u);                     /* 150D88 movea.l 8(a6),a0 */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EC0u); /* adda.w */
        w = rd16(m, a6 + 0x0Cu);                   /* 150D90 move.w c(a6),d0 */
        a0 += 0x01D0u;                             /* 150D94 lea.l 1d0(a0),a0 */
        /* 150D98..150D9C push the low word, swap, pop it back: the word ends up
         * in both halves of the long. */
        v = ((uint32_t)w << 16) | (uint32_t)w;
        for (k = 0; k < 14; k++) {                 /* 150DAC..150DE0 */
            a0 -= 32u;
            for (j = 0; j < 8; j++)                /* movem.l d0-d7,-(a0) */
                wr32(m, a0 + 4u * (uint32_t)j, v);
        }
        a0 -= 16u;                                 /* 150DE4 movem.l d0-d3,-(a0) */
        for (j = 0; j < 4; j++)
            wr32(m, a0 + 4u * (uint32_t)j, v);
        r->a[0] = a0;
    }

    /* 150DE8 movem.l (a7)+,d0-d7 ; 150DEC unlk a6 ; 150DEE rts */
    r->a[6] = rd32(m, a6);                         /* unlk restores A6 */
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
