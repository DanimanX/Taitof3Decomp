/* ROM 0x025BDE: initialise both player turret banks - clear the 0x026170
 * sprite block, reset the two A5 task slots (-0x34EC, -0x33EC) through
 * 0x02691A and seed their shot timers with 0xB4. This entry is a segment:
 * the capture stops at 0x025C58 (the jsr 0x14F2 yield that follows), so the
 * translation ends there without an rts. */
#include "gl_auto.h"

/* 0x02560E: install the default 0x404310 callback and mark -0x3CF8. */
static void sGl_02560E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x3CF8u, 0xFFFFu);                 /* 0x02560E move.w #$ffff, -$3cf8(a5) */
    wr32(m, a5 - 0x3CF4u, 0x00404310u);             /* 0x025614 move.l #$404310, -$3cf4(a5) */
    r->a[7] += 4u;                                  /* 0x02561C rts */
}

int Gl_025BDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00025BE4u);                   /* 0x025BDE jsr $2560e */
    sGl_02560E(m, r);
    push_long(m, r, 0x00025BEAu);                   /* 0x025BE4 jsr $27396 */
    if (Gl_027396(m, r) < 0)
        return -1;
    push_long(m, r, 0x00025BF0u);                   /* 0x025BEA jsr $27ad8 */
    if (Gl_027AD8(m, r) < 0)
        return -1;
    push_long(m, r, 0x00025BF6u);                   /* 0x025BF0 jsr $2894c */
    if (Gl_02894C(m, r) < 0)
        return -1;
    push_long(m, r, 0x00025BFCu);                   /* 0x025BF6 jsr $27c8c */
    if (Gl_027C8C(m, r) < 0)
        return -1;

    wr8(m, a5 - 0x3468u, 0u);                       /* 0x025BFC move.b #$0, -$3468(a5) */
    wr8(m, a5 - 0x3368u, 0u);                       /* 0x025C02 move.b #$0, -$3368(a5) */
    wr16(m, a5 - 0x34ECu, 0u);                      /* 0x025C08 move.w #$0, -$34ec(a5) */
    wr16(m, a5 - 0x33ECu, 1u);                      /* 0x025C0E move.w #$1, -$33ec(a5) */
    wr16(m, a5 - 0x34EAu, 0u);                      /* 0x025C14 move.w #$0, -$34ea(a5) */
    wr16(m, a5 - 0x33EAu, 1u);                      /* 0x025C1A move.w #$1, -$33ea(a5) */
    wr8(m, a5 - 0x34F0u, 0u);                       /* 0x025C20 sf.b -$34f0(a5) */
    wr8(m, a5 - 0x34EFu, 0u);                       /* 0x025C24 sf.b -$34ef(a5) */
    wr8(m, a5 - 0x34EEu, 0u);                       /* 0x025C28 sf.b -$34ee(a5) */
    wr8(m, a5 - 0x34C3u, 1u);                       /* 0x025C2C move.b #$1, -$34c3(a5) */
    wr8(m, a5 - 0x33C3u, 1u);                       /* 0x025C32 move.b #$1, -$33c3(a5) */

    r->d[0] = set_word(r->d[0], 0x00B4u);           /* 0x025C38 move.w #$b4, d0 */
    d0w = (uint16_t)r->d[0];
    wr16(m, a5 - 0x32ECu, d0w);                     /* 0x025C3C move.w d0, -$32ec(a5) */
    wr16(m, a5 - 0x32EAu, d0w);                     /* 0x025C40 move.w d0, -$32ea(a5) */
    push_long(m, r, 0x00025C48u);                   /* 0x025C44 jsr $26170 */
    if (Gl_026170(m, r) < 0)
        return -1;
    r->a[4] = a5 - 0x34ECu;                         /* 0x025C48 lea.l -$34ec(a5), a4 */
    push_long(m, r, 0x00025C50u);                   /* 0x025C4C jsr $2691a */
    if (Gl_02691A(m, r) < 0)
        return -1;
    r->a[4] = a5 - 0x33ECu;                         /* 0x025C50 lea.l -$33ec(a5), a4 */
    push_long(m, r, 0x00025C58u);                   /* 0x025C54 jsr $2691a */
    if (Gl_02691A(m, r) < 0)
        return -1;

    /* 0x025C58 is where the segment capture stops (jsr 0x14F2 follows). */
    r->pc = 0x00025C58u;
    return 0;
}
