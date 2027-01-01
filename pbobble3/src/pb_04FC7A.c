/* partial 0x04FC7A: queue 20 tilemap strips at 0x613000..0x61304C from 0x16B61A..0x16B6B2 via Pb_005430. */
#include "pb_auto.h"

int Pb_04FC7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i;
    int rc;

    for (i = 0u; i < 20u; i++) {                    /* 0x04FC7A..0x04FEF6 */
        uint32_t base = 0x0004FC7Au + i * 0x20u;
        uint32_t dst = 0x00613000u + i * 4u;
        uint32_t src = 0x0016B61Au + i * 8u;
        uint32_t ret = base + 0x1Cu;

        push_word(m, r, 0x0000u);                   /* 0x04FC7A+i*0x20+0x00 clr.w -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x04FC7A+i*0x20+0x02 clr.w -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x04FC7A+i*0x20+0x04 clr.w -(a7) */
        push_word(m, r, 0x0024u);                   /* 0x04FC7A+i*0x20+0x06 move.w #$24, -(a7) */
        push_long(m, r, dst);                       /* 0x04FC7A+i*0x20+0x0A pea.l $613000+i*4 */
        push_long(m, r, src);                       /* 0x04FC7A+i*0x20+0x10 move.l #$16b61a+i*8, -(a7) */
        push_long(m, r, ret);                       /* 0x04FC7A+i*0x20+0x16 jsr $5430.l */
        rc = Pb_005430(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x04FC7A+i*0x20+0x1C lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x04FEFA rts */
    return 0;
}
