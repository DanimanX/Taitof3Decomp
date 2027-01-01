/* ROM 0x091ACC: draw 10 tilemap strips at 0x610700..0x610748 from 0x0303CA via Pb_0053A0 and advance state (a6) to 0x00091C14. */
#include "pb_auto.h"

static int draw_col_091ACC(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* move.w #$24, -(a7) */
    push_long(m, r, dst);                           /* pea.l dst */
    push_long(m, r, 0x000303CAu);                   /* move.l #$303ca, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $53a0.l */
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* lea.l $10(a7), a7 */
    return 0;
}

int Pb_091ACC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i;
    int rc;

    for (i = 0u; i < 10u; i++) {
        rc = draw_col_091ACC(m, r, 0x00610700u + i * 8u, 0x00091AE8u + i * 0x20u); /* 0x091ACC..0x091C08 */
        if (rc < 0) {
            return rc;
        }
    }

    wr32(m, r->a[6], 0x00091C14u);                  /* 0x091C0C move.l #$91c14, (a6) */
    r->a[7] += 4u;                                  /* 0x091C12 rts */
    return 0;
}
