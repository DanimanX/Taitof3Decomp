/* ROM 0x006F8A: draw the 4 player switch label strings from table 0x006C34 to tile RAM 0x61C000 via Pb_005688 starting at (col=D1, row=D2). */
#include "pb_auto.h"

int Pb_006F8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;                    /* 0x006F8A movem.l d0-d2/a0, -(a7) */
    uint32_t a0 = 0x00006C34u;                      /* 0x006F8E lea.l $6c34(pc), a0 */

    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    r->a[7] = save_sp;

    for (;;) {
        uint16_t d1w = (uint16_t)r->d[1];
        uint16_t d2w = (uint16_t)r->d[2];
        uint32_t d1;

        r->a[7] -= 8u;                              /* 0x006F92 movem.l d1-d2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);

        push_word(m, r, 0x0008u);                   /* 0x006F96 move.w #$8, -(a7) */
        d2w = (uint16_t)(d2w << 7);                 /* 0x006F9A lsl.w #$7, d2 */
        d1w = (uint16_t)(d1w + d1w);                /* 0x006F9C add.w d1, d1 */
        d1w = (uint16_t)(d1w + d2w);                /* 0x006F9E add.w d2, d1 */
        d1 = (uint32_t)(int32_t)(int16_t)d1w + 0x0061C000u; /* 0x006FA0..0x006FA2 ext.l d1 ; addi.l #$61c000, d1 */
        r->d[1] = d1;
        r->d[2] = set_word(r->d[2], d2w);

        push_long(m, r, d1);                        /* 0x006FA8 move.l d1, -(a7) */
        push_long(m, r, rd32(m, a0 + 8u));          /* 0x006FAA move.l $8(a0), -(a7) */
        r->a[0] = a0;
        push_long(m, r, 0x00006FB4u);               /* 0x006FAE jsr $5688.l */
        if (Pb_005688(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x006FB4 lea.l $a(a7), a7 */

        r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x006FB8 movem.l (a7)+, d1-d2 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u)); /* 0x006FBC addq.w #$1, d2 */
        a0 += 0x0Cu;                                /* 0x006FBE lea.l $c(a0), a0 */
        if ((int32_t)rd32(m, a0 - 8u) < 0) {        /* 0x006FC2..0x006FC6 tst.l -$8(a0) ; bpl.b $6f92 */
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x006FC8 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x006FCC rts */
    return 0;
}
