/* ROM 0x0457D4: sub-state of 0x04578A; counts the A4+0x2A2 timer down and,
 * while it is still positive, publishes the shadow position +0x2AC/+0x2B0
 * (0x045790 tail). When it runs out it re-arms the 0x0457F2 sub-state. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound/flag probe (tst.b A5-0x5D1C / A5-0x5D50 / A5-0x5CF7);
 * it only sets condition codes, so nothing but the rts is modelled. */
static void sub_B562A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                                    /* 0x0B563C rts */
}

int Gl_0457D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x02A2u) - 1u);               /* 0x0457D4 subq.w #$1,$2a2(a4) */

    wr16(m, a4 + 0x02A2u, w);
    if ((w & 0x8000u) == 0u) {                                        /* 0x0457D8 bpl $45790 */
        r->d[0] = rd32(m, a4 + 0x08u);                                /* 0x045790 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] += 0x00002800u;                                       /* 0x045796 addi.l #$2800,d0 */
        r->d[1] += 0x00000E00u;                                       /* 0x04579C addi.l #$e00,d1 */
        wr32(m, a4 + 0x02ACu, r->d[0]);                               /* 0x0457A2 movem.l d0-d1,$2ac(a4) */
        wr32(m, a4 + 0x02B0u, r->d[1]);
        r->a[7] += 4u;                                                /* 0x0457A8 rts */
        return 0;
    }

    /* 0x0457DA: the timer expired (no capture reaches it yet). */
    wr32(m, a4 + 0x02A8u, 0x000457F2u);
    wr16(m, a4 + 0x02A2u, 0u);
    push_word(m, r, 0x0031u);                                         /* 0x0457E6 move.w #$31,-(a7) */
    push_long(m, r, 0x0457F0u);                                       /* 0x0457EA jsr $b562a.l */
    sub_B562A(m, r);
    r->a[7] += 2u;                                                    /* 0x0457F0 addq.l #$2,a7 */
    return -1;                                                        /* falls into 0x0457F2 (no capture reaches it yet, not counted) */
}
