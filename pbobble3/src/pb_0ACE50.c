/* ROM 0x0ACE50: update player 0x41F7B4 from A0+0x1A and run Pb_0ACEB6 (mode 2) on active type-0x20 burst objects in A3. */
#include "pb_auto.h"

int Pb_0ACE50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint16_t d0w;
    int rc;

    r->a[7] -= 20u;                                 /* 0x0ACE50 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);
    save_sp = r->a[7];

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ACE54 move.w $1a(a0),$41f7b4.l */
    r->a[0] = r->a[3];                              /* 0x0ACE5C movea.l a3,a0 */
    d0w = rd16(m, 0x0041F7B2u);                     /* 0x0ACE5E move.w $41f7b2.l,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                /* 0x0ACE64 beq.w $aceb0 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0ACE68 subi.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        for (;;) {
            r->a[7] -= 8u;                          /* 0x0ACE6C movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);

            if ((rd8(m, r->a[0]) & 0x80u) != 0u &&  /* 0x0ACE70..0x0ACE74 */
                rd8(m, r->a[0] + 2u) == 0x20u) {    /* 0x0ACE78..0x0ACE7E */
                uint16_t mode = rd16(m, 0x0041F76Eu);
                if (mode == 0u || mode == 1u || rd8(m, r->a[0] + 5u) != 0u) { /* 0x0ACE80..0x0ACE98 */
                    r->d[2] = set_word(r->d[2], 2u); /* 0x0ACE9A move.w #$2,d2 */
                    push_long(m, r, 0x000ACEA2u);   /* 0x0ACE9E bsr.w $aceb6 */
                    rc = Pb_0ACEB6(m, r);
                    if (rc < 0) {
                        return rc;
                    }
                }
            }

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0ACEA2 movem.l (a7)+,d0/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                       /* 0x0ACEA6 adda.l #$10,a0 */

            d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0ACEAC dbra d0,$ace6c */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0xFFFFu) {
                break;
            }
        }
    }

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0ACEB0 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u;
    r->a[7] += 4u;                                  /* 0x0ACEB4 rts */
    return 0;
}
