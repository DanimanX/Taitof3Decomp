/* ROM 0x01D9F0: advance an object's two scroll positions: D0 = A4+0x44 minus
 * the shared origin at A5-0x2960 (kept in A4+0x10, /256 + 0x100 into A4+0x28),
 * then with A5-0x2954 zeroed during a 0x12D4C call, step A4+0x40 by
 * (origin<<16)/ ((A4+0x44>>8)+0x100) and add the result into A4+0x38, whose
 * high word also lands in A4+0x34/+0x18 and its negation in A4+0x22. */
#include "gl_auto.h"

int Gl_01D9F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = rd32(m, r->a[4] + 0x44u) - rd32(m, a5 - 0x2960u); /* 0x01D9F0..0x01D9F4 */
    wr32(m, r->a[4] + 0x10u, d0);                  /* 0x01D9F8 move.l d0,$10(a4) */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x01D9FC asr.l #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 0x0100u);
    r->d[0] = d0;                                  /* 0x01D9FE addi.w #$100,d0 */
    wr16(m, r->a[4] + 0x28u, d0 & 0xFFFFu);        /* 0x01DA02 move.w d0,$28(a4) */

    push_long(m, r, rd32(m, a5 - 0x2954u));        /* 0x01DA06 move.l -$2954(a5),-(a7) */
    wr32(m, a5 - 0x2954u, 0u);                     /* 0x01DA0A clr.l -$2954(a5) */
    push_long(m, r, 0x01DA14u);                    /* 0x01DA0E jsr $12d4c.l */
    Gl_012D4C(m, r);
    wr32(m, a5 - 0x2954u, rd32(m, r->a[7]));       /* 0x01DA14 move.l (a7)+,-$2954(a5) */
    r->a[7] += 4u;

    d0 = rd32(m, a5 - 0x2954u);                    /* 0x01DA18 move.l -$2954(a5),d0 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x01DA1C swap d0 */
    d0 &= 0xFFFF0000u;                             /* 0x01DA1E clr.w d0 */
    d1 = rd32(m, r->a[4] + 0x44u);                 /* 0x01DA20 move.l $44(a4),d1 */
    d1 = (uint32_t)((int32_t)d1 >> 8);             /* 0x01DA24 asr.l #$8,d1 */
    d1 += 0x00000100u;                             /* 0x01DA26 addi.l #$100,d1 */
    r->d[1] = d1;
    if (d1 != 0u)                                  /* 0x01DA2C divs.l d1,d0 */
        d0 = (uint32_t)((int32_t)d0 / (int32_t)d1);
    r->d[0] = d0;

    d1 = rd32(m, r->a[4] + 0x40u) + d0;            /* 0x01DA30..0x01DA34 */
    wr32(m, r->a[4] + 0x40u, d1);                  /* 0x01DA36 move.l d1,$40(a4) */
    r->d[1] = d1;
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + d1);
                                                   /* 0x01DA3A add.l d1,$38(a4) */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x01DA3E swap d1 */
    r->d[1] = d1;
    wr16(m, r->a[4] + 0x34u, d1 & 0xFFFFu);        /* 0x01DA40 */
    wr16(m, r->a[4] + 0x18u, d1 & 0xFFFFu);        /* 0x01DA44 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (d1 & 0xFFFFu));
    r->d[1] = d1;                                  /* 0x01DA48 neg.w d1 */
    wr16(m, r->a[4] + 0x22u, d1 & 0xFFFFu);        /* 0x01DA4A move.w d1,$22(a4) */
    r->a[7] = sp + 4u;                             /* 0x01DA4E rts */
    return 0;
}
