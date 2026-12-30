/* ROM 0x097964: start 3 palette fade-out-to-black slots for stage-select descriptors at A5+0x3092 using shift D0.w. */
#include "pb_auto.h"

int Pb_097964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a4 = r->a[5] + 0x3092u;
    int16_t d7w = 2;
    uint16_t d1w = (uint16_t)r->d[0];
    int rc;

    r->a[7] = save_sp;                              /* 0x097964 movem.l d0-d1/d7/a0/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[4]);

    r->d[1] = set_word(r->d[1], d1w);               /* 0x097968 move.w d0, d1 */
    r->a[4] = a4;                                   /* 0x09796A lea.l $3092(a5), a4 */

    do {
        uint16_t d0w = rd16(m, a4 + 6u);            /* 0x097972 move.w $6(a4), d0 */
        uint32_t a0 = rd32(m, a4 + 0x0Au);          /* 0x097976 movea.l $a(a4), a0 */

        r->d[7] = set_word(r->d[7], (uint16_t)d7w); /* 0x09796E / 0x097998 */
        r->d[0] = set_word(r->d[0], d0w);
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x09797A movea.l (a0, d0.w * 4), a0 */
        r->a[0] = a0;

        push_word(m, r, 0x0010u);                   /* 0x09797E move.w #$10, -(a7) */
        push_word(m, r, d1w);                       /* 0x097982 move.w d1, -(a7) */
        push_word(m, r, rd16(m, a4 + 8u));          /* 0x097984 move.w $8(a4), -(a7) */
        push_long(m, r, a0);                        /* 0x097988 move.l a0, -(a7) */
        push_long(m, r, 0x00097990u);               /* 0x09798A jsr $3020.l */
        if ((rc = Pb_003020(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x097990 lea.l $a(a7), a7 */
        a4 += 0x0Eu;                                /* 0x097994 lea.l $e(a4), a4 */
        r->a[4] = a4;
        d7w--;                                      /* 0x097998 dbra d7, $97972 */
    } while (d7w >= 0);

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09799C movem.l (a7)+, d0-d1/d7/a0/a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0979A0 rts */
    return 0;
}
