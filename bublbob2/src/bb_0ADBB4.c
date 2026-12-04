/* ROM 0x0ADBB4: closing state of the round-clear burst: while the flag byte
 * A5+0x6CE4 is clear, wait for the word timer at A4+0x26; once it underflows
 * ask the round-clear sequence to end (A5+0x102 = 0x12, A5+0x1F6 = 1, bit 0
 * of A5+0x6A61). Either way the object's first long is cleared (free slot). */
#include "bb_auto.h"

int Bb_0ADBB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd8(m, a5 + 0x6CE4u) != 0u)             /* 0x0ADBB4 tst.b ; 0x0ADBB8 bne.w */
        goto release;
    if (rd16(m, a4 + 0x26u) != 0u) {            /* 0x0ADBBC subq.w ; 0x0ADBC0 bcs */
        wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) - 1u));
        r->a[7] += 4u;                          /* 0x0ADBC2 rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, 0xFFFFu);               /* 0x0ADBBC subq.w on 0 */
    wr16(m, a5 + 0x102u, 0x0012u);              /* 0x0ADBC4 */
    wr8(m, a5 + 0x1F6u, 1u);                    /* 0x0ADBCA */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0ADBD0 bset.b #0 */
release:
    wr32(m, a4, 0u);                            /* 0x0ADBD6 clr.l (a4) */
    r->a[7] += 4u;                              /* 0x0ADBD8 rts */
    return 0;
}
