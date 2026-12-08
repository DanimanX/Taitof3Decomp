/* ROM 0x021A8C: like 0x01D9F0 but with D0 = (A5-0x2954<<6) added to the
 * A4+0x40 step: D0 = A4+0x44 - (A5-0x2960) is kept in A4+0x10 and /256+0x100
 * in A4+0x28; A5-0x2954 is zeroed across a 0x12D4C call, then its <<6 goes
 * into A4+0x40 and A4+0x38, whose high word also feeds A4+0x34/+0x18 and its
 * doubled negation A4+0x22. */
#include "gl_auto.h"

int Gl_021A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = rd32(m, r->a[4] + 0x44u) - rd32(m, a5 - 0x2960u); /* 0x021A8C..0x021A90 */
    wr32(m, r->a[4] + 0x10u, d0);                  /* 0x021A94 move.l d0,$10(a4) */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x021A98 asr.l #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 0x0100u);
    r->d[0] = d0;                                  /* 0x021A9A addi.w #$100,d0 */
    wr16(m, r->a[4] + 0x28u, d0 & 0xFFFFu);        /* 0x021A9E move.w d0,$28(a4) */

    push_long(m, r, rd32(m, a5 - 0x2954u));        /* 0x021AA2 move.l -$2954(a5),-(a7) */
    wr32(m, a5 - 0x2954u, 0u);                     /* 0x021AA6 clr.l -$2954(a5) */
    push_long(m, r, 0x021AB0u);                    /* 0x021AAA jsr $12d4c.l */
    Gl_012D4C(m, r);
    wr32(m, a5 - 0x2954u, rd32(m, r->a[7]));       /* 0x021AB0 move.l (a7)+,-$2954(a5) */
    r->a[7] += 4u;

    d0 = rd32(m, a5 - 0x2954u) << 6;               /* 0x021AB4..0x021AB8 asl.l #$6,d0 */
    r->d[0] = d0;
    d1 = rd32(m, r->a[4] + 0x40u) + d0;            /* 0x021ABA..0x021ABE */
    wr32(m, r->a[4] + 0x40u, d1);                  /* 0x021AC0 move.l d1,$40(a4) */
    r->d[1] = d1;
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + d1);
                                                   /* 0x021AC4 add.l d1,$38(a4) */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x021AC8 swap d1 */
    r->d[1] = d1;
    wr16(m, r->a[4] + 0x34u, d1 & 0xFFFFu);        /* 0x021ACA */
    wr16(m, r->a[4] + 0x18u, d1 & 0xFFFFu);        /* 0x021ACE */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x021AD2 swap d1 */
    d1 += d1;                                      /* 0x021AD4 add.l d1,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x021AD6 swap d1 */
    r->d[1] = d1;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (d1 & 0xFFFFu));
    r->d[1] = d1;                                  /* 0x021AD8 neg.w d1 */
    wr16(m, r->a[4] + 0x22u, d1 & 0xFFFFu);        /* 0x021ADA */
    r->a[7] = sp + 4u;                             /* 0x021ADE rts */
    return 0;
}
