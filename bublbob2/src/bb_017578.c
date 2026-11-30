/* ROM 0x017578: clear object tables: SP+4 points to a list of (table long,
 * stride word, count word) entries ended by a null table; every record gets
 * its first long and byte +0xF cleared. All registers are saved. */
#include "bb_auto.h"

int Bb_017578(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7] + 4u), a0;   /* 0x01757C movea.l $18(a7),a1 */
    uint32_t sp = r->a[7] - 20u;

    wr32(m, sp, r->d[0]); wr32(m, sp + 4u, r->d[1]); wr32(m, sp + 8u, r->d[2]); /* 0x017578 movem.l */
    wr32(m, sp + 12u, r->a[0]); wr32(m, sp + 16u, r->a[1]);
    for (;;) {
        uint16_t st, n;

        a0 = rd32(m, a1); a1 += 4u;            /* 0x017580 */
        if (a0 == 0u)                          /* 0x017582 */
            break;
        st = rd16(m, a1); n = rd16(m, a1 + 2u); a1 += 4u; /* 0x01758A-0x01758C */
        n = (uint16_t)(n - 1u);                /* 0x01758E */
        do {
            wr32(m, a0, 0u);                   /* 0x017590 */
            wr8(m, a0 + 0x0Fu, 0u);            /* 0x017596 */
            a0 += (uint32_t)(int32_t)(int16_t)st; /* 0x01759C */
        } while (n-- != 0u);                   /* 0x0175A0 dbra */
    }
    r->a[7] += 4u;                             /* 0x0175A6 movem.l (a7)+ ; rts */
    return 0;
}
