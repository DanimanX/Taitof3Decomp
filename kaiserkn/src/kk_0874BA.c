/* ROM 0x0874BA: tick 4-byte script entry at *(uint32_t *)A2 with countdown at A2+4 and relative loop jump on negative tag. */
#include "kk_auto.h"

int Kk_0874BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    for (;;) {
        uint16_t cnt = (uint16_t)(rd16(m, a2 + 4u) - 1u); /* 0x0874BA subq.w #$1, $4(a2) */
        wr16(m, a2 + 4u, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x0874BE bmi.b $874c6 */
            r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2))); /* 0x0874C0 move.w ([a2]), d0 */
            r->a[7] += 4u;                          /* 0x0874C4 rts */
            return 0;
        }

        uint32_t a0 = rd32(m, a2) + 4u;             /* 0x0874C6..0x0874C8 movea.l (a2), a0 ; addq.l #$4, a0 */
        int16_t tag = (int16_t)rd16(m, a0);         /* 0x0874CA tst.w (a0) */
        if (tag < 0) {                              /* 0x0874CC bmi.b $874d8 */
            r->d[0] = set_word(r->d[0], (uint16_t)tag); /* 0x0874D8 move.w (a0), d0 */
            a0 = (uint32_t)((int32_t)a0 + (int32_t)tag * 4); /* 0x0874DA lea.l (a0, d0.w * 4), a0 */
            wr32(m, a2, a0);                        /* 0x0874DE move.l a0, (a2) */
            wr16(m, a2 + 4u, rd16(m, a0 + 2u));     /* 0x0874E0 move.w $2(a0), $4(a2) ; 0x0874E6 bra.b $874ba */
        } else {
            wr32(m, a2, a0);                        /* 0x0874CE move.l a0, (a2) */
            wr16(m, a2 + 4u, rd16(m, a0 + 2u));     /* 0x0874D0 move.w $2(a0), $4(a2) ; 0x0874D6 bra.b $874ba */
        }
        r->a[0] = a0;
    }
}
